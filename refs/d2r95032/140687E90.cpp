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
};
extern Game_140683CB0* g_0000000141EF6968;   // 0x0000000141EF6968
struct Result_14008DF30;
struct TextRef_14008DF30;
Result_14008DF30* sub_000000014008DF30(Result_14008DF30* pOut, const TextRef_14008DF30* pRef);   // 0x000000014008DF30

// Queues the item on the current game under its lock (when the name is not empty), then clears the current game.
// 0x0000000140687E90
void sub_0000000140687E90(void* pUnused, const char* pszName, void* pItem)
{
    Game_140683CB0* pGame = g_0000000141EF6968;
    if (pGame && *pszName)
    {
        AcquireSRWLockExclusive(&pGame->Lock);
        sub_000000014008DF30((Result_14008DF30*)g_0000000141EF6968->pQueue, (const TextRef_14008DF30*)pItem);
        ReleaseSRWLockExclusive(&pGame->Lock);
    }
    g_0000000141EF6968 = 0;
}
