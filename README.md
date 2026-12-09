# ALVISSE VOCAL SUITE — GitHub Actions Prototype 0.1

## Build online
1. Create a GitHub repository, e.g. `alvisse-vocal-suite`.
2. Upload all contents of this folder to the repository root. Include the hidden `.github` folder.
3. Open **Actions** > **Build ALVISSE VOCAL SUITE VST3** > **Run workflow**.
4. When the run succeeds, download artifact `ALVISSE-VOCAL-SUITE-Windows-VST3`.
5. Extract it and copy the `.vst3` bundle to `C:\\Program Files\\Common Files\\VST3`.
6. In FL Studio, open **Options > Manage plugins** and run **Find plugins**.

A push to `main` also starts a build. Artifacts are retained for 14 days.

## Current prototype
Starter DSP: input/output gain, gate, high-pass filter, compressor, saturation and limiter. The horizontal blue UI is an early scaffold.

Not yet implemented: pitch correction, de-esser, double, chorus, delay, reverb, live spectrum/waveform, drag-and-drop module reordering, and full preset management. The waveform graphic is decorative. This is not yet a finished commercial vocal suite.

If the GitHub build fails, share the failed Actions log so the source can be corrected.
