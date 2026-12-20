// Empties the registry and then destroys its two arrays: drops the name table, deletes every owned entry, frees
// both arrays' storage. Returns the registry.
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

static __forceinline void HookFree_00000001407EF180(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

struct Entry_00000001407EF180
{
    virtual void* DeletingDestructor(unsigned int nFlags);
};

template <class T>
struct Array_00000001407EF180
{
    T* pData;                           // 0x00
    unsigned int nSize;                 // 0x08
    unsigned int nCapacity;             // 0x0C

    __forceinline void Release()
    {
        if (pData)
        {
            HookFree_00000001407EF180(pData);
            pData = nullptr;
        }
        nCapacity = 0;
    }

    __forceinline void Clear()
    {
        nSize = 0;
        Release();
    }

    __forceinline void Destroy()
    {
        if (pData)
        {
            HookFree_00000001407EF180(pData);
            pData = nullptr;
        }
    }
};

struct Registry_00000001407EF180
{
    char pad00[0x20];
    Array_00000001407EF180<Entry_00000001407EF180*> tEntries;  // 0x20
    Array_00000001407EF180<unsigned int> tNames;               // 0x30
};

// 0x00000001407EF180
Registry_00000001407EF180* sub_00000001407EF180(Registry_00000001407EF180* pThis)
{
    pThis->tNames.Clear();
    for (unsigned int i = 0; i < pThis->tEntries.nSize; ++i)
    {
        Entry_00000001407EF180* pEntry = pThis->tEntries.pData[i];
        if (pEntry)
        {
            pEntry->DeletingDestructor(0);
            HookFree_00000001407EF180(pEntry);
        }
    }
    pThis->tEntries.Clear();
    pThis->tNames.Destroy();
    pThis->tEntries.Destroy();
    return pThis;
}
