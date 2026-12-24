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

void sub_0000000140B4DDE0(void* pList, char* pObject);   // 0x0000000140B4DDE0
extern sub_0000000140B4D810_Object g_0000000141D5F7F0;   // 0x0000000141D5F7F0
extern _RTL_SRWLOCK g_0000000141D5F888;                  // 0x0000000141D5F888

struct Entry_1408943E0
{
    unsigned char pad000[0x118];
    bool bActive;                                       // 0x118
};

struct Pool_140536B60
{
    void* p00;                                          // 0x00
    unsigned int** ppPages;                             // 0x08
    unsigned char pad10[0x38 - 0x10];
    Entry_1408943E0** ppEntries;                        // 0x38
};

struct Registry_140536B60
{
    Pool_140536B60& Assure();   // 0x0000000140536B60
};

// Looks the handle up in the owner's table (page = bits 8..19, slot = low byte),
// deactivates the entry it names, returns it to the pool under its lock and clears the slot.
// 0x00000001408943E0
void sub_00000001408943E0(void* pOwner, unsigned int nHandle)
{
    Pool_140536B60* pTable = (&((Registry_140536B60*)pOwner)->Assure());
    unsigned int nIndex = pTable->ppPages[(nHandle >> 8) & 0xFFF][nHandle & 0xFF];
    Entry_1408943E0** ppEntry = &pTable->ppEntries[nIndex];
    Entry_1408943E0* pEntry = *ppEntry;
    if (pEntry)
    {
        pEntry->bActive = false;
        AcquireSRWLockExclusive(&g_0000000141D5F888);
        sub_0000000140B4DDE0(&g_0000000141D5F7F0, reinterpret_cast<char*>(pEntry));
        ReleaseSRWLockExclusive(&g_0000000141D5F888);
    }
    *ppEntry = 0;
}
