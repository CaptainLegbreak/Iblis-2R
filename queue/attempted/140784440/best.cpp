struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

typedef void (*FreeHook_140784440)(void* pMemory);
extern FreeHook_140784440 g_0000000141EF86A0;   // 0x0000000141EF86A0
typedef void* (*AllocHook_140784440)(int nSize, int nAlign, const char* pName, int nLine, const char* pFile);
extern AllocHook_140784440 g_0000000141EF8698;   // 0x0000000141EF8698
// iblis: differs the hook takes the size as an int here (retail passes it in ecx, not a sign-extended rcx)
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

static inline void FreeMemory_140784440(void* pMemory)
{
    if (g_0000000141EF86A0)
        g_0000000141EF86A0(pMemory);
    else
        sub_0000000140BB4BD0()->Free(pMemory);
}

static inline void* AllocMemory_140784440(int nSize)
{
    if (g_0000000141EF8698)
        return g_0000000141EF8698(nSize, 16, g_00000001415F6C40, 0, g_00000001415F6C40);
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*(void* (***)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator)[1];
    return pfnAlloc(pAllocator, (long long)nSize, 16);
}

extern "C" void* __cdecl memset(void* pDst, int nValue, unsigned long long nSize);
extern "C" void* __cdecl memcpy(void* pDst, const void* pSrc, unsigned long long nSize);

struct Entry_140784440
{
    int nNextFree;                          // 0x00, the next free entry; its own index while in use
    char pad04[0x1FC];
};

// A pool of entries handed out by index: free entries are chained through their link, and the pool grows by half
// (to at least two) when the chain is empty.
template <class T>
struct Pool_140784440
{
    T* pData;                               // 0x00
    int nUsed;                              // 0x08
    int nCapacity;                          // 0x0C
    int nHighWater;                         // 0x10
    int nFirstFree;                         // 0x14

    __forceinline int Alloc()
    {
        if (nFirstFree == -1)
        {
            int nNew = nCapacity / 2 + nCapacity;
            if (nNew < 2)
                nNew = 2;
            T* pNew = (T*)AllocMemory_140784440(nNew * (int)sizeof(T));
            memset(pNew, 0, (long long)nNew * (long long)sizeof(T));
            memcpy(pNew, pData, (long long)nCapacity * (long long)sizeof(T));
            nFirstFree = nCapacity;
            for (long long i = nCapacity; i < (long long)nNew - 1; ++i)
                pNew[i].nNextFree = (int)i + 1;
            pNew[(long long)nNew - 1].nNextFree = -1;
            FreeMemory_140784440(pData);
            nCapacity = nNew;
            pData = pNew;
        }
        int nIndex = nFirstFree;
        nFirstFree = pData[nIndex].nNextFree;
        pData[nIndex].nNextFree = nIndex;
        ++nUsed;
        nHighWater = nHighWater > nIndex + 1 ? nHighWater : nIndex + 1;
        return nIndex;
    }
};

// Takes an entry from the pool and returns its index.
// 0x0000000140784440
int sub_0000000140784440(Pool_140784440<Entry_140784440>* pPool)
{
    return pPool->Alloc();
}
