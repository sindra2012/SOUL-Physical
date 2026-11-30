# Security and Privacy

SOUL may process voice, conversation, and personal memory. Privacy is an architectural requirement.

## Data minimization
- Process only audio/metadata required for the active interaction.
- Do not persist raw microphone audio by default.
- Exclude transcripts, personal memory, and prompts from routine device logs.
- Define retention/deletion behavior for every service that stores conversation data.
- Make microphone/listening state visible.

## Credentials
- Keep provider and signing keys in trusted services/release infrastructure, never ESP32 firmware or this public repository.
- Use local environment files or a secret manager; commit sanitized examples only.
- Removing a secret from the latest commit does not remove it from Git history.

## Device security
- Pair devices before accepting control messages.
- Authenticate sessions and validate all payloads.
- Use command allowlists, size/rate limits, and timeouts.
- Do not expose device control to the public internet by default.
- Separate diagnostics from sensitive user data.

## User controls
Define clear microphone mute, listening, disconnect, and data-deletion controls. Permission-denied and disconnected states must be explicit.

## Secure updates
Require authenticated release metadata, signature/integrity verification, compatibility checks, and tested recovery. See [OTA and Recovery](OTA_AND_RECOVERY.md).