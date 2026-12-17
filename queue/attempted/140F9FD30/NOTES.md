
## 2r-mkh0 (esk), 2026-12-16 19:24:57

Compatibility: documented original image through guarded runner;105 recovered pages excluded.

155B but relocation offset mismatch (not a valid numeric byte distance). Registers under lock and appends callback/context/this when global owner exists; initializes final vtable/scalars afterward. Core blocker: appender7EEF60's first argument is proved unused by its verified body, and original emits no setup. Our honest nullptr call emits XOR ECX,ECX at+57 before append. Copied entire real7EEF60 source as static noinline (non-original linkage only) recursively matches all142B, but MSVC still emits unused firstarg setup, so that approach does not reproduceLTCG dropping. No false RCX argument or verifier change. Also scalar8/C combined into qword instead of original twoDWORD stores and vtable is scheduled earlier. Two compiles including canonical declaration repair; no flat experiments because unsupported dropped-arg mechanism remains. Actual criticalsection type and verified appender/owner layouts retained. Need owner-supported droppedarg treatment or genuine original registration helper before pursuing ctor scheduling.
