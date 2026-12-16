# Handoff / Aufgabenübergabe
| Field | Contract |
|---|---|
| Task ID | C-OM-W06-MANAGED-STUDIO |
| Goal | 040 managed test expansion and 073–078 Studio browser checks |
| Source ref | `bcd59d62adabf856692906197143c32398af3b8a` |
| Tested baseline | `979528b4d778101613da890504ecbbb7bee834cb` |
| Target ref | `feature/c-om-managed-studio-wave6` |
| Owner | Maintainer; managed and Studio specialist roles (not running agents) |
| Allowed paths | sdk/managed/, tests/, studios/, .github/workflows/ci.yml, docs/, README.md, assets/cta/, masterclass/ |
| Constraints | Max two development packages; no paid API or unchecked merge |
| Acceptance | 168 managed oracle cases plus original smoke; real Chromium catalog/search/language/clipboard/keyboard/mobile checks |
| Evidence | [Managed job](https://github.com/Pierreg99/C-OM/actions/runs/49918175476/job/153849388677), [corrected run](https://github.com/Pierreg99/C-OM/actions/runs/49918332356), [Wave 05 CI](https://github.com/Pierreg99/C-OM/actions/runs/49884074553), [Wave 06 scope](WAVE06.md) |
| Status | 040 accepted, 168 additional cases. 073–078 awaiting corrected CI. |
| Rollback | Revert isolated commit on feature branch; no force push |
| Next owner | Maintainer verifies corrected browser run and resolves any failures |
DE: Fehlende Nachweise als NOT_RUN kennzeichnen. EN: Label missing evidence NOT_RUN.
