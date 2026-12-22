# Middleware shape signals (from the 19 functions backed out in b5c46f0b45)

Use the bytes, the direct neighbours and the call targets. Do not use the group name or the scan label.

1. FMOD object getter/setter stub
   - Bytes: `test rcx, rcx; lea rax, [rcx + OFF]; mov edx, CONST; cmove rax, rdx` (the null-object fallback), then a check on `[rax]` and a call to the FMOD core helper `0x140DB6C40` with `r8d = 0x4000`; returns 0.
   - Neighbours: both sides are small FMOD functions (names.csv module `FMOD`), in a dense run around `0x140D8xxxx-0x140E0xxxx`.
   - Example: `0x0000000140DB58C0` (81 bytes; prev `0x140DB5850`, next `0x140DB5920`, both FMOD).

2. FMOD field logger wrapper
   - Bytes: `test edx, edx; jne ret0`, then the same `test rcx, rcx; lea rdx, [rcx + OFF]; mov eax, CONST; cmove rdx, rax` null-object pattern, loads a float with `movss`, converts with `cvtps2pd`, loads a format string (`"%.02f"`) and calls the FMOD logger `0x1400E7D40`; returns 0.
   - Neighbours: dense FMOD run; no game data or game callers.
   - Example: `0x0000000140DCB9D0` (66 bytes; prev `0x140DCB9B0`, next `0x140DCBA20`, both FMOD).

3. FMOD/platform import wrapper
   - Bytes: tiny wrapper that calls one Windows API through an import slot (`call qword ptr [rip+SLOT]`) and returns a fixed status; here `waveOutGetNumDevs` at `0x140DDFA00`.
   - Neighbours: both sides FMOD code (`0x140DDF580`, `0x140DDFA20`); no game-data references.
   - Example: `0x0000000140DDFA00` (25 bytes).

4. UCRT/vcruntime guard-dispatch thunk
   - Bytes: `push rbx; sub rsp, 0x20` (or `mov [rsp+8], rbx; push rdi; sub rsp, 0x20`), three `lea r8/r9/rdx, [rip+...]` constant arguments, `mov ecx, small index`, `call try_get_function`, then `test rax, rax` and an indirect `jmp`/`call` through the guard slot or a `dllimport` fallback (`TlsAlloc`, `TlsFree`, `TlsGetValue`, `TlsSetValue`, `RoInitialize`, `LocaleNameToLCID`).
   - Neighbours: dense run of 64-81 byte functions with the same prologue, named `__vcrt_*` / `__acrt_*`; both neighbours are runtime code.
   - Example: `0x00000001415750AC` `__vcrt_FlsAlloc` (69 bytes; prev `try_get_function` at `0x141574F60`, next `__vcrt_FlsFree`; libvcruntime winapi_downlevel.obj). Also `0x141597D70` `__acrt_AppPolicyGetProcessTerminationMethodInternal` (78 bytes, libucrt winapi_thunks.obj).

5. Dense library run with no game data
   - Signal: the function sits in a dense run of tiny symmetric functions with the same prologue, both neighbours are library code (same module in names.csv), all direct calls go to library helpers or import slots, and the body reads no game data (no game globals, no game callers).
   - Example: `0x0000000140DCEF00` (77 bytes; both neighbours FMOD and only calls `0x140DB6C40`; same family as `0x140DB58C0`).
   - Second example: `0x0000000141598590` `__acrt_RoInitialize` (64 bytes; prev `__acrt_LocaleNameToLCID`, next `__acrt_RoUninitialize`).

6. Keep out of targets
   - A twin group whose members all carry one of these shapes is middleware.
   - A mixed group where the twins share the same prologue and call shape as a library member is middleware (e.g. `0x140A7BBF0` protobuf runtime twin; `0x1407EF9F0` PopcornFX twin).
   - A generated-message function that calls library helpers is still a target if game code verified it (e.g. `0x1413BB080` `Message_1413BB080::MergeFrom`).
