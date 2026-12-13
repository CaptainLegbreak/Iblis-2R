struct Unit_1409C6B90
{
    char pad0[0xD8];
    void* pPath;            // 0xD8
    void* pTarget;          // 0xE0
    char padE8[0x108 - 0xE8];
    bool bMoving;           // 0x108
    bool bBlocked;          // 0x109
    char pad10A[0x11A - 0x10A];
    bool bForced;           // 0x11A
};

struct Tracker_1409C6B90
{
    char pad0[0x10];
    char tList[0x8];        // 0x10
};

extern int g_0000000141E533FC;   // 0x0000000141E533FC
void sub_00000001409C4FD0(Tracker_1409C6B90* pTracker, int nKind, void* pEvent, void* pList);   // 0x00000001409C4FD0

// 0x00000001409C6B90
bool sub_00000001409C6B90(Tracker_1409C6B90* pTracker, Unit_1409C6B90* pUnit, void* pEvent)
{
    if (pUnit->bForced || (pUnit->bMoving && pUnit->bBlocked) || (pUnit->pTarget && pUnit->pPath))
        sub_00000001409C4FD0(pTracker, g_0000000141E533FC, pEvent, pTracker->tList);
    return true;
}
