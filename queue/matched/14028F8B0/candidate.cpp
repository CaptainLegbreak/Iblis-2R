extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
struct RTL_SRWLOCK
{
    void* Ptr;
};
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(RTL_SRWLOCK* SRWLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(RTL_SRWLOCK* SRWLock);
struct sub_0000000140B4D810_Object;
void* sub_0000000140B4DC60(sub_0000000140B4D810_Object* pPool);   // 0x0000000140B4DC60
extern RTL_SRWLOCK g_0000000141D26268;   // 0x0000000141D26268
extern sub_0000000140B4D810_Object g_0000000141D261D0;   // 0x0000000141D261D0

struct Entry14028F8B0
{
    char _unk0x00[0x18];
    int nLimit;             // 0x18
    char _unk0x1C[0x08];
    int nFirst;             // 0x24
    char _unk0x28[0x04];
    int nSecond;            // 0x2C
    char _unk0x30[0x30];
};

struct D2Object14028F940Strc
{
    int nType;
    int nUnused04;
    void* pUnused08;
    char* pEntry;
};

// For a type 3 object with no entry, takes a fresh entry from the shared list under its lock and resets it.
// 0x000000014028F8B0
void sub_000000014028F8B0(D2Object14028F940Strc* pObject)
{
    if (!pObject)
    {
        return;
    }
    if (pObject->nType == 3 && !pObject->pEntry)
    {
        AcquireSRWLockExclusive(&g_0000000141D26268);
        Entry14028F8B0* pEntry = (Entry14028F8B0*)sub_0000000140B4DC60(&g_0000000141D261D0);
        ReleaseSRWLockExclusive(&g_0000000141D26268);
        memset(pEntry, 0, sizeof(Entry14028F8B0));
        pEntry->nFirst = -1;
        pEntry->nSecond = -1;
        pEntry->nLimit = 0x7FFFFFFF;
        pObject->pEntry = (char*)pEntry;
    }
}
