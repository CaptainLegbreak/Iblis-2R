// Returns an object's pooled entry to the shared pool under its lock, then clears the owner's pointer to it.
struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct sub_0000000140B4D810_Allocator
{
    virtual void Unknown00() = 0;
    virtual void Unknown08() = 0;
    virtual void Unknown10() = 0;
    virtual void Unknown18() = 0;
    virtual void Free(void* pMemory) = 0;
};

struct sub_0000000140B4D810_Object
{
    sub_0000000140B4D810_Allocator* pAllocator;
    unsigned char aUnknown08[0x70];
    void* pMemory;
    unsigned char aUnknown80[4];
    int nCount;
    unsigned char aUnknown88[0xC];
    int nState;
};

struct Data_1400B26A0
{
    char unk0x000[0x448];
    char* pEntry;                        // 0x448
};

struct Owner_1400B26A0
{
    char unk0x00[0x78];
    Data_1400B26A0* pData;               // 0x78
};

void sub_0000000140B4DDE0(void* pList, char* pObject);   // 0x0000000140B4DDE0
extern sub_0000000140B4D810_Object g_0000000141D22B30;   // 0x0000000141D22B30
extern _RTL_SRWLOCK g_0000000141D22BC8;   // 0x0000000141D22BC8

// 0x00000001400B26A0
void sub_00000001400B26A0(Owner_1400B26A0* pOwner)
{
    if (!pOwner || !pOwner->pData)
        return;
    char* pEntry = pOwner->pData->pEntry;
    if (!pEntry)
        return;
    AcquireSRWLockExclusive(&g_0000000141D22BC8);
    sub_0000000140B4DDE0(&g_0000000141D22B30, pEntry);
    ReleaseSRWLockExclusive(&g_0000000141D22BC8);
    if (pOwner->pData)
        pOwner->pData->pEntry = nullptr;
}
