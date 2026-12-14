struct RTL_SRWLOCK
{
    void* Ptr;
};
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(RTL_SRWLOCK* SRWLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(RTL_SRWLOCK* SRWLock);
struct Range_140682C20
{
    char data[0x10];
};
struct Game_140683CB0
{
    char _unk0x00[0x558];
    Range_140682C20 tRange;
    char _unk0x568[0x18];
    void* pResult;
    char _unk0x588[0xD00];
    RTL_SRWLOCK Lock;
    char pQueue[0x8];
    char _unk0x1298[0x28];
    int nPending;                           // 0x12C0
    bool bPending;                          // 0x12C4
};
extern Game_140683CB0* g_0000000141EF6968;   // 0x0000000141EF6968
void sub_000000014008DF30(char* pQueue, void* pItem);   // 0x000000014008DF30

// Under the current game's lock, queues the item, records the value and marks work pending.
// 0x0000000140687E00
void sub_0000000140687E00(void* pUnused, void* pItem, const int* pValue)
{
    Game_140683CB0* pGame = g_0000000141EF6968;
    int nValue = *pValue;
    if (!pGame)
        return;
    AcquireSRWLockExclusive(&pGame->Lock);
    sub_000000014008DF30(g_0000000141EF6968->pQueue, pItem);
    Game_140683CB0* pCurrent = g_0000000141EF6968;
    pCurrent->nPending = nValue;
    if (!pCurrent->bPending)
        pCurrent->bPending = true;
    ReleaseSRWLockExclusive(&pGame->Lock);
}
