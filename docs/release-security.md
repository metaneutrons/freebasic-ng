# Release credential boundaries

Publication credentials are configured only as GitHub Environment secrets. They
are never repository secrets, committed files or build artifacts. M0 creates the
environments; a channel is enabled only after its scoped credential preflight
passes.

| Environment | Purpose | Variables | Environment secret |
| --- | --- | --- | --- |
| `release` | Release Please | `RELEASE_PLEASE_CLIENT_ID` | `RELEASE_PLEASE_APP_PRIVATE_KEY` |
| `release-apt` | Ask the release hub to publish Homebrew, the AUR and APT | `ARCHIVE_DISPATCH_CLIENT_ID` | `ARCHIVE_DISPATCH_PRIVATE_KEY` |

This repository holds no credential for a package channel. The dispatch App may
start workflows of `metaneutrons/release-hub` and nothing else. The hub holds
the tap, AUR and archive credentials, checks the signed and attested release
assets, publishes exactly those files and reads the public result back.

Every environment permits deployments only from `main` and protected
`v*` release tags. A release workflow must perform a read-only
preflight before it can write to its channel.
The preflight mints an installation token and rejects it unless
`/installation/repositories` contains only the hub. `.SRCINFO` is generated from
the candidate PKGBUILD and released as a signed asset beside it.

M0 provides a manual Release Please workflow so that its App installation can
be qualified before it receives normal `main`-branch automation. M1 enables the
push trigger only after that qualification succeeds.
