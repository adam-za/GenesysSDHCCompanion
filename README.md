# 🧩 GenesysSDHCCompanion

An optional Lilu plugin for [GenesysSDHC](https://github.com/adam-za/GenesysSDHC), bringing accurate Genesys Logic card reader metadata to macOS.

[![Latest release](https://img.shields.io/github/v/release/adam-za/GenesysSDHCCompanion?include_prereleases&style=flat-square)](https://github.com/adam-za/GenesysSDHCCompanion/releases)
[![Downloads](https://img.shields.io/github/downloads/adam-za/GenesysSDHCCompanion/total?style=flat-square)](https://github.com/adam-za/GenesysSDHCCompanion/releases)
[![Stars](https://img.shields.io/github/stars/adam-za/GenesysSDHCCompanion?style=flat-square)](https://github.com/adam-za/GenesysSDHCCompanion/stargazers)
[![Open issues](https://img.shields.io/github/issues/adam-za/GenesysSDHCCompanion?style=flat-square)](https://github.com/adam-za/GenesysSDHCCompanion/issues)
[![Lilu](https://img.shields.io/badge/Lilu-1.7.2%2B-blue?style=flat-square)](https://github.com/acidanthera/Lilu)
[![License](https://img.shields.io/badge/license-BSD--3--Clause-blue?style=flat-square)](LICENSE.txt)

**Current version: 0.1.0 · Active development**

[📦 Downloads](https://github.com/adam-za/GenesysSDHCCompanion/releases) · [🐛 Report an issue](https://github.com/adam-za/GenesysSDHCCompanion/issues) · [📋 Changelog](CHANGELOG.md)

![Genesys Logic GL9750 identified in macOS System Information](docs/screenshots/systeminfo.png)

The companion is optional and not required for reading or writing SD cards.

## 📊 Project tracker

| Feature | Status |
|---|---|
| Lilu plugin loading | ✅ Verified |
| GL9750 model and PCI identity | ✅ Verified in IORegistry |
| Standard PCI model metadata | ✅ Published |
| GL9755 and GL9767 metadata | 🧪 Hardware testing pending |
| Dedicated System Information Card Reader pane | ⏳ Not supported |

## 💻 Compatibility

| Reader | PCI ID | Status |
|---|---|---|
| Genesys Logic GL9750 | `17A0:9750` | ✅ Verified on ThinkPad T14 Gen 2i, macOS Sequoia 15.8.3, with GenesysSDHC through 0.8.5 |
| Genesys Logic GL9755 | `17A0:9755` | Untested |
| Genesys Logic GL9767 | `17A0:9767` | Untested |

The plugin preserves the real PCI identity and does not handle SD card I/O. It works independently of the main driver's selected transfer mode, including UHS-I and ADMA2. PCI and Storage reporting may display the model where macOS accepts third-party metadata; the dedicated System Information **Card Reader** category is not currently supported.

## 📦 Installation

- Intel macOS Monterey through Sequoia (Sequoia is hardware-tested).
- [Lilu 1.7.2](https://github.com/acidanthera/Lilu/releases/tag/1.7.2) or compatible later release.
- [GenesysSDHC 0.6.0](https://github.com/adam-za/GenesysSDHC/releases) or compatible later release.

1. Download `GenesysSDHCCompanion.kext` from [GitHub Releases](https://github.com/adam-za/GenesysSDHCCompanion/releases).
2. Extract the archive if applicable and copy the kext to `EFI/OC/Kexts`.
3. Add it to `Kernel → Add` using ProperTree's OC Snapshot, ensuring this load order:

   1. `Lilu.kext`
   2. `GenesysSDHC.kext`
   3. `GenesysSDHCCompanion.kext`

4. Validate the configuration and reboot.

## ⚙️ Boot arguments

No extra boot arguments are needed for normal operation.

| Argument | Behavior |
|---|---|
| `-gsdcoff` | Disable the companion |
| `-gsdcdbg` | Enable debug logging in debug builds |

## 🔧 Troubleshooting

```sh
kmutil showloaded | grep -i GenesysSDHCCompanion
ioreg -r -c GenesysCompanionReporter -l -w0
system_profiler SPPCIDataType SPStorageDataType
```

Expected: `GenesysSDHCCompanionStatus = MetadataPublished` with the correct controller model and PCI identity.

## 🛠️ Building from source

Most users should use the prebuilt kext from [Releases](https://github.com/adam-za/GenesysSDHCCompanion/releases). To build from source instead, install Xcode and obtain [MacKernelSDK](https://github.com/acidanthera/MacKernelSDK) and the official [Lilu 1.7.2 DEBUG package](https://github.com/acidanthera/Lilu/releases/tag/1.7.2). Place `MacKernelSDK/` at the repository root and extract the DEBUG `Lilu.kext` outside the repository (it contains the plugin SDK).

```sh
LILU_SDK="/path/to/Lilu.kext" sh tools/build.sh
```

If the SDK is at `../resources/macos/Lilu.kext`, omit `LILU_SDK`. The script builds both configurations and puts the finished ZIPs in the parent directory of the repository:

```text
GenesysSDHCCompanion-0.1.0-DEBUG.zip
GenesysSDHCCompanion-0.1.0-RELEASE.zip
```

Each archive contains the kext and its matching dSYM. Temporary build files are removed automatically; existing archives are not overwritten. Use **RELEASE** for normal use and **DEBUG** for troubleshooting. Only the kext belongs in the EFI.

## 📄 License and disclaimer

Licensed under BSD-3-Clause; see [LICENSE.txt](LICENSE.txt). Developed with assistance from **[ChatGPT Codex](https://github.com/openai/codex)**. The project is under active development and provided as-is, without warranty.

## 🙏 Credits

- [adam-za](https://github.com/adam-za) — project and hardware testing.
- [vit9696](https://github.com/vit9696) and [Acidanthera](https://github.com/acidanthera) — [Lilu](https://github.com/acidanthera/Lilu) and [MacKernelSDK](https://github.com/acidanthera/MacKernelSDK).
- [FireWolf](https://github.com/0xFireWolf) and contributors — optional companion design inspiration from [RealtekCardReaderFriend](https://github.com/0xFireWolf/RealtekCardReaderFriend).
- [Apple](https://www.apple.com/) — for macOS and [IOKit/XNU](https://github.com/apple-oss-distributions/xnu). See [Apple Open Source](https://github.com/apple-oss-distributions).
