// Empties the registry and then destroys its two arrays: drops the name table, deletes every owned entry, frees
// both arrays' storage. Returns the registry.
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

static __forceinline void HookFree_000000014077E060(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

struct Entry_000000014077E060
{
    virtual void* DeletingDestructor(unsigned int nFlags);
};

template <class T>
struct Array_000000014077E060
{
    T* pData;                           // 0x00
    unsigned int nSize;                 // 0x08
    unsigned int nCapacity;             // 0x0C

    __forceinline void Release()
    {
        if (pData)
        {
            HookFree_000000014077E060(pData);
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
            HookFree_000000014077E060(pData);
            pData = nullptr;
        }
    }
};

struct Registry_000000014077E060
{
    char pad00[0x20];
    Array_000000014077E060<Entry_000000014077E060*> tEntries;  // 0x20
    Array_000000014077E060<unsigned int> tNames;               // 0x30
};

// 0x000000014077E060
Registry_000000014077E060* sub_000000014077E060(Registry_000000014077E060* pThis)
{
    pThis->tNames.Clear();
    for (unsigned int i = 0; i < pThis->tEntries.nSize; ++i)
    {
        Entry_000000014077E060* pEntry = pThis->tEntries.pData[i];
        if (pEntry)
        {
            pEntry->DeletingDestructor(0);
            HookFree_000000014077E060(pEntry);
        }
    }
    pThis->tEntries.Clear();
    pThis->tNames.Destroy();
    pThis->tEntries.Destroy();
    return pThis;
}
