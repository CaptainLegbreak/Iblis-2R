
## 2r-lanes0709-esk (esk), 2026-12-17 11:27:15

2 scratch probes. Initial258/243 reloads outputdata before countstore and redundantly tests firstloop count. Explicit unsigned count>0 plus cached output element pointer restores exact243 B except11 register-role operand bytes. Native outputR15/oldSizeRBP/firstloopbyteoffsetR14; source outputR14/oldSizeR15/firstloopbyteoffsetRBP. Actual320-byte source/448-byte destination recursive append and backlink publication recovered, no fake unused fields or clobbers.
