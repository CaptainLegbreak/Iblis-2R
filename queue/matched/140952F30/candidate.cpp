struct Unit_140953F80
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

struct Tracker_140953F80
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

extern int g_0000000141D6414C;   // 0x0000000141D6414C
extern int g_0000000141D64220;   // 0x0000000141D64220
extern int g_0000000141D641A4;   // 0x0000000141D641A4
void sub_0000000140952380(Tracker_140953F80* pTracker, int nKind, void* pEvent, void* pList);   // 0x0000000140952380
void sub_000000014094E7E0(Tracker_140953F80* pTracker, int nUnused /* LTCG proved unused; the value passed here is not in the image */, void* pBuffer, int nKind, int nSize, int nId); // 0x000000014094E7E0

// 0x0000000140952F30
bool sub_0000000140952F30(Tracker_140953F80* pTracker, Unit_140953F80* pUnit, void* pEvent)
{
    bool bSend = pUnit->bSend;
    if (pUnit->nMode == 1) {
        if (pUnit->bBlocked || (pUnit->pTarget && pUnit->pPath))
            sub_0000000140952380(pTracker, g_0000000141D6414C, pEvent, pTracker->tList);
        pTracker->nBufferCap = 0x40;
        pTracker->pBuffer = pTracker->tBuffer;
        pTracker->nBufferAlign = 0x10;
        pTracker->nBufferKind = 0x118;
    }
    if (bSend) {
        sub_000000014094E7E0(pTracker, 0, pTracker->tBuffer, g_0000000141D64220, 0x22, 0xF4);
        sub_000000014094E7E0(pTracker, pTracker->nBufferCap, pTracker->tBuffer, g_0000000141D641A4, 0x20, 0xF8);
    }
    return true;
}
