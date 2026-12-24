struct Unit_140953F80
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

struct Tracker_140953F80
{
    char pad0[0x10];
    char tList[0x8];        // 0x10
};

extern int g_0000000141D6414C;   // 0x0000000141D6414C
void sub_0000000140952380(Tracker_140953F80* pTracker, int nKind, void* pEvent, void* pList);   // 0x0000000140952380

// 0x0000000140953F80
bool sub_0000000140953F80(Tracker_140953F80* pTracker, Unit_140953F80* pUnit, void* pEvent)
{
    if (pUnit->bForced || (pUnit->bMoving && pUnit->bBlocked) || (pUnit->pTarget && pUnit->pPath))
        sub_0000000140952380(pTracker, g_0000000141D6414C, pEvent, pTracker->tList);
    return true;
}
