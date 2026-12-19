# 0x1410F5940

Scalar deleting destructor of a sibling of 0x1410E90F0: own vtable 0x1417BDC10, destroys members at 0x48 (0x1410F6CA0) and 0x28 (0x1410F6FD0), then the base vtable 0x1417BFE40 and the base array at 0x10 (0x1410F41A0, 0x1410F4430). Same volatile vptr trick as 0x1410E90F0 to keep both vptr stores.
