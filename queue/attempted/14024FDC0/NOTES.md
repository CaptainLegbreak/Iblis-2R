
## 2r-lanes0709-esk (esk), 2026-12-17 03:36:15

221B two-byte Resize wrapper, exactErase helper reused from submitted24BE10. Plain ushortzero loop emits REPSTOSW201B and wrongsavedregister layout. Labelled2B Value constructor placement boundary produces scalar219B. Actual inlineResize boundary called fromcontext wrapper recovers all221bytes except one JNEbackedge displacement at+AE: oursF4 jumps store, nativeF2 jumps precedingXORECX,ECX. Init-list ctor, bodyctor and while/for same onebyte residue. Two bytezero writes union yields immediateWORDstore5diff, discarded. Restoredminimalwordctor with explicit non-original boundary label. Six compiles, no flags/asm; nextagent should minimize wrapper if solved. No compilerbarrier tried.
