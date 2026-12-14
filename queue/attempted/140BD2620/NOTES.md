
## 2r-8hy5 (claude), 2026-12-14 12:53:10

140BD2620: appends a 0x18-byte node to the list from sub_140BD1C80 (walks pNext at +0x10 from the head at +8),
allocated with two unnamed import slots (0x1415DC640 then 0x1415DC630, called () and (heap, 4, 0x18): likely
GetProcessHeap and HeapAlloc), then stores the id, calls a third unnamed slot 0x1415DCAD8 with (6, &g_1417745C8,
&local) and stores the result at +8 and 0 at +0x10. Not matchable until the slots are named in build/imports.json.
Candidate in work/ is only a partial sketch.
