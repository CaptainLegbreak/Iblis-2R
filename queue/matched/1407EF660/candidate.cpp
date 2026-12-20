extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

inline void Free_1407EF660(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

struct RefCounted_1407EF660
{
    virtual void Destroy(int nFlags);       // 0x00
    volatile long nRefCount;                // 0x08
};

inline void Release_1407EF660(RefCounted_1407EF660* pObject)
{
    if (pObject && _InterlockedExchangeAdd(&pObject->nRefCount, -1) == 1)
    {
        pObject->Destroy(0);
        Free_1407EF660(pObject);
    }
}

struct Buffer_1407EF660
{
    void* pMemory;

    ~Buffer_1407EF660()
    {
        if (pMemory)
        {
            Free_1407EF660(pMemory);
            pMemory = nullptr;
        }
    }
};

struct RefPtr_1407EF660
{
    RefCounted_1407EF660* pObject;

    ~RefPtr_1407EF660()
    {
        Release_1407EF660(pObject);
    }
};

struct Owner_1407EF660
{
    void* pad00[2];                         // 0x00
    Buffer_1407EF660 tBufferA;              // 0x10
    void* pad18;                            // 0x18
    Buffer_1407EF660 tBufferB;              // 0x20
    void* pad28;                            // 0x28
    RefPtr_1407EF660 tObject;               // 0x30

};

// Destroys the owner's members: drops the held reference, then frees both buffers and clears them.
// 0x00000001407EF660
void sub_00000001407EF660(Owner_1407EF660* pThis)
{
    pThis->~Owner_1407EF660();
}
