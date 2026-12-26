# Build on macOS (Apple Silicon)
Needs Xcode (opened once), CMake 3.22+, Git and internet (JUCE is downloaded).

    cmake -S . -B build -G Xcode
    cmake --build build --config Release
    ctest --test-dir build -C Release --output-on-failure

Output is in `build/KzzaPlugsounds_artefacts/Release/` (AU, VST3, Standalone). Builds are arm64.
- Copy the `.vst3` to `~/Library/Audio/Plug-Ins/VST3/`, then rescan in FL Studio.
- Copy the `.component` to `~/Library/Audio/Plug-Ins/Components/`, then run `auval -v aumu Kzps Kzza` and open Logic.
- Check architecture: `lipo -info` on the binary inside each bundle's `Contents/MacOS/`.

If configuring fails after an older attempt, delete `build/` and retry.

## Without a Mac build
Pushing to GitHub runs `.github/workflows/macos.yml` (Actions tab): build, tests, `auval`, downloadable plugins.
Those downloads are not notarized, so macOS may block them; a local build avoids this.
