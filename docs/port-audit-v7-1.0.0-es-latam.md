# V7 Player 1.0.0 port audit — ES-LATAM

Base: `feature/es-latam` at `bbdbd3bd64eb0efd28bc6b2c6c6d3603f904bc4b`.
Reference: public `realityofai32-stack/PS4-IPTV-STREMIO` branch `main`.
Working branch: `feature/v7-1.0-port-review`.

## Findings from source-tree comparison

The reference contains these subsystems that are not present as matching modules in the ES-LATAM tree:

- Hardware decode: `src/player/hwdec/` (broker, FFmpeg bridge, core, validated backend/session, platform ABI).
- HDR/colour processing: `src/player/colour/` (CPU/GPU implementations, shader/kernel tables and bridge).
- Stream suitability: `src/iptv/stream_quality.*`, `stream_facts.*`, `src/app/stream_choice.*`. The quality/facts modules are now ported; Stremio's initial candidate is ranked for PS4 fit. The full source chooser and a separately selectable best-4K option are still pending.
- Audio processing: `src/player/audio_fx.*`. The filter-plan module, settings and VOD playback hook are now ported; host tests are being added/run. Live-TV preference toggles and console validation remain pending.
- Subtitle subsystem: `subtitle_style.*` and a settings editor with presets are now ported, including migration of the old size/position/shadow settings. Advanced subtitle text/render/layers, external subtitle loading and preview UI remain pending.
- Safe diagnostic export: `src/app/diagnostics_export.*`.

The ES-LATAM branch already has pPlay/mpv playback, track selection, subtitle font support, stability/image presets, stream preflight checks and a PS4 PKG workflow. It does **not** have direct module equivalents for the subsystems listed above. Therefore these cannot be safely enabled by adding menu options alone.

## Port order and acceptance gates

1. **Stream suitability** — scoring/classification and HLS facts are present; Stremio candidates now rank by PS4 fit. Still needed: expose a stream list and an explicit best-4K alternative in the UI, plus connect HLS variant facts to the existing selector.
2. **Subtitle styling** — the 10-field style editor and presets are connected to VOD playback and persisted with migration. Remaining text/layer rendering features are separate work.
3. **Audio processing** — surround downmix limiter plus optional dialogue enhancement/night mode are connected to VOD track selection. The decoder's reported channel count is also handled when track metadata lacks it. Verify filters on the PS4 FFmpeg build and test on console.
4. **Safe diagnostics export** — a safe local text export is now available in Settings > Diagnostics. It masks URLs, hostnames, IP addresses and registered credentials; it writes `/data/PS4IPTV/diagnostics-export.txt` for retrieval over FTP. This is not yet the upstream ZIP export.
5. **HDR10/HLG-to-SDR and GPU scaling** — port only with the matching shader/compiler and GPU dependencies; default off on unvalidated PS4 Pro paths.
6. **Hardware H.264 decoding** — last, because the reference uses a sizeable PS4-specific broker/backend/ABI and validated paths. Require fallback to software decode and runtime validation on console.

## Safety constraints

- Keep `feature/es-latam` unchanged; this is a separate integration branch.
- Do not copy the reference's whole `CMakeLists.txt` or replace the pPlay backend wholesale.
- Do not claim PS4 Pro compatibility until a PKG has built and playback has been tested on the target console.
- Preserve GMN Scale and the existing Spanish image/aspect/timer controls.
- Build artifact must have a new, distinct PKG filename and be validated before sharing.

## Status

Implementation started on this branch:
- Ported: `stream_quality.*`, `stream_facts.*`, `audio_fx.*`, `subtitle_style.*`.
- Integrated: Stremio stream auto-ranking for PS4 suitability; full subtitle style settings/presets and legacy migration; audio downmix limiter and optional dialogue/night processing for VOD.
- Added host tests for stream quality, HLS facts, subtitle style and audio filter plans; GitHub Actions host validation is running.
- Not yet ported/integrated: full source chooser with explicit best-4K option, HDR/HLG tone mapping, GPU 4K scaling and hardware H.264 decoding.
- Host validation initially reported a missing-translation-table failure for the newly added keys; Turkish translations have now been added and the latest validation run is pending.
- No PS4 PKG has been built or tested on a PS4 Pro yet.
