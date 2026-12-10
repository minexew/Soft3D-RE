# Validation limits

**Covers:** canonical limits on automated coverage and parity claims.
**Read when:** interpreting test results, audit completion, or human-validation claims.
**Read instead:** `../conventions.md` for evidence rules; `human_validation.md` for current baseline.

These limits apply to current claims about the reconstruction. Test counts from individual
development sessions are historical and are not maintained here.

- Fixed-budget episode execution proves loading and the paths actually exercised. It does not prove
  every script conditional, combat/QTE/UI outcome, dynamic branch, or human completability.
- The inventory of 19,251 shipped host-call records is static content evidence, not dynamic branch
  coverage.
- All 217 shipped episodes and all 152 shipped SBP files have automated integration coverage,
  including production loading and entity construction. This does not replace the human walkthrough
  matrix.
- Automated save/load continuation on every day checks reconstructed state and subsequent frames. It
  does not prove native byte parity or replace human daily continuation tests.
- Exact pixel, audio, arithmetic, and state assertions cover their directed fixtures. Arbitrary
  uncaptured frames are unverified; no exhaustive audiovisual-parity claim is made.
- English-layout testing without a matching English archive is limited to applicable synthetic and
  engine paths. Chinese-only failures, skips, or exclusions are not successful English-resource
  validation.
- The bundled audio is SAU. A WAR-option build validates the alternate decoder path with applicable
  fixtures, not correct decoding of the bundled SAU resources under the wrong option.
- Live Symbian device identity, network, SMS, and haptics are not exercised. Portable tests use
  protocol fixtures and dummy, host-test, or SDL policies. `OfflineAuthorized` is test/host policy,
  not the application default.
- The recovered debug console is dead code in the analyzed build and remains opt-in.
- Closure and whole-game parity claims follow `../conventions.md`. Current issues and evidence
  requirements are in `human_validation.md` and `parity/INDEX.md`.
