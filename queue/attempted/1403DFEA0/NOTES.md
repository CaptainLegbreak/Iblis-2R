
## 2r-lanes0709-esk (esk), 2026-12-16 17:27:07

Retested baseline plus const pointee argument, const member, void user-data callback parameter, C++17 and pointer return hypotheses. All reproduce the same 10-byte difference and extra this-pointer copy (original tail jump uses r9, ours r10). Baseline source retained; no semantic guesses adopted.
