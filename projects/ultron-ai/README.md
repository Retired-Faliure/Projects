# ULTRON AI Desktop Assistant

<badge-placeholder/>

**Status: source audit in progress — not yet a public release.**

ULTRON is a desktop-assistant project archive supplied for review. The archive contains a Gemini-powered assistant, voice input/output, desktop and browser automation, a developer-agent workflow, local memory, system monitoring, and a remote dashboard.

This folder is the portfolio's review record. The original source has not been copied into this repository because its upstream licensing and several security-critical components need to be resolved first.

## Current review scope

- Application architecture and startup lifecycle
- LLM integration and tool execution
- Voice capture, wake-word behaviour, and speech output
- Desktop automation and file operations
- Browser automation and browser-profile isolation
- Developer-agent code generation and execution
- Memory storage and configuration handling
- Remote dashboard authentication, transport security, uploads, and network exposure
- Dependency management, setup scripts, tests, and release packaging

## Release gates

ULTRON will not be presented as a production-ready or safe-to-run application until the following are complete:

1. Confirm redistribution rights and add the correct license and attribution.
2. Remove private keys, certificates, credentials, personal data, and machine-specific identifiers from tracked files.
3. Replace the remote dashboard's current network/authentication design with a secure-by-default implementation.
4. Put generated-code execution behind an explicit, isolated execution boundary.
5. Use isolated browser profiles by default; never silently attach to a user's personal browser session.
6. Add explicit approval for destructive or high-impact computer actions.
7. Make setup deterministic, reproducible, and non-destructive.
8. Add automated tests, static checks, and documented manual verification.
9. Verify installation and runtime behaviour on supported platforms.

## Source provenance

The supplied archive contains setup references to the upstream project [morphhyyy-cpu/ultronmain](https://github.com/morphhyyy-cpu/ultronmain). The upstream repository page did not expose a license file when reviewed. Do not redistribute or publish its source as a derivative until the owner grants permission or an applicable license is identified.

## Verification status

| Check | Status |
|---|---|
| Archive inventory | Complete: 55 project files identified |
| Initial source/security review | In progress |
| License / redistribution permission | Awaiting confirmation |
| Private-key and credential cleanup | Not started |
| Refactor and bug fixes | Not started |
| Automated test suite | Not available / not run |
| Windows runtime verification | Not run |
| Public release | Blocked |

This status is deliberately conservative: source inspection is not the same as a successful runtime test.
