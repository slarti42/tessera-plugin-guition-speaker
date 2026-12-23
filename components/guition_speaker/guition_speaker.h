#pragma once
#include <cmath>
#include <string>

#include "esphome/core/component.h"
#include "esphome/core/defines.h"
#include "esphome/core/hal.h"
#include "esphome/core/log.h"
#include "esphome/components/audio/audio.h"
#include "esphome/components/number/number.h"
#include "esphome/components/speaker/speaker.h"
#include "esphome/components/smart_display/plugin_api.h"
#include "esphome/components/smart_display/plugin_sound.h"

namespace esphome::guition_speaker {

// The volume as ears hear it, as Tessera's own boards run theirs (features/audio-player.yaml): 5 % is just audible
// beside the screen at LOW_DB, 100 % is the amplifier's full scale; 0 % is silent. ESPHome's software volume runs from
// MIN_DB at 0 to 0 dB at 1.
constexpr float LOW_DB = -45.0f, MIN_DB = -49.0f;
// The bus's rate (plugin.yaml): the resampler in front of it takes every sound there.
constexpr uint32_t RATE = 16000;
// How long the bus may take to run before the log says something is wrong.
constexpr uint32_t START_MS = 2000;

class GuitionSpeaker : public Component, public tessera::Plugin {
 public:
  float get_setup_priority() const override { return setup_priority::DATA; }
  void setup() override {
    volume_->add_on_state_callback([this](float) { this->apply_volume(); });
  }
  void loop() override {
    sounds_.loop();
    check_start();
  }
  // Once the screen is up: the bus starts in silence and keeps running, so the amplifier's pop falls in the start, and
  // the amplifier never sits on an idle bus, where it can hum and heat the speaker. Then the screen's own
  // sounds, which Tessera binds only on boards with a speaker of their own, are bound to this one (guition_speaker.cpp).
  void on_ready() override {
    apply_volume();
    output_->set_audio_stream_info(audio::AudioStreamInfo(16, 1, RATE));
    output_->start();
    started_ = millis();
    bind_screen_sounds();
  }
  void before_update() override { sounds_.stop(); }
  bool settings(tessera::SettingsPage &page) override;

  void set_output(speaker::Speaker *s) { output_ = s; }
  void set_speaker(speaker::Speaker *s) {
    speaker_ = s;
    sounds_.set_speaker(s);
  }
  void set_volume(number::Number *n) { volume_ = n; }
  void set_chime(tessera::Sound s) { chime_ = s; }

  // 0 to 100, as the setting holds it (50 until it has a value).
  int percent() const {
    return volume_ == nullptr || std::isnan(volume_->state) ? 50 : static_cast<int>(lroundf(volume_->state));
  }
  // The output's volume for a screen volume of 0 to 1, evenly in decibels from LOW_DB to 0 dB.
  static float on_output(float v) { return (LOW_DB * (1.0f - v) - MIN_DB) / -MIN_DB; }
  void apply_volume() {
    const int p = percent();
    output_->set_volume(p <= 0 ? 0.0f : on_output(p / 100.0f));
  }
  void test() { sounds_.play(chime_); }

 protected:
  speaker::Speaker *output_{};
  speaker::Speaker *speaker_{};  // ts_speaker, the resampler every sound plays on
  number::Number *volume_{};
  tessera::Sound chime_;
  tessera::SoundPlayer sounds_;
  uint32_t started_{0};
  bool checked_{false};

  void bind_screen_sounds();
  // Once, after on_ready: whether the bus runs. The log is the one sign, without a meter on the speaker, that the
  // amplifier gets its clock; it cannot say what the amplifier puts out.
  void check_start() {
    if (checked_ || started_ == 0) return;
    if (output_->is_running()) {
      checked_ = true;
      ESP_LOGI("guition_speaker", "I2S bus running in silence at %u Hz", (unsigned) RATE);
    } else if (millis() - started_ > START_MS) {
      checked_ = true;
      ESP_LOGE("guition_speaker", "I2S bus did not start: disconnect the speaker and check the amplifier");
    }
  }
};

}  // namespace esphome::guition_speaker
