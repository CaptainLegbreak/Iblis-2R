
## 2r-c104 (claude), 2026-12-22 03:47:41Z

trade.cpp: walks the local player's inventory (signature 0x1020304, first item +0x10, next through item data +0xA0/+0x10)
and appends {unit id, item flags (+0x18), class id, u16 x, u16 y} (16 bytes) to a vector for each item with mode 0, type 4
and inventory page (+0x55) == 2. The vector's Reserve is the usual one (max(cap*3/2, cap+1), copy loop `++pOut, ++p`),
C++17 for the order of the Allocate call.

Settled: EmplaceBack with by-value arguments gives the original's early loads of every field; x comes straight from the
static path (+0x10).

Left: (1) for y the original keeps UNITS_GetYPosition's whole switch (`sub ecx,2; je; sub ecx,2; je; cmp ecx,1`, dynamic
path +6, null path 0) although the type was just compared with 4; in every form tried here the compiler folds it to the
static path. (2) the original holds a second copy of the fields (r14d->r13d, r15w->r12w, bp->cx). Tried: the page test as
an inline getter returning 0xFF / 0 / bool, in a lambda, the switch on unsigned/long/pointer casts, type through a null-
checked getter, a non-forced inline, locals and a by-value struct before the append, PushBack with a local copy.
