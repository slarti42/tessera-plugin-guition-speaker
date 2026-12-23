#include "guition_speaker.h"

#include "esphome/components/smart_display/kept_sound.h"
#include "esphome/components/smart_display/volume_lift.h"
#ifdef SD_MOD_DOORBELL
#include "esphome/components/smart_display/module_doorbell.h"
#endif

namespace esphome::guition_speaker {

// What Tessera's audio feature binds at boot on a board with a speaker of its own (features/audio-player.yaml,
// BOOT_AUDIO), and a board without one never gets: the sound the app chose for an alert (kept_sound), a doorbell's chime
// where the screen has the doorbell, and the lift a plugin's alarm or a call's ring asks for (tessera::audio::
// raise_volume). Without these the app thinks the screen plays sound, and an alert stays silent. These are Tessera's
// own functions, not the plugin API: they may change with a release of Tessera.
void GuitionSpeaker::bind_screen_sounds() {
  auto *announce = this->speaker_;
  kept_sound::bind_speaker(announce);
#ifdef SD_MOD_DOORBELL
  runtime_tiles::doorbell::bind_speaker(announce);
#endif
  // The lift works on the output's own volume, as the board's on its DAC; low and high are this plugin's 0 and 100 %.
  volume_lift::the().bind([this]() { return this->output_->get_volume(); },
                          [this](float v) { this->output_->set_volume(v); });
  volume_lift::low() = on_output(0.0f);
  volume_lift::high() = on_output(1.0f);
}

// The plugin's page on the screen's settings (hold the top bar, Settings, Plugins): the volume and the chime, which work
// while Home Assistant is away too.
bool GuitionSpeaker::settings(tessera::SettingsPage &page) {
  page.icon = "\U000F057E";
  page.number(text("volume"), 0, 100, 5, "%", [this] { return percent(); }, [this](int v) {
    auto call = volume_->make_call();
    call.set_value(v);
    call.perform();
  });
  page.action(text("test"), "\U000F009E", [this] { test(); });
  return true;
}

}  // namespace esphome::guition_speaker
