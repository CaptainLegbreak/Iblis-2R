# 0x1410E8050 owner destructor: deletes its implementation (358 B)

EQUAL. `if (pImpl) delete pImpl;` with the implementation's destructor inline: four channels {tag, queue (0x140900760), critical section} as four separate members (an array makes a loop), then unique pointers to the map (0x141127800, submitted) and a middleware object (0x1411310B0), then the bound function at +0x158. Frees go through D2R/Allocator.h's operator delete.
