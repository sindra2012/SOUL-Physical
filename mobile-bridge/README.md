# Mobile Audio Bridge

The initial prototype may use a phone and connected headset for microphone capture and speech playback.

## Responsibilities
- Request and respect microphone/audio permissions.
- Capture only during an explicitly active listening session.
- Forward audio to SOUL Core over an authenticated channel.
- Play returned audio and report playback lifecycle.
- Support mute, interruption, cancellation, route changes, and disconnect.
- Send semantic events so the character can show LISTENING, THINKING, and SPEAKING.

## Non-responsibilities
- Not the canonical home of SOUL personality or long-term memory.
- Must not silently record in the background.
- Must not embed provider secrets in ESP32 firmware.

## Future replacement
Define an audio gateway interface so the phone can later be replaced by a dedicated digital microphone and verified I2S amplifier/DAC path without redesigning SOUL Core or the character renderer.

Codec, sample rate, framing, buffering, platform, and transport remain open decisions.