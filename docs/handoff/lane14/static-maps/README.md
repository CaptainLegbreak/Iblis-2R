# Lookup tables built on first use (lane 14, 05:15 UTC Dec 23)

39 open functions, 37,127 bytes, none solved before: `static Map s = { { "name", value }, ... }; return &s;`. 38 sources here (VA.cpp) come out equal, names and types consistent, when match.py runs its two reviewed passes one after the other. The 39th, 0x140065C80, looks a name up as well and is next.

What they need:
1. match.py: the dropped-argument pass and the static-guard (PGO) pass are only tried separately. match-combined.patch (10 lines, before "the PGO/LTCG build folded the TLS index") strips the reviewed dropped arguments first when the function has a guard, then the guard layouts run on that object. The two lists of changes should both land in the result (`ltcg` and `pgo`); the patch is only a prototype and does not record the first list.
2. Unused arguments: argument 0 of the 38 rehash helpers in unused-arguments.txt (each `sub rsp`/`push rbx`, then `mov rcx, [the map's count]`: rcx is overwritten before it is read; all are recorded functions with that parameter named pUnused). Their only callers are these functions.
3. A ruling on three things in the source, all labelled non-original:
   - the guard is spelled out (`if (guard > _Init_thread_epoch) { _Init_thread_header(&guard); if (guard == -1) {...} }`) instead of `static`. With a real static, or with the helper under its plain global name, the compiler treats the block as one that hardly runs, puts it at the end and cuts loops and branches in it into pieces. Declared in a namespace (`crt::_Init_thread_header`) it lays the block out in place, as the retail build's profile did.
   - the map's bucket pointer is tested through a second marked name of the same address (the original compares memory with zero and loads the pointer again after the test; ours merges the two reads otherwise). No volatile, no barrier.
   - constant references in the text compare, for the order of registers.

Remake them: `FT=1A python3 famsrc.py VA...` (forms per function in forms.txt), famlast.py for 0x140695B70.
The spelled-out guard should help any near miss whose static initialiser has a loop or a branch; I'll search for those next.

05:35 UTC: labels as ruled are in all 38 (the two read addresses per function, the plain static tried). The plain static on each of the 38 (plain-static/): 0 of 38 equal, all laid out in pieces.
