struct RTL_SRWLOCK
{
    void* Ptr;
};
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(RTL_SRWLOCK* SRWLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(RTL_SRWLOCK* SRWLock);
void sub_0000000140B4DDE0(void* pList, char* pObject);   // 0x0000000140B4DDE0
extern RTL_SRWLOCK g_0000000141D26268;   // 0x0000000141D26268
struct sub_0000000140B4D810_Object;
extern sub_0000000140B4D810_Object g_0000000141D261D0;   // 0x0000000141D261D0

struct D2Object14028F940Strc
{
    int nType;
    int nUnused04;
    void* pUnused08;
    char* pEntry;
};

// For a type 3 object, hands its entry back to the shared list under the list's lock and clears it.
// 0x000000014028F940
void sub_000000014028F940(D2Object14028F940Strc* pObject)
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
            AcquireSRWLockExclusive(&g_0000000141D26268);
            sub_0000000140B4DDE0(&g_0000000141D261D0, pEntry);
            ReleaseSRWLockExclusive(&g_0000000141D26268);
            pObject->pEntry = 0;
        }
    }
}
