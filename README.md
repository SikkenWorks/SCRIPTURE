# SCRIPTURE

**Speak. Sing. Synthesize.**

A monophonic vocal and formant synthesizer for the **M-VAVE FM-1**, developed by [SikkenWorks](https://github.com/SikkenWorks).

SCRIPTURE is a standalone firmware derived from RUPTURE. It combines the original Cycle Exchange Synthesis (CXS) engine with real-time phonetic speech synthesis, turning words, phrases and individual speech sounds into playable musical material.

Rather than playing back prerecorded words, SCRIPTURE generates vocal sounds by modelling the excitation and resonances of the human vocal tract. Enter your own text, choose how it is articulated, and play it using the FM-1 keyboard or an external MIDI controller.

From melodic synthetic vocals and whispered textures to aggressive talking basses, SCRIPTURE explores the space between speech and electronic synthesis.

## Features

### Vocal synthesis

- Real-time formant-based speech and singing synthesis.
- On-device text editor with a virtual QWERTY keyboard.
- Automatic English text-to-phoneme conversion using a pronunciation dictionary and conversion rules.
- Manual phoneme editing for pronunciation and experimental sound design.
- Individual phoneme, syllable, word, phrase and singing playback modes.
- Independent control of musical pitch and speech speed.
- Male and female vocal profiles and alternative vocal characters.
- Adjustable sustain behaviour for holding and extending vocal sounds.
- Dynamic vocal tract resonance, connected phoneme transitions and adjustable humanization.
- Expressive control of vocal articulation, breath and sibilance.

### CXS synthesis

SCRIPTURE retains RUPTURE's original **Cycle Exchange Synthesis (CXS)** sound engine and introduces independent vocal mixing controls.

| Control | Function |
| --- | --- |
| **HUMAN BLEND** | Blends the synthesized human-style voice into the sound. |
| **CXS FORMANT** | Shapes the CXS signal using the vocal tract model, allowing the synthesizer itself to speak or sing. |
| **Dry CXS** | Preserves the original CXS sound with vocal processing disengaged. |
| **CXS + VOX** | Combines CXS and vocal synthesis into a hybrid instrument. |

Use these controls to move between electronic bass sounds, synthetic speech and hybrid vocal timbres.

### Musical performance

- Monophonic synthesis designed for expressive single-note playing.
- Pitch control from the onboard keyboard or MIDI.
- Envelope and filter shaping.
- Glide / portamento and pitch modulation.
- Singing articulation with sustained vowels and melodic note changes.
- Arpeggiator and step sequencer inherited from the RUPTURE foundation.
- Named presets, projects and reusable text material.
- Monochrome interface with animated vocal and mouth visualizations.

SCRIPTURE focuses on vocal synthesis and CXS rather than RUPTURE's original sub-oscillator and effects-chain workflow.

## Getting started

1. Open the VOICE page and enter a word or phrase, such as `WE ARE NOT ALONE`.
2. Select a vocal profile and playback mode.
3. Set **HUMAN BLEND** to hear the synthesized voice, or use **CXS FORMANT** to articulate the CXS engine.
4. Play the FM-1 keyboard. Change pitch by playing different notes and adjust speech speed independently.
5. Experiment with sustain, humanization and the phoneme editor to shape the pronunciation and expression.
6. Save your work for later use.

### Playback modes

| Mode | Behaviour |
| --- | --- |
| **PHONEME** | Step through individual speech sounds. |
| **SYLLABLE** | Advance through the text one syllable at a time. |
| **WORD** | Trigger individual words. |
| **PHRASE** | Trigger the complete phrase with a note. |
| **SING** | Use the vocal engine as a melodic instrument, sustaining and connecting vocal sounds while changing notes. |

## Installation

SCRIPTURE is replacement firmware for the M-VAVE FM-1, not a plugin or an extension that runs alongside the stock firmware.

1. Back up your existing projects, presets and other device data.
2. Keep a known working firmware image and a tested recovery method available.
3. Download the appropriate SCRIPTURE firmware package and open its WebInstaller in a desktop browser that supports Web MIDI and SysEx, such as Chrome or Edge.
4. Connect your FM-1 over USB and follow the installer instructions.
5. Keep the device powered and connected until installation and reboot have completed.

Only install a package intended for your hardware and current firmware configuration. Switching firmware may affect stored data. Consult the release instructions for compatibility and recovery information.

## Technical approach

SCRIPTURE is designed to run directly on the FM-1's embedded processor, without an external computer for sound generation. It uses a compact fixed-point synthesis architecture, phonetic scheduling, shared vocal tract resonators and control-rate parameter updates to limit real-time processing overhead.

The vocal model represents speech through voiced excitation, noise, resonant formants and timed articulatory transitions. The aim is expressive, playable synthetic speech, not a neural text-to-speech service or a recording of a human singer. Pronunciation and intelligibility can vary with text, pitch, playback mode and settings.

## Development and support

SCRIPTURE is an independent SikkenWorks firmware project. Development focuses on vocal intelligibility, natural articulation, musical expression, efficient DSP and reliable operation on the FM-1.

When reporting a problem, include the installed firmware version, relevant settings, the text being played and steps to reproduce the issue. Software test results do not replace physical hardware validation.

## Credits and licensing

SCRIPTURE would not exist without the open-source FM-1 community and the earlier projects on which its firmware foundation is built.

### Development and firmware foundation

| Contributor / project | Contribution |
| --- | --- |
| **Joppe Sikken / [SikkenWorks](https://github.com/SikkenWorks)** | SCRIPTURE concept, vocal engine development, CXS integration, sound design, interface, animations and firmware development. |
| **RUPTURE / [ETCH](https://github.com/SikkenWorks/ETCH)** | SikkenWorks' original CXS synthesis engine and the underlying native firmware, musical controls, storage and update infrastructure. |
| **Leo Kuroshita (@kurogedelic) / Hügelton Instruments / [Felucca](https://github.com/hugelton/Felucca)** | Fundamental FM-1 reverse-engineering and firmware infrastructure, including startup, hardware drivers, interrupts, LCD, audio, USB MIDI/audio and OTA update transport. GPL-3.0-only. |
| **SikkenWorks B1 and BEETLE** | Updater reconnect handling and interface design references carried through the RUPTURE foundation. |
| **The Firmware Hub** | Firmware interoperability and JEDEC flash identification conventions. |
| **M-VAVE** | Original FM-1 hardware and stock firmware. |
| **JieLi Technology** | [AC79 SDK](https://gitee.com/Jieli-Tech/fw-AC79_AIoT_SDK), pi32v2 toolchain and upstream boot/configuration components. SDK components retain their applicable Apache-2.0 notices. |

### Speech synthesis research and references

- **Dennis H. Klatt** — foundational cascade/parallel formant speech synthesis research (1980).
- **James Hillenbrand, Laura A. Getty, Michael J. Clark and Kimberlee Wheeler** — research on acoustic characteristics of American English vowels (1995).
- **Tony Gies / [klattsch](https://github.com/tgies/klattsch)** — vocal synthesis design reference credited by upstream Felucca; this is a reference acknowledgement, not a claim that klattsch source code is included in SCRIPTURE.

### Additional upstream acknowledgements

The following projects and contributors are part of the documented RUPTURE, ETCH and Felucca lineage. Their acknowledgement does not imply that every original engine, font, asset or experimental component is active in SCRIPTURE.

| Contributor / project | Upstream contribution |
| --- | --- |
| **Juan Ignacio Antonucci / JIANT FM1, Melodee** | Second-core startup and exception handling in the RUPTURE lineage, credited to JIANT with earlier Melodee and X0X work. GPL-3.0. |
| **charlesvestal / [X0X](https://github.com/charlesvestal/fm1-x0x)** | Browser emulator design and FM-1 community development; part of the upstream second-core lineage. GPL-3.0. |
| **Leo Kuroshita / [CrispyZebra](https://github.com/hugelton/CrispyZebra)** | Oscillator design underlying Felucca's PHASE engine. GPL-3.0. |
| **Electrosmith and Emilie Gillet / [DaisySP](https://github.com/electro-smith/DaisySP)** | Physical modelling and DSP routines in upstream Felucca. MIT. |
| **Emilie Gillet / [Rings](https://github.com/pichenettes/eurorack)** | Sympathetic string synthesis in upstream Felucca. MIT. |
| **Google Inc. and Pascal Gauthier / [msfa and Dexed](https://github.com/asb2m10/dexed)** | FM synthesis core provenance in Felucca. The msfa component is Apache-2.0; Dexed itself is GPL-3.0. |
| **Hügelton Instruments / [Fukiai](https://github.com/hugelton/Fukiai)** | Upstream icon font. MIT. |
| **The Inter Project Authors / [Inter Tight](https://github.com/rsms/inter-tight)** | Upstream interface typography. SIL OFL 1.1. |
| **The DotGothic16 Project Authors / [DotGothic16](https://github.com/fontworks-fonts/DotGothic16)** | Upstream browser emulator typography. SIL OFL 1.1. |
| **Versilian Studios / VSCO-2 Community Edition / VCSL** | CC0 instrument sample provenance in upstream Felucca. |
| **Hügelton Instruments / Hügelton Sample Pack** | Original upstream drum voices and sample assets. GPL-3.0-only. |

Special thanks to everyone contributing to FM-1 reverse-engineering, firmware development, testing, recovery tools and the wider hardware synthesizer community.

The Felucca-derived firmware foundation is licensed under the GNU General Public License, version 3 only (GPL-3.0-only). Third-party components retain their respective licenses and copyright notices. Refer to the accompanying `LICENSE`, third-party license texts, source headers and upstream licensing inventory for the authoritative terms. Distribution of GPL-covered binaries requires provision of their complete corresponding source in accordance with the GPL.

SCRIPTURE is an independent project and is not affiliated with or endorsed by M-VAVE, JieLi Technology, Hügelton Instruments or the other credited projects.

**SIKKENWORKS**  
*Born out of passion.*
