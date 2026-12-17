
## 2r-mkh0 (esk), 2026-12-16 19:11:06

Compatibility: documented original image through guarded runner;105 recovered pages excluded.

All155 bytes EQUAL but INCONSISTENT: registry runtime1415AAA30 is named __intrinsic_setjmpex; actualMSVC header/compiler API symbol is _setjmpex, which the tool demands a marker for. An honest _setjmpex marker yields EQUAL but canonical-name check rejects it even with iblis: differs comment. Directly calling the canonical name compiles as ordinary function and144B, lacking intrinsic frame transport, so discarded. No tool/registry change or symbol-macro trick used. Best source is correct <setjmpex.h> jmp_buf intrinsic plus ordinary SEH RaiseException and actual nonreturning longjmp wrapper14156F810 (verifiedbody tails to __longjmp_internal). Initial missingnoreturn154B had reversed cold layout; actualnoreturn fixes all bytes. IsDebuggerPresent andRaiseException import names already canonical. Thread-name info1000/name/-1/0,3 pointer-sized exception args. Appropriate owner action: runtime intrinsic spelling alias support or canonical entry-name correction; do not adopt ordinary canonical call variant.
