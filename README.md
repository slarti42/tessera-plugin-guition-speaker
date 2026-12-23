# Guition speaker

> Needs a small change on the board first: out of the box the speaker output is not connected (below, "Before you
> add it"). Not together with Guition relays: both use the same three pins.

The Guition 3,5-inch screen (JC3248W535C) has an amplifier for a small loudspeaker on its board, but Tessera does
not use it. This plugin makes it the screen's speaker, so plugins that play sounds work on this screen too: the
**Alarm clock**, **Timers**, **Pomodoro** and **Tap sound**, and the sound the app plays with an alert.

## Before you add it

- **The board.** The amplifier (an NS4168) shares its three pins with the relay connector (L1, L2, L3). On most boards
  small 0-ohm resistors beside the amplifier send those pins to the relay connector, not to the amplifier. Check your
  board: the speaker output needs those resistors moved or the pads bridged, as described in the Home Assistant
  community thread on this screen. Without it the plugin builds and runs, and you hear nothing. The plugin cannot see
  how the board is wired; the board's name alone does not say it.
- **A loudspeaker** on the board's speaker connector (P7): a small one of 4 or 8 ohms, on its own two wires.
  Never connect either of its terminals to ground. Change wiring with all power off, and keep the screen off its mains
  base while you try it on the bench.
- **No relays.** A screen with this plugin cannot have Guition relays: both use GPIO1, GPIO2 and GPIO40, and the build
  refuses a pin used twice.

## Set up

1. In Tessera, open Plugins, choose **Add with a link** and paste
   `https://github.com/slarti42/tessera-plugin-guition-speaker`.
2. Tick the Guition 3.5-inch screen and apply. The screen builds once.
3. Watch the screen's log once it starts: `I2S bus running in silence at 16000 Hz` says the amplifier gets its clock.
   `I2S bus did not start` means: power off and disconnect the speaker before anything else.
4. Open the plugin's details on the screen's Plugins tab, **Settings**, and press **Run** beside **Test the speaker**:
   you hear a short chime. Set **Speaker volume** to taste.
5. Add a plugin that plays sounds, such as **Alarm clock**: its sound part is now offered on this screen.

## Settings

The same two are on the screen's own settings page (hold the top bar, Settings, Plugins, Guition speaker) and are
entities of the screen in Home Assistant.

- **Speaker volume**: 0 to 100 %, 50 at first. It runs evenly in decibels as ears hear it; 0 is silent. Every sound on
  this speaker follows it.
- **Test the speaker**: plays a short chime.

## Good to know

- The pins, as the board's schematic and the Home Assistant community found them: BCLK on GPIO1, LRCLK on GPIO2 and
  the data on GPIO40.
- The plugin brings the feature `speaker` (`ts_speaker`) for other plugins. It brings no media player: Home
  Assistant's announcements and music do not play on this screen.
- The panel and the speaker share the chip's PSRAM bandwidth. The silent bus does not make the screen tear; longer
  sound such as Home Assistant's announcements may tear it slightly while it plays. A lower pixel clock in the screen's
  override YAML helps (`display: - id: !extend my_display`, `pclk_frequency: 12MHz`).
- The amplifier has no volume of its own, so the sound is turned down in software; at 100 % it plays at full scale.
- The bus runs in silence from the start at 16 kHz, as on Tessera's own boards with a speaker, so the amplifier's pop
  when it starts comes once, at the start, and not before every sound. It also means the amplifier never sits on an idle
  bus, where it can hum and heat the speaker. Nothing in firmware protects the speaker during a reset, a boot that
  stalls or a failed update, before the bus starts. For the first starts, stay with the screen and feel the speaker;
  cut the power if it hums, pops again and again or gets warm.
- The sound the app plays with an alert, a doorbell's chime where the screen has one, and an alarm that plays louder
  than the screen's volume use Tessera's own audio functions, which a board with a speaker binds at boot and this
  plugin binds the same way. They are not part of the plugin API and may change with a release of Tessera.
- Checked with the plugins repository's `check.py`, and ESPHome 2026.11.1 accepts its config beside Tessera 0.4.124 and
  Tap sound, and it builds. Run on a modified screen: the bus starts in silence, sounds and announcements play.

## Credits

Made by [Anton Woldhek](https://github.com/woldhek), who wrote the first version and handed the plugin over. Looked
after by [bwente](https://github.com/bwente) since 0.2.0. Problems and questions are welcome in this repository's issues.
