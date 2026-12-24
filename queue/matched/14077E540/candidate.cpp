extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

inline void Free_14077E540(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

struct RefCounted_14077E540
{
    virtual void Destroy(int nFlags);       // 0x00
    volatile long nRefCount;                // 0x08
};

inline void Release_14077E540(RefCounted_14077E540* pObject)
{
    if (pObject && _InterlockedExchangeAdd(&pObject->nRefCount, -1) == 1)
    {
        pObject->Destroy(0);
        Free_14077E540(pObject);
    }
}

struct Buffer_14077E540
{
    void* pMemory;

    ~Buffer_14077E540()
    {
        if (pMemory)
        {
            Free_14077E540(pMemory);
            pMemory = nullptr;
        }
    }
};

struct RefPtr_14077E540
{
    RefCounted_14077E540* pObject;

    ~RefPtr_14077E540()
    {
        Release_14077E540(pObject);
    }
};

struct Owner_14077E540
{
    void* pad00[2];                         // 0x00
    Buffer_14077E540 tBufferA;              // 0x10
    void* pad18;                            // 0x18
    Buffer_14077E540 tBufferB;              // 0x20
    void* pad28;                            // 0x28
    RefPtr_14077E540 tObject;               // 0x30

};

// Destroys the owner's members: drops the held reference, then frees both buffers and clears them.
// 0x000000014077E540
void sub_000000014077E540(Owner_14077E540* pThis)
{
    pThis->~Owner_14077E540();
}
