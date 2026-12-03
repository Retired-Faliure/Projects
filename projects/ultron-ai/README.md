# ULTRON AI Desktop Assistant

<badge-placeholder/>

**Status: engineering baseline published — runtime validation and release hardening remain in progress.**

ULTRON is a Gemini-powered desktop assistant with voice interaction, desktop and browser automation, a developer-agent workflow, local memory, system monitoring, and an optional web dashboard.

## Dedicated repository

The source baseline and ongoing engineering work now live in the standalone repository:

**[Retired-Faliure/Ultron-AI](https://github.com/Retired-Faliure/Ultron-AI)**

Useful entry points:
- [Project README](https://github.com/Retired-Faliure/Ultron-AI/blob/main/README.md)
- [Security policy](https://github.com/Retired-Faliure/Ultron-AI/blob/main/SECURITY.md)
- [Security hardening record](https://github.com/Retired-Faliure/Ultron-AI/blob/main/docs/SECURITY_HARDENING.md)
- [Privacy notes](https://github.com/Retired-Faliure/Ultron-AI/blob/main/docs/PRIVACY.md)
- [Architecture overview](https://github.com/Retired-Faliure/Ultron-AI/blob/main/docs/ARCHITECTURE.md)
- [Engineering roadmap](https://github.com/Retired-Faliure/Ultron-AI/blob/main/docs/ROADMAP.md)

## Work completed in the published baseline

- Imported the 40 text source modules/assets from the supplied archive.
- Replaced the setup downloader with a local virtual-environment setup flow.
- Excluded the archive's private TLS keys/certificates and local secrets from Git.
- Changed browser automation to use ULTRON-owned profiles instead of personal browser profiles.
- Removed the process-wide subprocess monkey patch.
- Made the dashboard localhost-only by default; LAN binding requires explicit opt-in and TLS.
- Removed automatic firewall modifications.
- Added pairing attempt throttling and eight-character one-time codes.
- Added explicit confirmation for destructive and overwrite file operations.
- Disabled generated-code execution and package installation by default; added project-path traversal checks.
- Added CI for Python compilation and regression tests.

The archive's original HTML dashboard pages were not faithfully preserved by Dropbox's text extraction, so the repository now contains a smaller replacement command interface rather than claiming to have restored the original visual dashboard.

## Current verification

| Check | Status |
|---|---|
| Source import and repository hygiene | Complete |
| Private-key exclusion | Complete |
| Initial security hardening | Complete |
| Python compilation in GitHub Actions | Passed |
| Regression tests in GitHub Actions | Passed |
| Windows GUI/audio/browser integration | Not yet tested |
| LAN dashboard security review | Incomplete |
| Full test coverage and dependency lock | In progress |
| License and final author attribution | Still to be documented with the original author |
| Production release | Not ready |

A passing compile and small unit-test suite do not establish that the desktop application works on every machine or that the dashboard is production-secure.

## Release policy

Do not enable LAN dashboard access or autonomous code execution for everyday use until the remaining security work and manual integration tests are complete. See the dedicated repository's [security hardening checklist](https://github.com/Retired-Faliure/Ultron-AI/blob/main/docs/SECURITY_HARDENING.md).
