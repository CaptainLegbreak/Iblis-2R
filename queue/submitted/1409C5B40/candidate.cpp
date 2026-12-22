struct Unit_1409C6B90
{
    char pad0[0xD8];
    void* pPath;            // 0xD8
    void* pTarget;          // 0xE0
    char padE8[0x108 - 0xE8];
    bool bMoving;           // 0x108
    bool bBlocked;          // 0x109
    char pad10A[0x118 - 0x10A];
    unsigned char bSend : 1;    // 0x118
    unsigned char bitsPad : 7;
    unsigned char nMode;    // 0x119
};

struct Tracker_1409C6B90
{
    char pad0[0x10];
    char tList[0x8];        // 0x10
    char pad18[0x168 - 0x18];
    char tBuffer[0x20];     // 0x168
    int nBufferCap;         // 0x188
    int nBufferAlign;       // 0x18C
    char pad190[0x19C - 0x190];
    int nBufferKind;        // 0x19C
    void* pBuffer;          // 0x1A0
};

extern int g_0000000141E533FC;   // 0x0000000141E533FC
extern int g_0000000141E534D0;   // 0x0000000141E534D0
extern int g_0000000141E53454;   // 0x0000000141E53454
void sub_00000001409C4FD0(Tracker_1409C6B90* pTracker, int nKind, void* pEvent, void* pList);   // 0x00000001409C4FD0
void sub_00000001409C1430(Tracker_1409C6B90* pTracker, int nUnused /* LTCG proved unused; the value passed here is not in the image */, void* pBuffer, int nKind, int nSize, int nId); // 0x00000001409C1430

// 0x00000001409C5B40
bool sub_00000001409C5B40(Tracker_1409C6B90* pTracker, Unit_1409C6B90* pUnit, void* pEvent)
{
    bool bSend = pUnit->bSend;
    if (pUnit->nMode == 1) {
        if (pUnit->bBlocked || (pUnit->pTarget && pUnit->pPath))
            sub_00000001409C4FD0(pTracker, g_0000000141E533FC, pEvent, pTracker->tList);
        pTracker->nBufferCap = 0x40;
        pTracker->pBuffer = pTracker->tBuffer;
        pTracker->nBufferAlign = 0x10;
        pTracker->nBufferKind = 0x118;
    }
    if (bSend) {
        sub_00000001409C1430(pTracker, 0, pTracker->tBuffer, g_0000000141E534D0, 0x22, 0xF4);
        sub_00000001409C1430(pTracker, pTracker->nBufferCap, pTracker->tBuffer, g_0000000141E53454, 0x20, 0xF8);
    }
    return true;
}
