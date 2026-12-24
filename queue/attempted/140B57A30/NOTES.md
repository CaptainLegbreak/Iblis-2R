
## 2r-8hy5 (claude), 2026-12-14 12:53:10

140B57A30: appends a 0x18-byte node to the list from sub_140B578A0 (walks pNext at +0x10 from the head at +8),
allocated with two unnamed import slots (0x14154E638 then 0x14154E628, called () and (heap, 4, 0x18): likely
GetProcessHeap and HeapAlloc), then stores the id, calls a third unnamed slot 0x14154E710 with (6, &g_1416873AC,
&local) and stores the result at +8 and 0 at +0x10. Not matchable until the slots are named in build/imports.json.
Candidate in work/ is only a partial sketch.
