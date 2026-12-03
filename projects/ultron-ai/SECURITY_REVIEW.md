# ULTRON — Initial Security and Engineering Review

**Review basis:** read-only inspection of the supplied archive `Document from Aniruddha` on 2026-12-03. This is an initial static review, not a penetration test or runtime audit.

## Release-blocking findings

### 1. Private-key files are present in the archive

The archive contains:

- `config/certs/jarvis.key`
- `config/certs/ultron.key`

Both files contain PEM private-key markers. They must not be committed to a public repository. Replace them with per-installation certificates or a documented local certificate-generation flow, and add broad ignore rules for private keys and local certificate material. If these keys have ever been shared or used outside a disposable development environment, rotate/revoke them.

### 2. Remote dashboard is exposed beyond localhost

The dashboard binds Uvicorn to `0.0.0.0:8000` and may also start a TLS listener on port 8001. Startup calls a firewall helper that can attempt elevated firewall changes. The service therefore has LAN exposure by design.

The current code also:
- Falls back to plain HTTP when the expected certificate files are absent.
- Creates a browser session token from an unauthenticated request to `/`.
- Uses a six-character, short-lived pairing PIN without an evident login rate limiter in the inspected route.
- Uses AES-CBC encryption without an authentication tag in its custom encrypted-command path.
- Accepts a token in a URL query parameter for file downloads.

**Required redesign:** bind to loopback by default; make LAN access an explicit opt-in; use HTTPS with a trusted/local certificate workflow; use established session cookies or bearer tokens with strict expiry, revocation, and rate limiting; use authenticated encryption (for example AES-GCM); avoid putting credentials in URLs; add upload quotas, type checks, and CSRF/origin protections where applicable. Never silently modify the firewall or network profile.

### 3. Developer agent executes generated code on the host

The developer-agent module writes model-generated files, installs dependencies with pip, and executes a generated run command through `subprocess.run`. The inspected flow does not establish a strong sandbox boundary.

**Required redesign:** separate planning from execution; show a human-readable plan and diff; require explicit user approval; run only in a disposable, least-privilege environment with restricted filesystem and network access; enforce command allow-lists and resource limits. A working-directory restriction alone is not a sandbox.

### 4. Browser automation can use personal browser profiles

The browser automation module discovers and launches persistent contexts using real Chrome/Edge/Firefox/Brave/Opera profiles. Those profiles may contain authenticated sessions and private browsing data.

**Required redesign:** use an ULTRON-owned isolated profile by default. Personal-profile access must be a clearly labelled opt-in with a separate confirmation and should never be required for ordinary browsing automation.

### 5. Redistribution rights are unresolved

The archive's setup script references [morphhyyy-cpu/ultronmain](https://github.com/morphhyyy-cpu/ultronmain). The upstream repository page did not expose a license file during this review. A README section saying contributions are welcome is not a software license.

**Required action:** obtain written permission or identify an applicable license before publishing the upstream source or a derivative. Preserve required attribution and notices.

## Additional engineering issues

- The setup script points at two different upstream URLs (`morphhyyy-cpu/ultronmain` and `morphhyyy-cpu/ULTRON`), making the fallback path inconsistent.
- It attempts to clone into the application directory, installs unpinned dependencies, upgrades pip automatically, and can launch the application immediately after setup.
- The requirements file includes overlapping Gemini SDK packages and has no lock/constraints file.
- The main entry point globally monkey-patches `subprocess.Popen` on Windows and strips `startupinfo`; this can change behaviour for every module in the process.
- File-management functions support create, move, copy, rename, and trash operations. Add explicit approval for destructive operations and tests for symlink/path traversal edge cases.
- The wake-word service uses Google Web Speech recognition, which can send captured speech to a remote service. Disclose this clearly and provide a genuinely offline mode.
- The UI exposes camera-stream methods that currently raise `NotImplementedError`; documentation should not imply the feature is implemented.
- Runtime memory and user-specific configuration must remain local and excluded from version control.
- Dependencies should be separated into feature groups so a user who does not need camera, voice, dashboard, or browser automation does not install every heavy dependency.

## Recommended target architecture

```text
ultron/
├── pyproject.toml
├── README.md
├── LICENSE
├── .gitignore
├── .env.example
├── src/ultron/
│   ├── app.py
│   ├── config/
│   ├── core/
│   │   ├── llm/
│   │   ├── orchestration/
│   │   └── permissions/
│   ├── interfaces/
│   │   ├── desktop/
│   │   ├── voice/
│   │   └── dashboard/
│   ├── tools/
│   │   ├── browser/
│   │   ├── filesystem/
│   │   ├── system/
│   │   └── developer/
│   ├── memory/
│   └── observability/
├── tests/
│   ├── unit/
│   ├── integration/
│   └── security/
├── docs/
└── scripts/
```

The target design should use typed configuration, dependency injection, structured logging, explicit tool permissions, narrow interfaces, deterministic dependency management, and testable service boundaries.

## Validation still required

No claim is made that the supplied application currently passes syntax checks, imports, unit tests, integration tests, Windows startup, microphone capture, dashboard pairing, or hardware/peripheral checks. Those checks must be performed after the code is available in a working development environment.
