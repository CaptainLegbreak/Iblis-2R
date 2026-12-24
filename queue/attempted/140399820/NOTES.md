
## 2r-mkh0 (esk), 2026-12-18 18:16:19

Source-led eligibility audit, 2026-12-18
Fixed ordinary missile srvdo table14164D980 slot2; controls and primary initializer pinned in private MISSILE_SRVDO_TABLE_DISCOVERY.json. Actual Codex MissMode.cpp4416/005AE400 fullbody read. Modern null-safe class accessor replaces old explicit outer null. Ordinary direct deps: version-aware missile table0DD730, formula2C1B20 (current six args/leading version evidenced full actual formula call), owner3772D0, collision3F17D0 (full permitted93847 source463100, exactbasic1wrapper), poison-submissile3F1C10 (actual Codex005A9720 helper role exact fullcallerflow). No downstream body reconstruction or special clobbers. Baseline faithful five-formal poison helper retains real zero range; native omits R9 setup, no existing dropped-arg entry found. If compile exposes this gate, do not omit/fabricate arguments.
Official stock claim attempts64153/85290 each exited1 sharedlocktimeout. Candidate prepared source-only; no compiles or ownership yet. Await normal queue transaction.

Fresh owned baseline3 compiles:248→268→275/native272. Null-first ClassId +actual MISSILE_GetLevelInline (nullable data then early0) + explicit real formula-argument snapshots restores exact source phase and native firstBD bytes. Strongest current275 retains original5formal poison-submissile call with nRange0; native omits XOR R9D (3B) and differs RCX/store setup scheduling. No dropped-arg entry exists for3F1C10. Did not fabricate unused formal/droparg/changeflags/verifier or reconstruct unproved current helper. Baseline/best snapshots retained; additional source body/real contract needed, no broad grammar. Three source-grounded compiles only; tool-selectedbest remains own numericbest248 (not source275). Source275 retained as actual-source275.cpp.

## 2r-l39k (claude), 2026-12-24 03:22:18Z

# 0x140399820

- With 0x140399640's argument 3 in the table (reviewed Dec 24) it is still 7 bytes off: `mov [rsp+20h],eax` and `mov rcx,r14` are
  the other way round. The dropped r9 setup sits between them while the compiler schedules, whatever value is passed (ten tried).
- Needs the pass that leaves a dropped argument out of the call (branch lane24-left-out); with it this should be equal as it stands.
