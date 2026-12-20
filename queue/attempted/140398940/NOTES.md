
## 2r-mkh0 (esk), 2026-12-19 20:48:28

Positive whole-source identity: full primary SUnitDmg.cpp1683 ExecuteEvents plus many independently exact SkillItem callers (3C7AC0 etc), five actual inputs. All current direct callees are ordinary named combat/status/stat/event roles; no protected/unknown/network implementation inspected or reconstructed. Modern local changes preserve observed behavior: classic room/town filter absent, PoisonRecord2 +byte3C dispatch, current poison expanded ownerID/type nine-slot call, conditional result400 death path. All APIs opaque.

Two faithful full sources both1289/native1278. Actual int IsDead/raw flag return and separate MonFlag accessor inert size; broad GPR roles/frame-phase (source gameRBP nativeR14) and tail flags write phase. Not an11-byte near. Complete actual four-slot3367C0 EventSet helper requires third event3 per source; native does not set R8 here, so its unused-third ABI phase remains honestly retained (no omitted formal/arbitrary carrier). No source assumption/padding/barrier/qualifier changes. Full source and first body preserved.

NEW source-positive leaf roles from complete parent:392FF0 AddLeechedLife(Unit*,int)->int, complete primary483;393180 ApplyStun(attacker,defender,length), completeprimary579;394230 Cold and3949C0 Freeze modern ordering att/def/length (primary753/882);398050 ApplyLeech(game,att,def,damage), fullprimary~1500;3972F0 CalculateTotalDamage, fullprimary corresponding named function. Callee deps/scope/history need individual audits beforeclaim.
