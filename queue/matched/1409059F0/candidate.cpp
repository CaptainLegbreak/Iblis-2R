struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct sub_0000000140BC7BB0_Allocator
{
    virtual void Unknown00() = 0;
    virtual void Unknown08() = 0;
    virtual void Unknown10() = 0;
    virtual void Unknown18() = 0;
    virtual void Free(void* pMemory) = 0;
};

struct sub_0000000140BC7BB0_Object
{
    sub_0000000140BC7BB0_Allocator* pAllocator;
    unsigned char aUnknown08[0x70];
    void* pMemory;
    unsigned char aUnknown80[4];
    int nCount;
    unsigned char aUnknown88[0xC];
    int nState;
};

void sub_0000000140BC8180(void* pList, char* pObject);   // 0x0000000140BC8180
extern sub_0000000140BC7BB0_Object g_0000000141E4EAA0;   // 0x0000000141E4EAA0
extern _RTL_SRWLOCK g_0000000141E4EB38;                  // 0x0000000141E4EB38

struct Entry_1409059F0
{
    unsigned char pad000[0x118];
    bool bActive;                                       // 0x118
};

struct Pool_1405A5490
{
    void* p00;                                          // 0x00
    unsigned int** ppPages;                             // 0x08
    unsigned char pad10[0x38 - 0x10];
    Entry_1409059F0** ppEntries;                        // 0x38
};

struct Registry_1405A5490
{
    Pool_1405A5490& Assure();   // 0x00000001405A5490
};

// Looks the handle up in the owner's table (page = bits 8..19, slot = low byte),
// deactivates the entry it names, returns it to the pool under its lock and clears the slot.
// 0x00000001409059F0
void sub_00000001409059F0(void* pOwner, unsigned int nHandle)
{
    Pool_1405A5490* pTable = (&((Registry_1405A5490*)pOwner)->Assure());
    unsigned int nIndex = pTable->ppPages[(nHandle >> 8) & 0xFFF][nHandle & 0xFF];
    Entry_1409059F0** ppEntry = &pTable->ppEntries[nIndex];
    Entry_1409059F0* pEntry = *ppEntry;
    if (pEntry)
    {
        pEntry->bActive = false;
        AcquireSRWLockExclusive(&g_0000000141E4EB38);
        sub_0000000140BC8180(&g_0000000141E4EAA0, reinterpret_cast<char*>(pEntry));
        ReleaseSRWLockExclusive(&g_0000000141E4EB38);
    }
    *ppEntry = 0;
}
