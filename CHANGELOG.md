## V0.56 — Animation assets only

- Replace church screensaver with V2 and THE WITNESS with V3, nine frames each, fixed 4x4 ordered dithering to native 1-bit. Existing timing, expression mapping, intro, audio engine, storage and README unchanged. App 511,732 bytes; 69,832 bytes free. Native build and targeted regressions pass; physical timing not measured.

## V0.55 — The Witness

- Replace the active mouth animation on PLAY, SOUND SHAPE, ENV, LFO and GLIDE with all nine exact 224x30 1-bit Witness eye sprites. Remove old runtime mouth headers, source archive, generator and obsolete visual tests. The historical changelog and user-pinned README are retained.
- Eyes follow existing foreground vocal-state snapshots; dry CXS, silence and completed phrases show the fixed neutral gaze. Breath and phoneme/closure state select eye expressions. No new audio processing, buffers or static RAM.
- Replace the DOS intro verse with: “Let not thy soul wander into darkness, for the written word shall be thy lantern unto eternity.” Preserve SikkenWorks logo and BIOS/DOS sequence, typewriter presentation and original duration. Use wrapped bitmap lettering for the longer verse.
- App 481,140 bytes, 100,424 bytes free; 21,468 bytes saved. Church saver, audio engine, storage and trusted OTA unchanged. README byte-identical. Full historical regression suite and physical FM1 timing not independently verified.

## V0.54 — Phonetic mouth replacement

- Replace all five mouth strips with Fonetisch.zip artwork, exact pixel deduplication (558 source frames, 99 distinct, 44 runtime poses).
- Follow actual phoneme onset, stop closure/release and diphthong stage; neutral for silence and dry CXS. No standalone clip padding or trailing vowel playback.
- Preserve audio engine, church screensaver, project data, OTA and README. App reduced by 31,896 bytes.

## V0.53 — Eerie Church screensaver

- Replace the Dom Tower / Utrecht screensaver with the nine supplied 240x240 1-bit church frames, in original order, 180 ms each (1.62 s nominal loop).
- Lossless base-frame plus byte-mask/replacement encoding: 36,709 bytes instead of 64,800 raw bytes. Render directly into the existing framebuffer; no added DSP, buffers or ISR work. Saver-only CRT and popup overlays disabled to preserve the original artwork.
- Existing idle timeout, wake conditions, LCD band transfers, audio engine, storage format, identity and OTA loader retained.
- App 534,504 bytes, 47,060 bytes free, static BSS 16 bytes smaller. Native build, repeat build, pixel tests, lip-sync, storage and installer/OTA host regressions passed. Physical LCD timing and DMA not measured for this version. README unchanged.

## V0.52 / WebInstaller R2

- Responsive viewport-fitted installer with a dedicated diagnostics panel and ASCII progress animation. CHECK and WRITE display their actual stage percentage, loader handoff is indeterminate, and WRITE completion remains separate from reboot verification.
- Firmware filename and installer labels no longer use TEST. User reports testing each iteration on their own FM-1; independent hardware verification is not claimed. Existing firmware bytes, identity, README and transport safety checks remain unchanged.

## V0.52 — Phonetic lip sync

- Replace the old wall-clock mouth loop on PLAY, SOUND SHAPE, ENV, LFO and GLIDE with the supplied 224x30 1-bit phonetic sprites. All 39 English phones and REST mapped to 16 shared poses, five diphthong intermediate poses and 70 selected direct transitions. Exact black margins restored; no scaling, dithering or decoder on FM-1.
- Read actual rendered phone, diphthong phase, script activity, voice envelope and vocal mix from the existing 25 ms foreground UI service. HOLD retains the current vowel; SIL, ended phrases, inactive voice and dry CXS return to REST. Hidden panels do not animate. No audio ISR, DSP, storage or OTA code changes.
- 440 native strips pixel-identical to source, 98,304 actual engine state snapshots, nine stereo PCM routes identical with/without polling; ASan/UBSan UI, phrase save, storage, updater simulation and reproducible native build pass.
- Native app 504,728 bytes, 76,836 bytes free; 11,964 bytes less than V0.51. All non-text section sizes identical. Physical LCD timing, DMA and perceptual lip sync require hardware testing. README unchanged.

## V0.51 — Vocal engine optimization

- Exact fixed-point rewrite of CXS BITE, WEIGHT and PUNCH; signed Q22 rounding and the attack transient are unchanged. No wide per-sample multiply required in the shaper.
- Explicit three-formant resonator processing removes the generic loop index and gain selection; all poles and states preserved.
- Native app is 288 bytes smaller (516,692 bytes, 64,872 bytes free); static RAM and DSP buffers unchanged.
- Exact V0.50 baseline: 16,777,216 BITE input combinations, 2,000,000 combined shape cases, 37,748,736 voice samples and nine full native PCM routes matched. ASan/UBSan, phrase quick save, storage, OTA and repeat build passed.
- No changes to speech timbre, articulation, project formats, controls, default settings or README. Host parity does not establish real-time FM1 CPU savings or physical stability.

## V0.50 — Natural vocal dynamics

- Spoken vowel stress relaxes near the end of the phone in connected human speech, scaled by HUMANIZE.
- Internal pause inhalation uses a smoothstep contour, with a gentler onset on longer pauses. Existing pause timing and peak gain are preserved.
- Preserve grouped modes, SING, HOLD accents, dry CXS, phrase quick save and project format.
- Replace root README.md byte-for-byte with the user-supplied canonical README; changes only for authorized credit updates.
- No new oscillators, resonators or static RAM.

## V0.49 — Human consonants and phrase quick save

- EDIT long SAVE (650 ms) opens an explicit phrase bank confirmation; K1/PRESETS choose a slot, release then SAVE confirms, HOME returns to the unchanged draft. Short SAVE applies on release. Existing project persistence remains unchanged.
- Shorter context-dependent stop closures and reduced post-S burst floor in connected non-singing ordinary voices at nonzero HUMANIZE. No new audio buffers or DSP state.
- Native build, 4,608 stop scenarios, exact EDIT handler tests, six PCM parity routes, storage codec and flash emulation pass. Historical storage fixture updated to include SIBILANCE fields. Full regression suite hit execution limit; physical FM1 testing and intelligibility unverified.

## V0.48 — Advanced coarticulation

- Accelerate late sonorant-to-vowel partial gestures in ordinary connected profiles in proportion to HUMANIZE. Original targets, schedule, stop/noise and grouped/manual/character behavior retained.
- Faster settling of existing nominal gain calibration in connected speech with nonzero HUMANIZE; SING calibration and WORD/SIB envelopes unchanged.
- 2,040 focused scenarios, V0.47 targeted flow regressions, PCM parity, storage, animation, installer and OTA simulation passed. Native app +256 B, static DSP pool unchanged. No physical or perceptual validation.
- No UI, defaults, project format or OTA-loader changes except displayed version. FX remain bypassed; single-core candidate.

## V0.47 — Natural speech flow

- Preserve the running WORD sustain envelope at full-LINK joined lexical boundaries in ordinary connected voices with HUMANIZE enabled. No attack/decay retrigger; explicit punctuation and separate triggered units are unchanged.
- Bound voiced DH/V/Z/ZH excitation settling independently of long tract crossfades. Preserve noise, closures, SIB, pitch, formant targets and authored timing.
- Eliminate redundant nominal gain calculation at scheduled phone selection. No new state or buffers; net application +64 B, unchanged .pool/.bss/.data.
- 2,112 new host scenarios (28,753,728 samples), prior targeted checks, PCM parity of dry/grouped/HUMANIZE=0 routes, byte-identical repeat build, and pinned OTA simulation passed. Physical timing and audible intelligibility unverified.
- No UI, storage ABI, animation or defaults changes other than version display. FX remain bypassed. Single-core test build only.

## V0.46 — Natural vocal expression

- Slow profile-offset F1/F2/F3 variation during long settled vowels in connected ordinary modes; HUMANIZE controls depth, fade-out respects phonetic gestures and boundaries.
- Cached audible coefficients separate expression from the existing tract trajectory. No new audio oscillator, resonator or buffer; native pool +12 B, app +592 B.
- 668 sanitizer-checked sustained/release scenarios; HUMANIZE zero, grouped and dry PCM parity; repeat build and targeted OTA CHECK passed.
- Defaults, WORD ADSR, crossfades, sibilance, project codec and animations retained; FX remain bypassed. Perceptual and hardware validation pending.

## V0.45 — Independent excitation recovery

- Bound initial voiced recovery and unvoiced release in connected ordinary profiles without resetting phase or the tract.
- Faster residual frication decay on entry to sonorants; SIB envelope within the consonant remains unchanged.
- No UI, codec, defaults or animation changes beyond version display. FX remain bypassed.
- 8100 sanitizer-checked transition cases; grouped/dry PCM parity; targeted regression and OTA CHECK passed. 96 B app increase, 66572 B free. Physical validation pending.

## V0.44 — Portamento mouth animation and defaults

- GLIDE uses the shared nearest-neighbor mouth bank and playback clock. Historical tunnel assets remain in source; they no longer occupy the active application.
- Fresh startup/NEW: SYLLABLE, HOLD, MALE 3, CXS+VOX, 100% CXS FORMANT and 0% HUMAN BLEND. Valid stored presets override defaults; factory phrase auditions unchanged.
- Preserve loaded WORD ADSR, crossfade and sibilance values; only NEW resets them. No DSP or codec changes.
- Native app 514896 B, 66668 B free, 9556 B smaller. Byte-identical repeat build; targeted tests and OTA CHECK passed. Hardware unverified.

## V0.43 — Sibilance control

- Fourth FX tab: SIB LEVEL, SOFTNESS, SIB IN, SIB OUT.
- Targeted S/Z/SH/ZH noise shaping and bounded edge envelopes, all modes.
- Persistent tagged project/preset settings and default migration.
- Original dry CXS, mouth animation, project navigation and previous articulation features retained.
- Native CPU0 candidate; no physical validation.

# V0.42 — ASCII MOUTH ANIMATION

- Replace PLAY, SOUND SHAPE, ENV and LFO artwork with the supplied 622-frame sequence, fixed 8:1 nearest-neighbor crop/scale and 1-bit conversion.
- Shared 257-frame deduplicated ROM bank and 30 fps wall-clock timeline; audio-first repaint scheduling preserved, idle REST; no audio/flash-format changes.
- All 2488 screen/frame combinations and playback timing pass ASan/UBSan; CXS parity, prior navigation, intro, installer and OTA CHECK verified. Native repeat build byte-identical; 19432 bytes smaller, 58336 bytes headroom. Hardware unverified.

# V0.41 — PROJECT MANAGEMENT FIRST

- First SAVE from an ordinary project-saving page opens only PROJECT MANAGEMENT, even when the project is new or storage has just been formatted. No write or QWERTY until an explicit slot action.
- Unnamed sequence projects enter the same library first; existing named sequence workflow, project rename, overwrite protection, phrase editing and local modal SAVE retained.
- HOME after naming returns to the library with the original previous page preserved. Help and project management heading updated.
- 3168 extracted native route scenarios, name/storage codec, CXS parity, installer and OTA CHECK passed; native repeat build byte-identical. Application 44 bytes smaller, 38904 bytes headroom. Hardware unverified.

# V0.40 — SYLLABLE CROSSFADES / DIRECT PHRASE EDIT

- Dedicated SYLLABLE CROSSFADES page; independently adjustable IN/OUT, shared PHONE/WORD crossfades. SEL cycles three FX pages. No FX DSP reinstated.
- EDIT opens phrase QWERTY on normal instrument screens; SEL toggles detailed phones on SCRIPT. Project rename and modal controls retained.
- Independent syllable transitions in connected speech and WORD; separate fades in SYLLABLE. Tagged storage fields with legacy PHONE XF migration, unchanged flash codec size.
- Native app +1448 B, 38860 B free. Exact repeat build, targeted sanitizer/audio/storage/UI/installer/OTA tests passed. Hardware unverified.

# V0.39 — PROJECT QWERTY & SAFE RENAME

- New-project SAVE opens a 40-key QWERTY editor; empty names rejected, fixed 12-character catalog field, HOME cancels.
- EDIT in PROJECTS opens prefilled RENAME for any occupied slot; existing GLO storage rename uses the same editor. Metadata-only A/B edit preserves project data, active name also synchronized for later commits.
- Explicit naming required before autosave/indirect sequence commits; full-slot overwrite confirmation retained. Existing storage format and all audio algorithms unchanged.
- Targeted normal/sanitized name, flash fault injection, memory/format, audio parity, SING, installer and OTA simulation passed. Native app +1552 B; 40308 B headroom. Hardware unverified.

# V0.38 — CONTINUOUS VOCAL FLOW

- Clause-level pitch contour and bounded pressure proxy, no per-phone pitch accent impulse on ordinary connected voices; punctuation-aware endpoints; no spoken pitch contour during SING.
- V/Z/ZH connected voicing and vibrato, quicker spoken vowel onset. Dedicated TH/DH targets retained.
- Bounded slow SING voiced-level compensation, existing pitch table unchanged, no extra oscillator/resonator/buffer or FX; excludes unvoiced intervals and mixed/external CXS. 17/18 sung spread cases improve; short transition metric mixed.
- 2016 new live combinations, 36 clause contours, 10 synthetic level tests; targeted historic regressions, storage, intro, installer and OTA passed. +1760 B app, +24 B host voice state. Hardware/intelligibility unverified.

# V0.37 — DENTAL ARTICULATION FIX

- TH/DH diffuse front-of-mouth noise, substantially less resonant noise, voiced DH preserved; all playback modes and profiles.
- Short dental color crossfades, faster dental gain settling, partial DH vowel anticipation and connected vibrato continuity.
- Isolated high-band noise reduced; complete phrase volume continuity not improved. Native app +16 B, no extra DSP state, dry CXS and non-dental grouped reference unchanged.
- Existing WORD ADSR, FX bypass, SING, storage and OTA regressions passed; hardware unverified.

# V0.36 — HUMAN ARTICULATION ENGINE

- Bounded cubic formant motion with context-dependent jaw/tongue/lip acoustic proxies, smoother sonorant voicing and vibrato memory.
- SING pitch- and profile-dependent bounded gain calibration; no second voice, compressor, FX or new audio buffers.
- Lossless base coefficient dictionary; exact glottal coefficient cache and stable-pitch singing gain cache. Native app +1412 B, 43636 B headroom.
- Grouped and dry CXS PCM parity, WORD ADSR, FX bypass, SING, storage, intro and OTA regressions passed. Acoustic gains modest and nonuniform; hardware unverified.

# V0.35 — WORD ADSR / CONNECTED ARTICULATION

- Removed active audio effects; FX opens word ADSR and crossfades. Legacy effect fields reused with a tagged codec, older projects use defaults.
- Added per-unit envelope across vocal modes, linked word boundaries, adjustable coefficient/excitation/gain smoothing and SING key-gap bridging.
- Dry CXS PCM parity, hostile legacy FX bypass, project codec, storage and targeted SING/OTA tests passed. Acoustic continuity results mixed; hardware validation open.
- Native app reduced by 37,608 bytes relative to V0.34. Tutorial reduced to 36 relevant lessons.

# V0.34 — HUMAN EXCITATION MODEL

- Pitch-adaptive glottal smoothing, profile-dependent direct component and aspiration window; reduced synthetic bass closure pulse.
- Reuses existing state; source-only harmonic energy reduced in 17/18 scenarios. Full phrase metrics mixed.
- Grouped and dry CXS PCM parity, connected voice, SING, storage, installer and OTA CHECK regressions passed. Physical CPU/DMA and intelligibility unverified.

# V0.33 — ACOUSTIC VOICE QUALITY

- Adult-reference-connected vowel poles and bounded formant amplitude calibration; runtime DSP unchanged.
- No extra firmware bytes or audio state; grouped and dry CXS PCM unchanged.
- SING, phrase bank, storage and WebInstaller regressions pass; mixed acoustic metrics, no independent intelligibility or hardware validation.

# V0.32 — ADVANCED SPEECH MODEL

- Five additional connected consonant noise colors and context-specific coarticulation.
- Same-phone color refresh on mode changes; grouped and dry CXS regression PCM unchanged.
- Mixed level continuity results; physical and perceptual validation remain open.

# V0.31 — HUMAN VOICE RECONSTRUCTION

- Profile-dependent glottal source correction in connected modes and 128-sample frication color crossfades.
- Lossless connected coefficient packing; grouped audio and dry CXS regression PCM unchanged.
- Mixed level continuity results; physical and perceptual validation remain open.

# V0.30 — CONNECTED VOCAL TRACT

- Revised normal-profile connected vowel resonances and two-stage diphthongs; slower sonorant target motion.
- Cache exact tract blend for live throat adjustment; refresh target when returning to manual mode.
- Original dry CXS and tested grouped audio remain byte-identical. Mixed speech continuity measurements, hardware/perceptual validation still open.

# V0.29 — NATURAL RHYTHM & LEVEL BALANCE

- Mode-aware natural timing for connected phrases and SING; retain sung vowel, explicit pause, isolated-phone and non-default edited timing.
- Conservative, smoothed phone-level calibration for ordinary vocal profiles; retain grouped playback and original dry CXS PCM.
- Native build, targeted regressions, storage/formatting and installer tests passed. Hardware and perceptual validation remain open.

## V0.28 — Connected Speech

- Connected articulation across ordinary word boundaries in PHRASE/SING/ONCE/LOOP.
- Smoothed stress and pitch modulation, voiced sonorants, stop closure transition.
- Four additional pronunciation entries.
- Grouped playback PCM parity, storage and native OTA regressions passed.
- Updated WebInstaller. No physical FM1 validation.

# V0.27 – HELLO ARTICULATION & FORMAT RECOVERY

- Fix unconditional foreign-format rejection; confirmed RUPTURE takeover, bounded erase/readback, valid journal preservation, retry and real I/O error feedback. Restore explicit WIPE ALL. No boot/OTA writes from format.
- HH vowel-shaped aspiration, no direct hiss or periodic excitation; delayed, partial and slower OH offglide to preserve vowel identity. Shared mixer, CH/JH, grouped playback, SING, phrasebank, intro and package identity retained.
- Exact RUPTURE V2.1.5 codec-generated flash fixture, interrupted-format tests, ASan/UBSan, native build and OTA CHECK replay. Physical DMA, flash, installation and perceptual intelligibility not verified.

# V0.26 – SHARED MIX BUDGET

- Direct 100% combined mix budget with last-adjusted encoder priority. Dry CXS is the remaining share.
- Legacy mixer decoding to nearest effective whole percent; direct records use source 103..203.
- Updated UI, package and WebInstaller. Targeted tests passed; physical validation outstanding.

# V0.25 – MIX CLARITY & ARTICULATION

- Explicit WORD / SYLLABLE mode descriptions and FINISH default when entering grouped playback from a normal non-loop mode; correct overlapping-note advance and held-note fallback in vocal grouped modes.
- Effective mixer gain shares and explicit CXS FORMANT masking warning at HUMAN 100%.
- Bounded external CXS pre-emphasis; CH/JH end tapers scaled to phoneme duration and limited to word/group endings.
- Updated WebInstaller and exact package validation. No storage format or OTA-loader changes. Native host tests and crossbuild; physical validation outstanding.

# V0.24 – VOCAL REALISM & WEBINSTALLER

- Restore the original RUPTURE V2.1.5 WebInstaller design/transport for SCRIPTURE; one manifest-pinned V0.24 package, FM-1_2717. No CORE2 payload.
- HH anticipates the following vowel's tract coefficients, bounded by existing phoneme and playback-group boundaries; preserves timing and noise-only target.
- 13,440 new HH contexts, CXS golden hash, six SING/phrase cases including eight FX, storage, original 143 intro frames and native CHECK/staging with the exact packaged firmware. Reproducible target build. Browser-controller/transport progress host tests; physical OTA/DMA and perceptual intelligibility not verified.

# V0.23 – VOCAL PERFORMANCE

- Safe two-press REC phrase deletion; persistent via project SAVE. Keep live script, notes and other slots intact; preserve active indicator on invalid recall.
- Skip stateless frication shaping for zero final consonant gains; preserve all noise histories and PCM output.
- 2,304 phrase deletion cases, six live SING scenarios including eight FX, 48 phrase UI states and 9,175,040 exact parity samples. Native build reproducible. No physical or perceptual validation.

# V0.22 – PROFESSIONAL VOCAL ENGINE

- Profile-specific voiced breath color and filtered human roughness, with continuous alternate-cycle creak taper.
- Skip unchanged integer consonant gain updates at control rate; verified exact cache values. No proven net target CPU improvement.
- Preserve phrasebank, SING, SCR1/PHR1, identity, all effects and intro. CXS golden hash and targeted live/storage/sanitizer regressions pass. Native build reproducible; hardware and perceptual intelligibility not verified.

# V0.21 – LIVE PHRASE BANK

- Eight independent project-scoped phrase slots preserve text and exact edited phoneme sequence, timing, boundaries and stress. Sound, mixer, voice profile, playback and sustain settings remain independent.
- HOME+REC on SCRIPT opens the bank; K1/PRESETS select, SAVE stores/replaces in RAM, SEL recalls. Existing project SAVE persists the bank. Normal SCRIPT PRESETS scrolls populated slots; global VOICE PERFORMANCE / PHRASE BANK assignment supports live performance elsewhere.
- Bounded, main-loop-only recall. Held SING note and ADSR remain active; a new phrase restarts pronunciation. New optional PHR1 extension retains empty-bank SCR1 compatibility.
- Moved scratch DSP bank to the zero-initialized RAM pool to fit native memory. Reproducible native build, targeted storage and live audio tests, CXS golden hash, intro and package integrity pass. No physical hardware validation. No change to voice timbre or package identity.

# V0.20 – HUMAN VOCAL EXPRESSION

- Rounded integer vibrato and distinct profile rates; wider vibrato in SING without note retriggers.
- Duration-adaptive coarticulation for short phonemes; differentiated alveolar and bilabial stop noise.
- No extra oscillator or resonator; original CXS hash, mixer, SING, SCR1, identity and intro regressions pass. Native build reproducible. CPU/DMA and intelligibility unverified on hardware.

# V0.19 – VOCAL REFINEMENT & OPTIMIZATION

- 16-bit lossless immutable formant coefficients; same 32-bit realtime math.
- Share five byte-identical glottal rows and cache profile row; preserve all eight profiles and logical banks.
- Skip settled tract coefficient sweeps; invalidate on new target. Expanded English vocabulary by 125 CMUdict entries.
- Reproducible target build, exact V0.18 audio parity and focused regressions; four representative speech screens checked. Identity, SCR1, intro, loader, CXS and SING retained. Physical timing and perceptual intelligibility unverified.

# V0.18 – HUMAN VOCAL REALISM

- Four phase-aligned harmonic-limited glottal banks for higher notes; pitch-increment cache, crossfades, profile-specific spectral tilt, and phase-shaped human aspiration.
- Separate voiced/unvoiced stop closure and differentiated burst attack. No extra oscillator or resonator; SING, CXS bypass, mixer, SCR1, identity and intro retained.
- Reproducible target build; focused sanitizer, band-edge, spectral-table and legacy regressions; matched host audio examples. Net CPU gain, perceptual quality and physical OTA/DMA not verified.

# V0.17 – SING / VOCAL LEGATO

- New SING playback mode with continuous phoneme, glottal and envelope state on overlapping notes, default HOLD and pitch transition even at zero GLIDE. Preserve initial velocity, existing priority, mixer, and release behavior.
- SING follows musical pitch rather than phrase intonation; vibrato and humanization stay active. Reuse block-level route weight calculation.
- SCR1 persistence retains record sizes and loads older projects; SING mode is not readable by V0.16.
- Separate package/app identity FM-1_2717; loader and boot header unchanged. Reproducible build and targeted regressions. Physical OTA, DMA and perceptual intelligibility not verified.

# V0.16 – NATURAL ARTICULATION

- Place/voicing-specific stop closure and burst-tail profiles, faster consonant/anticipatory formant smoothing.
- Cycle-correlated glottal shimmer, continuous vibrato onset across voiced phones, gentle unstressed-vowel reduction at the control rate.
- Cached stop parameters and gain decisions; unchanged scripts, storage, dry CXS, intro and OTA. Target CPU timing unmeasured.
- Reproducible native build, focused sanitizer/regression tests and level-matched V0.15/V0.16 host A/B render. Physical validation and independently scored intelligibility pending.

# V0.15 – ADVANCED VOCAL TRACT

- Revised nasal murmur/anticipation, S/SH/TH/CH excitation, R third-band emphasis and earlier diphthong targets.
- Internal pause breath controlled by HUMANIZE and BREATH; no timing or storage-format change.
- Additional bounded English fallback rules; unchanged dictionary. Profile level trim and cached diphthong threshold/tone.
- Reproducible native build, targeted sanitized regressions and matched host A/B demo. Physical FM1 DMA and intelligibility unverified.

# V0.14 – SPEECH INTELLIGIBILITY

- Profile-specific interpolated glottal excitation, phase-aligned bass closure, differentiated stop-burst tails and frication spectra.
- Punctuation-aware phrase intonation with HUMANIZE control; partial vowel/consonant coarticulation with HOLD and grouped playback protection.
- Cached phoneme closure lengths and control-rate consonant noise scaling; unchanged dry CXS, independent mixer, storage layout, intro and updater.
- Native A/B speech render, targeted phonetic and memory tests, reproducible JieLi build. No physical hardware or independently scored speech intelligibility validation.

# V0.13 – TEXT WORKFLOW & INDEPENDENT MIXER

- SCRIPT text overview with optional advanced phoneme editor; SEL returns to original spelling, SAVE applies, unchanged text preserves phone edits.
- Direct VOICE-to-TEXT shortcut and punctuation keyboard; explicit punctuation pauses; faster consonant envelope transitions.
- Independent CXS FORMANT and HUMAN BLEND, shared resonators, smooth source and wet ramps; dry CXS parity preserved.
- Legacy storage read compatibility retained, new mixer values not supported by older firmware; same record size.
- Native screen renders and new route/text/storage tests. Physical hardware and human intelligibility remain unverified.

# V0.12 – DEEP OPTIMIZATION

- Halve native display scratch allocation; preserve all 143 intro frames, 48-line RGB565 stripes and OTA scratch.
- Move preset diagnostic signatures from regular RAM to the newly freed pool.
- Cache frication shape per phoneme; PCM regression and all-profile kernel hash match V0.11.
- Separate VOICE/CHARACTER controls from status strips; improve SYSTEM INFO and AUTO LOAD spacing.
- Host-run target LCD commit with guarded scratch, both CRT states and changed-band checks.
- No change to SCR1, preset capacity, CXS/FX or OTA loader. Hardware validation and speech quality improvements remain open.

# V0.11 – REALTIME PERFORMANCE / UI CLEANUP

- Separate SCRIPT status and knob zones; smaller encoders, complete STRESS label and fixed footer.
- Preserve eight presets with 274-byte lossless RAM records; SCR1 unchanged.
- Avoid duplicate formant target calculation at phone transitions and reject out-of-window coarticulation earlier.
- Native layout, storage and audio regression checks.

# V0.10 – OPTIMIZATION

- Double the vocal snapshot capacity from four to eight through lossless RAM-only packing (466 to 298 bytes per snapshot).
- Keep SCR1/SSW1 on-flash formats and verify byte-exact legacy roundtrip.
- Add eight ROM vocal templates, selected by REC from SCRIPT; no audio-core modification.
- Preserve original startup animation, eight FX slots and protected OTA loader.
- Physical audio and flash validation remain open.

# V0.9 – SCRIPTURE MEMORY

- Enables guarded project storage with a distinct SCR1/SSW1 format and four full vocal snapshots per project.
- Saves exact script, phonemes, timing, stress, text and character/source/mix parameters.
- Preserves the V0.8 intro and original audio core; rejects foreign banks and disables destructive format/wipe.
- Native build and flash-emulator tests pass; no physical validation, factory vocal presets or CORE2.

# RUPTURE SCRIPTURE changelog

## V0.8 - EXPRESSION & INTRO RESTORE
- Restored the actual original RGB logo and BIOS/DOS frame decoder, with SCRIPTURE-specific ending and executable name. Preserved original frame timing and boot gates. All 143 rendered frames verified.
- SCRIPT SELECT edits stress on the vowel of the selected syllable; K1 continues to select slots.
- VOCAL CXS ROUGHNESS now adds bounded external-carrier drive; HUMAN and dry CXS paths unchanged.
- Native build repeated byte-identically, targeted regression suite passed. No physical hardware validation. Storage and CORE2 remain disabled.

## V0.7 - VOCAL CXS
- Reuse the shaped CXS carrier as the voiced excitation of the existing formant tract, with bounded DC removal and 128-sample source crossfade.
- CHARACTER: SEL switches HUMAN / VOCAL CXS; ALGORITHM controls original dry-to-voice blend. Preserve phoneme noise, WHISPER, script timing and existing CXS controls.
- Added source-route tests and host demo. Original CXS regression and V0.6 HUMAN demo PCM remain byte-identical. Native build and static packaging verified. No physical hardware validation.

## V0.6 - HUMAN SPEECH ENGINE
- Added bounded fixed-time bipolar glottal closure for bass notes, tapered out above approximately 164 Hz.
- Added smoothed nasal spectral attenuation for M/N/NG, distinct dental and velar frication, and revised stop/affricate closure and burst timing.
- Expanded contextual formant anticipation to sonorant-to-vowel transitions; retained group boundaries and HOLD protection.
- Slowed pitch wander with free-running control clock through long sustain; retained HUMANIZE and VIBRATO off behavior.
- Passed previous targeted suite and 32 new context/rate/profile scenarios, including ASan/UBSan and sustained drift. CXS PCM parity retained. Build and static packaging verified; hardware performance and intelligibility unverified.

## V0.5 - VOCAL PERSONALITY
- Eight synthetic voice profiles, including additional rough male, breathy female, pitch-independent WHISPER and DEMON.
- Added CHARACTER page: THROAT, ARTICULATION, HUMANIZE, VIBRATO, and SELECT-controlled ROUGHNESS, plus ALGORITHM blend.
- Limited anticipatory vowel-to-sonorant coarticulation with unchanged script timing and HOLD exclusions.
- Fixed-point coefficient scaling, bounded pitch wander and amplitude variation; three resonators retained, no new oscillator or sample buffer.
- CXS bypass regression, eight profile signatures, 2,560 extreme/pitch/phoneme tests, ASan/UBSan, live eight-slot FX host stress, native build and static packaging verified. Storage and CORE2 remain disabled; no physical validation.

## V0.4 - HUMAN VOICE
- Added speech rate 50–200%, sustain HOLD and FINISH; integrated release tails with native ADSR without holding MIDI state.
- Added lexical stress gain/pitch emphasis, delayed subtle vowel vibrato, profile-dependent glottal source tilt and differentiated consonant frication.
- Added HOLD/FINISH/rate settings to TEXT and SCRIPT, preserved all previous speech modes and CXS PCM parity.
- Tested long holds, short gates, release codas, MIDI panic/CC120 and speed boundaries, including sanitizers.
- Archived historical engineering documents while preserving sources, licenses and tests. Storage and CORE2 remain disabled; no physical validation.

## V0.3
- Added bounded 63-character QWERTY editor and offline English text-to-phoneme compiler with 954 CMUdict entries and flagged fallback pronunciation.
- Expanded SCRIPT to 96 slots, paged eight at a time; retained manual phoneme and duration corrections.
- Added PHONE, SYLL, WORD and PHRASE grouping and optional per-group/phrase loop. Retained OFF/ONCE/LOOP semantics; short gates advance by group on retrigger.
- Added lexical stress duration, approximate syllable boundaries, transactional text commit and cancellation.
- Retained original CXS PCM parity, targeted V0.2 regression tests and static OTA protections. Storage and CORE2 remain disabled.
- Added compiler, fuzz, sanitizer, MIDI group tests, native screenshots and automatically compiled WAV demo.
- Next: sustained vowel HOLD/FINISH, speed/prosody and improved natural articulation, then isolated persistence.

## V0.2
- Expanded the source-filter voice from five vowels to 39 English phonetic targets plus silence; four experimental tract profiles.
- Added voiced/unvoiced excitation, shaped frication, stop/affricate articulation and diphthong transitions.
- Added an eight-step SCRIPT editor, independent step duration, OFF/ONCE/LOOP/STEP playback, and IRQ-protected control publication.
- Retained CXS parity in the existing PCM test. Storage and CORE2 remain disabled.
- Added native timing, articulation, stress and sanitizer tests, a native screenshot and audio demo.
- Next: text-to-phoneme, word and syllable segmentation, expanded phrase editor and sustained vowel modes.

## V0.1
- Forked from RUPTURE V2.1.5 STABLE.
- Removed active SUB oscillator and GROWL rendering; added fixed-point formant synthesis and CXS blending.
- Added five vowels, four tract profiles, breath and tone, VOICE page and initial branding.
- Disabled persistent project/global storage and experimental dual-core offload for initial isolation.
- Preserved protected boot header and OTA loader; no new web installer.
- Added targeted host audio, kernel, undefined-behavior and PCM parity tests.
- Next: consonants, phoneme transitions and script playback.
