# Wave 06 — Managed SDK and Studio
Two development packages. Managed Linux .NET 8 native ABI: existing six smoke checks plus 162 arithmetic boundary combinations, five checksum vectors and one null guard (168 additional cases). This is scoped behavioral test expansion, not measured line coverage; Windows/macOS managed ABI remains unverified. FNV-1a is not cryptographic.
Studio: accessible skip link, clear/search empty state, unique link labels, command focus and clipboard fallback. Real Chromium tests cover 12 cards, DE/EN links, search, both dialects and samples, actual clipboard and simulated denial, 390px viewport, labels and keyboard focus. Not full WCAG compliance or GitHub README rendering. Native debugger and desktop/mobile packages remain open.
## Reproduce
Use existing managed CI commands. For browser tests, install playwright@1.58.2 into a temporary directory, install Chromium, set NODE_PATH to that directory's node_modules, run node --test tests/browser/studio.e2e.cjs. See [CI](../.github/workflows/ci.yml). New gates NOT_RUN until CI results.

## CI repair
Initial run 49918175476, job 153849388632 failed before browser execution: Playwright 1.58.2 does not support Chromium installation on ubuntu26.04-x64. Browser job only pinned to ubuntu-24.04. Revalidation required.

## Evidence snapshot
Managed 168/168 passed in [job 153849388677](https://github.com/Pierreg99/C-OM/actions/runs/49918175476/job/153849388677). Browser job completed without verified four-test success; keep gates open. Corrected [run](https://github.com/Pierreg99/C-OM/actions/runs/49918332356): 6/9 successful at inspection.

Chromium ran 3/4 successfully after the OS fix; the search test expected one result instead of two. Corrected assertion verifies both matching headings. Full revalidation pending.
