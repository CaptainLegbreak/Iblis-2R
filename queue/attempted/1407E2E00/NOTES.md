
## 2r-root-esk (esk), 2026-12-16 17:28:22

# Aligned realloc, 312-byte target

Reconstructed allocator metadata: two qwords before aligned memory hold old requested size and allocation base. Hook at 141996908 reallocates base for size+(uint32 alignment+15), with a failure callback and one retry. Realignment copies min(old size,new size) backward or forward by signed old-vs-new offset. Stores updated size and base.

Five scratch compiles. Best current body is 312 bytes, but not equal. The verified 1407E2F40 callback body compiles equal (33 bytes) as a labelled static noinline local definition. Original caller leaves RDX unset before callback (callee ignores parameter two); our source sets RDX, shifting call from +0x71 to +0x75. Existing dropped-argument table has no entry for this callee. Callgraph lists only 1407E2E00 and1407E2F70 as direct callers; investigate both before adding reviewed manual evidence to that table. No verifier modification made.

Other residual: register roles differ (original alignment r15d, flags ebp, total r12, extra r13; ours alignment r13d, flags r15d, total rbp, extra r12). Original new offset uses ecx; ours eax. Volatile realloc hook correctly reproduces mov-then-call instead of call-through-memory. Signed 64-bit copy difference and destination pointer declared before branch reproduce original forward/backward byte loops and loop offsets. Empty struct dummy argument did not omit argument setup; reverted. Pointer-cast total expression made no change.

Image provenance: documented original95032 dump, guarded compatibility runner excludes all later-recovered pages and residual zero runs. Setup self-test passed. Target and callee covered. No raw code committed.
