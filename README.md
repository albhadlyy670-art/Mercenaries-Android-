# Mercenaries for Android (unofficial)

Port of *Mercenaries: Playground of Destruction* (original Xbox) based on the Black-Android host
(XboxXBE-Recomp, Vulkan 1.1, SDL3). Black's game-specific patches (src/game hooks) are switched off here because they
use addresses from Black's xbe. See `config/game.toml` for the recompiler input.

## Build the APK with GitHub Actions
1. Create a **private** GitHub repo and push this folder to it.
2. Settings -> Secrets and variables -> Actions -> New secret: `XBE_KEY` = the passphrase that decrypts `ci/default.xbe.enc`.
3. Actions tab -> "Build APK" -> Run workflow. Wait (30 to 90+ minutes), then download the `Mercenaries-APK` artifact.

## On the phone
Put the game (disc .iso, or default.xbe plus the disc files) in `/storage/emulated/0/Mercenaries`.

Status: the recompile of Mercenaries' xbe succeeds; the APK build and gameplay are not tested. Many XDK functions
(vertex shader creation, lights, DirectSound buffers) were not located in this xbe and need work. See the notes in the chat.
