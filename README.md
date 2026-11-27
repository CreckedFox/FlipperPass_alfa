# FlipperPass v4.5.5

FlipperPass is an offline password vault for Flipper Zero. This build targets official firmware SDK 1.5.1 (F7, API 88.2).

```sh
ufbt
python tests/static_checks.py
```

With a matching firmware checkout, copy the project to `applications_user/flipperpass_v4` and run `./fbt fap_flipperpass_v4`.

## Create and use a vault

Use the D-pad to move on QWERTY and OK to press a key. ABC/Sym/abc switches layouts, Del erases, and Done submits the field. On Welcome, choose **Help**, **Start** to pick an input method, or **Next** for verified unlock, backup restore or import. Creating or importing a vault requires a master password of at least 4 characters, entered twice. Existing vaults accept the password they were originally created with. **Security → Change master** changes the password, rotates the vault encryption key and clears recovery enrollment. Enroll a Recovery Key again afterwards.

New and imported vaults start in **High**. **Security → Mode** switches between High and Standard. Switching to Standard requires the current master password. In Standard, press Down on the record details and confirm to show the password for up to 30 seconds. Press Down again to hide it. The vault locks after 60 seconds of inactivity. Failed authentication attempts pause further attempts for three seconds during the running app session.

In the library, OK opens a record and Right adds one. In record details, Right edits and Left opens the delete confirmation. While editing, select Done to advance to the next field. Hold Right in the password field to generate a 24-character password. Editing a previously USB-blocked record to allow USB typing requires the master password. For an allowed record, OK opens the USB confirmation. Connect a USB host, confirm and wait for the five-second countdown. Press Back to cancel. The expected domain is a reminder. The keyboard sends to the focused host window using a US layout. Keep that window focused throughout.

## Recovery Key and transfer

1. Unlock the source vault and open **Security → Set Recovery Key** or **Rotate Recovery Key**. Record all 32 hexadecimal characters separately, re-enter them and confirm with the current master password. Enrollment and rotation create a fresh vault encryption key and re-encrypt the records. This also applies when rotating a key previously enrolled with version 4.1.
2. Close the app. Copy the source `/ext/apps_data/flipperpass/vault.db` into the destination SD card as `/ext/apps_data/flipperpass/transfer.fvlt2`. The destination FlipperPass folder must be free of an existing database, backup or checkpoint files. Use a fresh card or a separate copy of the destination folder to preserve an existing vault.
3. On the destination, select **Next → Import vault** and enter the Recovery Key. To verify freshness independently, enter the separately saved source check code at **Verify Import**. Press OK with the code field empty to import using the Recovery Key alone.
4. Set and repeat a new master password. The destination has a fresh vault ID, root key and device binding and starts in High. The original source file is preserved.

Historical backups remain encrypted with the keys in use when those files were created. A previously compromised key and matching backup remain sensitive. Changing the vault keys does not change passwords at the services where those passwords are used.

## Rollback checks and explicit backup restore

For newly written vaults, normal unlock requires two matching authenticated checkpoints for the current generation. An interrupted publication can resume from its staged file when that file matches the checkpoint recorded for staging. A valid but old backup requires an explicit restore.

For a full-image rollback check, record the latest code from **Security → Show check code** separately from the microSD. On **Welcome**, choose **Next → Verified unlock**, enter that code and then enter the master password. Refresh the code after each change, including upgrade, password change or Recovery Key rotation. Official firmware 1.5.1 maps `/int` to microSD, so the bundled FAP cannot automatically detect rollback of the entire card.

To restore a backup on the original device, choose **Next → Restore backup** from **Welcome**. Enter the master password that applies to the backup. Check the displayed version and confirm to restore. The app saves verified copies of the old files into `/ext/apps_data/flipperpass/before-restore` before publishing. It refuses to overwrite an existing archive folder. The restored vault starts in High and requires fresh Recovery Key enrollment.

Existing v4.0 and v4.1 vaults are upgraded at first successful unlock. Back up your files first and record a new check code after the upgrade. See [Security status](docs/SECURITY_STATUS.md) for the remaining hardware tests.

## Laptop keyboard over USB

1. Connect the Flipper directly to a trusted computer and close qFlipper if it occupies the port.
2. Select **USB** on the on-device password keyboard. FlipperPass exposes a second USB serial interface.
3. On the laptop, install the helper dependency with `python -m pip install pyserial`. Run `python tools/flipperpass_usb_input.py --list` and identify the second Flipper port. Run `python tools/flipperpass_usb_input.py PORT` with that port.
4. Type a printable ASCII password into the hidden prompt. On the Flipper choose **OK Use**, then **Done** on the keyboard. Back cancels. The helper sends the password over the USB cable in plaintext. Use physical input when you do not trust the computer.

## Unlock performance

Normal unlock runs on a separate worker. Back discards the result once the current operation finishes. It keeps the database format and PBKDF2 iteration count. PBKDF2 reuses its fixed HMAC SHA-256 prefixes. The authenticated full-file checkpoint is verified on unlock, and each record is authenticated when opened. Legacy files and imports still validate each record during loading. Timing on physical hardware remains to be measured.

## Interface and dolphin artwork

On **Welcome**, start with **QWERTY** or **Pad pass**. Use QWERTY for existing text passwords. Pad pass enters a sequence of direction taps, with Back to erase, hold Back to cancel, and OK to submit. Fresh Pad pass vaults require at least 4 taps and repeat confirmation. The four directions map to uppercase U, D, L and R. If using QWERTY to enter that same credential, use these uppercase letters in the same order. Use a longer, unpredictable master password for daily use. A four-tap Pad pass has only 256 possible sequences.

Install `dist/flipperpass_v4.fap` on the Flipper. The firmware extracts the bundled artwork automatically when the app launches. Welcome uses the official thumbs-up dolphin. Unlocking shows the official waiting dolphin and a rotating dot indicator next to the status text. See `extras/dolphin/README.md` for artwork sources and licensing.

## Reset after a forgotten master password

From **Welcome → Next**, choose **Reset vault** beside **Restore backup**. Read the confirmation screen, hold **OK** for at least two seconds, and then release it. Press **Back** to cancel.

Reset deletes the local vault, backup, staged file, both checkpoints, the local import file and the app's `before-restore` archive. A new vault starts with default settings in High mode. The FAP, dolphin artwork, copies saved elsewhere, and other apps' files are outside the reset. This is ordinary file deletion on the SD card.

If the SD card reports an error the app reports an incomplete reset. Check the card, then repeat the reset to finish removing anything still present.
