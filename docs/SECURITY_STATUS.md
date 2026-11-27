# FlipperPass v4.5 security and test status

## Implemented

- A normal open requires the master password and the device binding. A Recovery Key remains an independent recovery credential. Recovery enrollment and rotation, master-password change and backup restore all create fresh root key material and re-encrypt the vault.
- High to Standard, Recovery Key enrollment or rotation, and removing an existing record's USB block require fresh master-password verification in the backend.
- USB typing uses a cancellable countdown after connection. Back or a lost connection ends the session. The device cannot verify host identity, application focus or the expected domain. Password text is fetched after the countdown and cleared at the end.
- Record detail state holds metadata. Standard mode's separate reveal buffer is cleared after 30 seconds, or when leaving the reveal context or locking. Editing retains a draft while active, and transient parsing buffers are wiped after use.
- New and imported vaults require a confirmed master password of at least 4 characters. Incorrect credentials incur a three-second in-app delay. The delay is session-local.
- Newly written files require two matching authenticated current checkpoints. A verified staged file can finish publishing if its staging checkpoint survived. A missing checkpoint with no matching staged file requires explicit backup recovery. The recovery UI authenticates the backup, displays its version and verifies archived source files before publishing a new High-mode vault.
- An independently stored check code is required to detect a full microSD image rollback. The removable FAP trusts the loaded firmware, and slot 11 does not isolate the plaintext device factor from the executing firmware.

## Verification

The FAP built with official SDK 1.5.1 (F7, API 88.2). Static checks and host regression tests with simulated storage, time, USB and crypto covered key rotation, reauthentication, master-password changes, High and reveal expiry, connection loss and Back cancellation, checkpoint failure, staged resumption and explicit backup restore. Migration tests used fixtures from the 4.0 and 4.1 builds. The FVLT2 header parser also passed 100,000 randomized inputs under AddressSanitizer and UndefinedBehaviorSanitizer.

Before release, check on physical hardware.

1. Run crypto known-answer tests on the official HAL and exercise enclave errors. Verify migration and import using two devices.
2. Use a disposable card and cut power during temporary writes, checkpoint writes and database publication. Verify both safe resumption and explicit backup restoration, including the original-file archive.
3. Use a test editor to verify the USB countdown, no Enter, Back, disconnect and reconnect, and restoration of the prior USB mode.

## v4.3 input and unlock

- The on-device keyboard masks password fields. USB input is opt-in and sends a password in plaintext over a direct connection. The computer can see the input. Enable it only on a trusted computer and confirm acceptance on the device.
- Unlock runs in a worker. Back requests that its result be discarded after the worker finishes.
- PBKDF2-HMAC-SHA256 keeps its existing iteration limits and matches OpenSSL for the 18 tested length and iteration combinations. Normal unlock still checks the authenticated digest of the full vault. Per-record tags are checked when records are opened, and the full record validation remains in migration and import paths.
- The new USB input and unlock timing still need testing on a physical Flipper.

## v4.5 password policy

The minimum master-password length is four for both QWERTY and Pad Pass. PBKDF2 parameters and device binding are unchanged. A four-tap Pad Pass has only 256 possible sequences, and the three-second retry delay is session-local. A longer unpredictable password is safer for a vault that stores real credentials.
