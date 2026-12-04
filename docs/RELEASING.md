# Releasing Sillage

Sillage uses two long-lived branches and annotated version tags. The rule is simple: **work on `develop`,
release from `master`, tag on `master`**.

## Branches

| Branch | Purpose | CI |
| --- | --- | --- |
| `develop` | day-to-day features, fixes and musical work | `tests.yml` on every push and PR |
| `master` | the released history; only merges from `develop` | `tests.yml` on every push |
| `main` | legacy branch kept at the 1.8.10 history; do not add new work | as configured |

Feature branches are short-lived and branch from `develop`, then merge back into `develop`:

```sh
git switch develop
git pull --ff-only
git switch -c feat/gravity
# work, test, commit
git switch develop
git merge --no-ff feat/gravity
git push origin develop
```

## Release checklist

1. **Start from a clean `develop`.** `git status` shows nothing.
2. **Bump the patch version** (semver): `1.8.11`, `1.8.12`, … Never jump a minor or major version for a
   normal feature; a patch is a coherent musical improvement, a minor is a new family of features.
3. **Update the documents in the same commit:**
   - `CHANGELOG.md` — a new section at the top, dated `(YYYY-MM)`;
   - `README.md` — highlights and the `build/sillage-X.Y.Z.fwsc` paths;
   - `SILLAGE_MANUAL_EN.md` and `SILLAGE_MANUAL.md` — the controls and pages that changed;
   - `docs/SILLAGE_STYLE_GUIDE.md` — any new musical rule;
   - `web-sim/firmwares.json` — version and one-line `about`.
4. **Run the host suite:** `sh tests/run_tests.sh` (Linux: `CC="cc -D_DEFAULT_SOURCE -Wl,--no-as-needed -lm" sh tests/run_tests.sh`).
5. **Build the device package:** `./build.sh --release 1.8.11`. Check the RAM, pool, stack and package lines.
6. **Copy the package** to `web-sim/sillage-current.fwsc` and to the ROM library.
7. **Commit and push `develop`.**
8. **Merge into `master`** with a merge commit:

   ```sh
   git switch master
   git pull --ff-only
   git merge --no-ff develop -m "release: v1.8.11"
   git push origin master
   ```

9. **Tag the release on `master`** with an annotated tag:

   ```sh
   git tag -a v1.8.11 -m "Sillage 1.8.11"
   git push origin v1.8.11
   ```

   The tag triggers `release.yml`, which builds the `.fwsc` and publishes the GitHub release. A **public**
   repository uses the FM-1 Firmware Hub's shared builder and its signed attestation; a **private** repository
   builds with the same JieLi toolchain and AC79 SDK but without an attestation (GitHub only offers attestations
   to private repositories on Enterprise Cloud). Do not tag a commit that is not on `master`.

## What a version means

- **Patch (`1.8.10` → `1.8.11`)**: a musical or control improvement inside the current architecture; no
  incompatible project or page changes. A saved session keeps working (the state loader migrates the prefix).
- **Minor (`1.8` → `1.9`)**: a new family of pages, a new generation model, or a change that intentionally
  redefines the World/seed behaviour. Document the migration.
- **Major (`1.x` → `2.0`)**: a new platform contract or a break that needs a different project format.

## Sound and screen changes

A release that intentionally changes the sound carries the `changes-sound` label and its renders; one that
changes only the screen carries `changes-screen`. A change that should not move samples must pass
`tools/same_samples.py`. This keeps a "no accidental change" release honest.
