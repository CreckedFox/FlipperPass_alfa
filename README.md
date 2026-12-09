<h1 align="center">FlipperPass</h1>

<p align="center"><strong>An offline password vault for Flipper Zero</strong></p>

<p align="center">
  <img alt="Flipper Zero" src="https://img.shields.io/badge/Platform-Flipper_Zero-F58220?style=flat-square">
  <img alt="C" src="https://img.shields.io/badge/Language-C-2D343C?style=flat-square">
  <a href="LICENSE"><img alt="GPL-3.0-only" src="https://img.shields.io/badge/License-GPL--3.0--only-2D343C?style=flat-square"></a>
</p>

<p align="center"><img src="docs/interface.png" alt="FlipperPass screens showing the main menu, Security settings, and Pad pass entry" width="900"></p>

FlipperPass stores usernames and passwords in an encrypted vault on a microSD card. You can unlock, edit, and lock the vault using the buttons on your Flipper Zero. For everyday use, all you need is the device and a microSD card. A computer is needed for installation, file transfers, and optional USB features.

## Quick start

1. Download `flipperpass_v4.fap` and use qFlipper to copy it to `SD Card/apps/Tools`. The verified build target is **official firmware 1.5.1** (F7, API 88.2). [Release v4.5.6](https://github.com/CreckedFox/flipperpass/releases/tag/v4.5.6)
2. On your Flipper, open **Apps → Tools → FlipperPass**. Select **Start**, choose **QWERTY** or **Pad pass**, then enter and confirm your master password.
3. Go to **Pass Menu → Add New** to create your first entry. **Password Library** opens your list of entries, and **Lock** locks the vault. The vault also locks automatically after 60 seconds of inactivity.

## Master password and security modes

| Input method | Controls |
| --- | --- |
| **QWERTY** | Use the arrow buttons to move the cursor, press **OK** to select a character, and select **Done** to submit. |
| **Pad pass** | Each press of an arrow button adds a direction. Press **Back** to erase the last direction, hold **Back** to cancel, or press **OK** to submit. |

Enter a new master password twice to confirm it. The minimum length is four characters or four directional presses. A four-press Pad pass has only 256 possible combinations. For regular use, choose a longer, unpredictable sequence.

- **Security → Mode.** New and imported vaults start in **High** mode, which keeps entry passwords hidden. **Standard** mode lets you reveal a password on an entry’s details screen for up to 30 seconds after confirmation. Switching from High to Standard requires your current master password and supports both input methods.
- **Security → Change master.** Choose an input method for your current password, then choose one for your new password. Confirm the new password using the same method you used to set it. Changing the master password rotates the vault’s root key and invalidates the existing Recovery Key.

## Privacy and recovery

- **On-device encryption.** FVLT2 encrypts the vault index and entries using AES-256-GCM. Standard unlocking uses both your master password, processed with PBKDF2-HMAC-SHA256, and a binding to your specific Flipper.
- **Recovery Key.** The Recovery Key is a separate secret made up of 32 hexadecimal characters. Store it separately from the microSD card. You can use it to transfer the encrypted vault to another Flipper.
- **Vault version checks.** Two authenticated checkpoint files verify the vault’s generation. To check for a rollback of the entire microSD card image, use the latest verification code you saved separately through **Next → Verified unlock**.
- **Optional USB features.** Entering a password from a laptop over USB and typing a password from the Flipper both require on-screen confirmation. When the Flipper types a password over USB, the connected computer receives it in plaintext. You can disable USB typing for individual entries.

Device binding relies on trusted firmware. The guide covers key management, backups, vault transfers, resets, and USB features. [User guide](docs/USAGE.md) · [Threat model and verification status](docs/SECURITY_STATUS.md)

## Build from source

```sh
git clone https://github.com/CreckedFox/flipperpass.git
cd flipperpass
python -m pip install ufbt
ufbt update --url https://update.flipperzero.one/builds/firmware/1.5.1/flipper-z-f7-sdk-1.5.1.zip
ufbt
python tests/static_checks.py
```

The build produces `dist/flipperpass_v4.fap`. In the source tree, `app/` contains the interface, `backend/` manages the vault, `fvlt2/` defines the binary format, `crypto/` implements cryptographic operations, and `tools/` contains the USB helper and the asset preparation script. [Changelog](CHANGELOG_V4.md)

## License

The FlipperPass source code is distributed under the **GNU General Public License v3.0** (SPDX `GPL-3.0-only`). The original dolphin artwork and other third-party materials retain their respective licenses and source attributions. [Full GPL-3.0 license text](LICENSE) · [Third-party notices](THIRD_PARTY_NOTICES.md)
