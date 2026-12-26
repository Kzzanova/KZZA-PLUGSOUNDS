# KZZA PLUGSOUNDS
Phase 1: JUCE 8.0.15 GUI and plugin shell (VST3, AU, Standalone). Audio is a **test tone**.
No DAT bank is loaded or decoded. Preset and bank names are placeholders.

## Verification status (Linux x86_64 only)
| Item | Status |
|---|---|
| VST3, Standalone, both test programs | compiled |
| `core` test: tone, note release, file probe | tested |
| `plugin` test: oversized block, bank/category handlers, search, selection, 9 knob links, state recall | tested |
| VST3 with pluginval, strictness 8 | tested, passed |
| AU, arm64, macOS, FL Studio, Logic | **reviewed only** |
| `.github/workflows/macos.yml` | **reviewed only, never run** |
| Mouse interaction, listening to audio | **not tested** |

## Layout
Source/ (processor, editor, SamplerEngine/, BankParser/ read-only probe), Tests/, Resources/ (empty).
Artwork (Capitol, car, palm, piano, icons, textures) is not included yet.
JUCE has its own licence (AGPLv3 or commercial); check it before distributing.
