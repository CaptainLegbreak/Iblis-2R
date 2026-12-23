extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
struct RTL_SRWLOCK
{
    void* Ptr;
};
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(RTL_SRWLOCK* SRWLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(RTL_SRWLOCK* SRWLock);
struct sub_0000000140BC7BB0_Object;
void* sub_0000000140BC8000(sub_0000000140BC7BB0_Object* pPool);   // 0x0000000140BC8000
extern RTL_SRWLOCK g_0000000141E154E8;   // 0x0000000141E154E8
extern char g_0000000141E15450[];   // 0x0000000141E15450

struct Entry1402D7590
{
    char _unk0x00[0x18];
    int nLimit;             // 0x18
    char _unk0x1C[0x08];
    int nFirst;             // 0x24
    char _unk0x28[0x04];
    int nSecond;            // 0x2C
    char _unk0x30[0x30];
};

struct D2Object1402D7620Strc
{
    int nType;
    int nUnused04;
    void* pUnused08;
    char* pEntry;
};

// For a type 3 object with no entry, takes a fresh entry from the shared list under its lock and resets it.
// 0x00000001402D7590
void sub_00000001402D7590(D2Object1402D7620Strc* pObject)
{
    if (!pObject)
    {
        return;
    }
    if (pObject->nType == 3 && !pObject->pEntry)
    {
        AcquireSRWLockExclusive(&g_0000000141E154E8);
        Entry1402D7590* pEntry = (Entry1402D7590*)sub_0000000140BC8000((sub_0000000140BC7BB0_Object*)g_0000000141E15450);
        ReleaseSRWLockExclusive(&g_0000000141E154E8);
        memset(pEntry, 0, sizeof(Entry1402D7590));
        pEntry->nFirst = -1;
        pEntry->nSecond = -1;
        pEntry->nLimit = 0x7FFFFFFF;
        pObject->pEntry = (char*)pEntry;
    }
}
