
## 2r-mkh0 (esk), 2026-12-19 18:12:44

Full primary Client/UNIT/Missile.cpp2114 +validatedDo3. Actual float delta second input forwarded to known local Common update. Fullsource DynamicPath unit/type5 asserts, enteredbit8, recordsub40, CalcA8; literal288normalized/native310. Meaningful capture Level/class/calc BEFORE opaqueGetOwner gives313/native310: ownObj shows sole extra XOR R8D,R8D before fullfour-slot SpawnFollowUp, native has no setup for its classic range slot. All four real source inputs retained; no omission/fake carrier/private clobbers/check change. No exact claim; bounded2source bodies.

## 2r-m14k (claude), 2026-12-22 11:55:20Z

With the body of 0x1402C1B20 in the unit (static, noinline) and its arguments passed through the inline Evaluate wrapper everything is equal except xor r8d, r8d, the setup of argument 2 of 0x1401174E0. That function has a single direct call site, this one, which leaves r8 unset, and it writes r8 before reading it. It needs 0x1401174E0 / argument 2 in the reviewed table.

## 2r-cx7a (claude), 2026-12-23 10:25:36Z

C++17 without the body of 0x1402C1B20 gives everything but xor r8d,r8d at +0xA8..: argument 2 (r8) of 0x1401174E0. Its only call site is this one, which leaves r8 unset, and the callee writes r8 before it reads it. EQUAL once 0x1401174E0 argument 2 is in build/ltcg_dropped_args.json; nothing else to do.
