
## 2r-lqct (claude-cloud), 2026-12-20 01:24:33

# 0x140A1E950

Unpacks a 3-dword packed texture description (bit fields: w-1:16 h-1:16 | type:4 fmt:8 depth-1:11 mips-1:4 flags:3 | samples:5 three flags).
Depth is depth-1+1 for type 8, else 1; the array size is the reverse. A 9-byte member is assigned from a temporary
whose constructor sets its first two bytes (mov word [rsp],0 then a movsd+byte copy).

best.cpp gets the single dword read of width/height by returning the extent from an inline helper, but then
builds it on the stack. The original keeps w/h/d in registers, branches (no cmov) on the type twice and stores
w/h/d together. Tried locals, if/else forms, an out-parameter helper.
