struct _RTL_SRWLOCK
{
    void* Ptr;
};
extern "C" __declspec(dllimport) void AcquireSRWLockShared(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockShared(_RTL_SRWLOCK* pLock);

struct FlagTable_0000000140F04EE0
{
    char _pad00[0x10];
    unsigned int nThreads;          // 0x10, locking only when more than one
    char _pad14[0x0C];
    _RTL_SRWLOCK lock;              // 0x20
    char _pad28[0x18];
    unsigned char* pFlags;          // 0x40
};

struct Owner_0000000140F04EE0
{
    char _pad000[0x290];
    FlagTable_0000000140F04EE0* pFlagTable;   // 0x290
};

struct Object_0000000140F04EE0
{
    char _pad00[0x38];
    int nIndex;                     // 0x38
    char _pad3C[0x54];
    Owner_0000000140F04EE0* pOwner; // 0x90
};

struct FlagTableLock_0000000140F04EE0
{
    FlagTable_0000000140F04EE0** ppTable;
    explicit FlagTableLock_0000000140F04EE0(FlagTable_0000000140F04EE0** pp) : ppTable(pp)
    {
        if ((*ppTable)->nThreads > 1)
            AcquireSRWLockShared(&(*ppTable)->lock);
    }
    ~FlagTableLock_0000000140F04EE0()
    {
        if ((*ppTable)->nThreads > 1)
            ReleaseSRWLockShared(&(*ppTable)->lock);
    }
    long long aRest[1];                    // the size is inferred from the frame
};

// 0x0000000140F04EE0
void sub_0000000140F04EE0(Object_0000000140F04EE0* pThis, unsigned int nFlags)
{
    unsigned int bits = nFlags & 0xE;
    if (pThis->nIndex < 0)
        return;
    FlagTableLock_0000000140F04EE0 guard(&pThis->pOwner->pFlagTable);
    unsigned char* pFlags = pThis->pOwner->pFlagTable->pFlags;
    unsigned int i = (unsigned int)pThis->nIndex;
    pFlags[i] &= 0xF1;
    pFlags[i] |= bits;
}
