extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

// The object a tagged slot holds, inline or on the heap.
struct Held_140C06990
{
    virtual void Destroy(unsigned int nFlags);
};

inline Held_140C06990* GetHeld_140C06990(Tagged14005F1C0* pTagged)
{
    return pTagged->bHeap ? (Held_140C06990*)(pTagged->nValue & ~1ull) : (Held_140C06990*)pTagged;
}

inline void DestroyHeld_140C06990(Tagged14005F1C0* pTagged)
{
    Held_140C06990* pHeld = GetHeld_140C06990(pTagged);
    if (pHeld)
    {
        pHeld->Destroy(0);
        sub_000000014005F1C0(pTagged);
    }
}

class RefCount_140C06990
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct SharedPtr_140C06990
{
    void* pObject;                          // 0x00
    RefCount_140C06990* pRefCount;          // 0x08
};

inline void Release_140C06990(SharedPtr_140C06990& tShared)
{
    RefCount_140C06990* pRefCount = tShared.pRefCount;
    if (pRefCount && _InterlockedExchangeAdd(&pRefCount->nUses, -1) == 1)
    {
        pRefCount->Destroy();
        long nWeaks = _InterlockedExchangeAdd(&pRefCount->nWeaks, -1);
        if (nWeaks - 1 == 0)
            pRefCount->DeleteThis();
    }
}

struct Buffer_140C06990
{
    void* pData;                            // +0x00
    unsigned long long nLength;             // +0x08
    long long nCapacity;                    // +0x10, negative: storage not owned
};

inline void FreeBuffer_140C06990(Buffer_140C06990& tBuffer)
{
    if (tBuffer.nCapacity >= 0)
    {
        void* pMemory = tBuffer.pData;
        sub_0000000140BB4BD0()->Free(pMemory);
    }
}

struct Object_140C06990
{
    char unk0x00[0x40];
    Tagged14005F1C0 tHeld;                  // 0x40
    char unk0x48[0x70 - 0x48];
    Buffer_140C06990 tBuffer70;             // 0x70
    char unk0x88[0xA8 - 0x88];
    Buffer_140C06990 tBufferA8;             // 0xA8
    char unk0xC0[0xD8 - 0xC0];
    Buffer_140C06990 tBufferD8;             // 0xD8
    char unk0xF0[0x108 - 0xF0];
    SharedPtr_140C06990 tShared;            // 0x108
};

// Destructor: drops the shared reference, frees the three owned buffers, then destroys the held object.
// 0x0000000140C06990
void sub_0000000140C06990(Object_140C06990* pThis)
{
    Release_140C06990(pThis->tShared);
    FreeBuffer_140C06990(pThis->tBufferD8);
    FreeBuffer_140C06990(pThis->tBufferA8);
    FreeBuffer_140C06990(pThis->tBuffer70);
    DestroyHeld_140C06990(&pThis->tHeld);
}
