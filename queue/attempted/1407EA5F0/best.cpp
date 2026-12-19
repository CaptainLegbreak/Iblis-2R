extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_1407EA5F0
{
    virtual void Slot0();
    virtual void Release();
    long volatile nRefs;                    // 0x08
};

struct Entry_1407EA5F0
{
    void* pKey;                             // 0x00
    Shared_1407EA5F0* pShared;              // 0x08

    ~Entry_1407EA5F0()
    {
        Shared_1407EA5F0* p = pShared;
        if (p && _InterlockedExchangeAdd(&p->nRefs, -1) == 1)
            p->Release();
    }
};

struct Entries_1407EA5F0
{
    Entry_1407EA5F0* pData;                 // 0x00
    int nCount;                             // 0x08
};

inline void FreeMemory(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

// Destroys every entry (dropping each shared reference), then frees the storage and clears the pointer.
// 0x00000001407EA5F0
void sub_00000001407EA5F0(Entries_1407EA5F0* pThis)
{
    if (!pThis->pData)
        return;
    unsigned int nCount = pThis->nCount;
    Entry_1407EA5F0* pEnd = pThis->pData + nCount;
    for (int i = -(int)nCount; i < 0; ++i)
        pEnd[i].~Entry_1407EA5F0();
    if (pThis->pData)
    {
        FreeMemory(pThis->pData);
        pThis->pData = nullptr;
    }
}
