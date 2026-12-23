struct RTL_SRWLOCK
{
    void* Ptr;
};
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(RTL_SRWLOCK* SRWLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(RTL_SRWLOCK* SRWLock);
void sub_0000000140BC8180(void* pList, char* pObject);   // 0x0000000140BC8180
extern RTL_SRWLOCK g_0000000141E154E8;   // 0x0000000141E154E8
struct sub_0000000140BC7BB0_Object;
extern sub_0000000140BC7BB0_Object g_0000000141E15450;   // 0x0000000141E15450

struct D2Object1402D7620Strc
{
    int nType;
    int nUnused04;
    void* pUnused08;
    char* pEntry;
};

// For a type 3 object, hands its entry back to the shared list under the list's lock and clears it.
// 0x00000001402D7620
void sub_00000001402D7620(D2Object1402D7620Strc* pObject)
{
    if (!pObject)
    {
        return;
    }
    if (pObject->nType == 3)
    {
        char* pEntry = pObject->pEntry;
        if (pEntry)
        {
            AcquireSRWLockExclusive(&g_0000000141E154E8);
            sub_0000000140BC8180(&g_0000000141E15450, pEntry);
            ReleaseSRWLockExclusive(&g_0000000141E154E8);
            pObject->pEntry = 0;
        }
    }
}
