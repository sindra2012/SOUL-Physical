# OTA Updates and Recovery

## Status
Requirements and strategy only. OTA is not implemented and must not be enabled in a production build yet.

## Independent versions
Track firmware, protocol, configuration schema, SOUL Core, and mobile bridge versions independently. Firmware declares its supported protocol range and configuration schema compatibility.

## Required properties
1. Authenticity: accept releases only from an authorized channel.
2. Integrity: cryptographically verify image/signature, not just an unkeyed checksum.
3. Compatibility: check board, flash layout, firmware family, and protocol before install.
4. Power-loss tolerance: use supported dual-slot/rollback where available.
5. Configuration preservation: separate settings from image and migrate explicitly.
6. Observability: report stage/failure without leaking secrets.
7. Recovery: retain a wired USB/serial recovery procedure.

## Proposed lifecycle
```text
CHECK RELEASE
  -> VERIFY METADATA + COMPATIBILITY
  -> DOWNLOAD TO INACTIVE SLOT
  -> VERIFY SIGNATURE + IMAGE
  -> MARK PENDING / REBOOT
  -> BOOT + SELF-TEST
       PASS -> CONFIRM -> REPORT
       FAIL -> ROLLBACK / RECOVERY -> REPORT
```
Exact APIs and partition layout depend on selected framework/bootloader. Do not assume rollback exists until enabled and tested.

## Configuration migration
- Store an explicit schema version.
- Validate before migration; make migration deterministic and idempotent.
- Keep recoverable prior settings until successful boot confirmation.
- On failure, restore prior settings or enter safe recovery/defaults with a clear warning.
- Never log or commit credentials.

## Future release manifest
Include product/board family, firmware version, protocol compatibility range, configuration schema, image size/digest, signature/key ID, release notes, and bootloader/partition requirements.

## Required tests
Reject invalid signatures, corrupt/truncated images, wrong-board images, and insufficient storage. Test power loss during download, verification, activation, and first boot. Verify settings survive update and rollback. Define downgrade policy.

## Recovery
Document wired serial/USB recovery for the exact board after board/framework confirmation. Keep a known-good image and checksum outside the device.