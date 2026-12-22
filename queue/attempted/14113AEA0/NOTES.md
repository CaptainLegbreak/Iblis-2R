## 2r-twin1 (claude), 2026-12-22 07:27:20

DIFF, 200 vs 192 bytes. Ctor with inline subobject copy and source teardown. Remaining difference: compiler saves an extra register/uses rdi/rsi swapped and emits a null check before the inlined constructor after placement new; original keeps source in rsi, self in rdi and has no null check. Tried direct field copies, a builder helper, and an inline Init method; best is the constructor with placement new.
