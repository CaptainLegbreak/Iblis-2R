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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

// The object a tagged slot holds, inline or on the heap.
struct Held_140B8BE70
{
    virtual void Destroy(unsigned int nFlags);
};

inline Held_140B8BE70* GetHeld_140B8BE70(Tagged14005F1C0* pTagged)
{
    return pTagged->bHeap ? (Held_140B8BE70*)(pTagged->nValue & ~1ull) : (Held_140B8BE70*)pTagged;
}

inline void DestroyHeld_140B8BE70(Tagged14005F1C0* pTagged)
{
    Held_140B8BE70* pHeld = GetHeld_140B8BE70(pTagged);
    if (pHeld)
    {
        pHeld->Destroy(0);
        sub_000000014005EF70(pTagged);
    }
}

class RefCount_140B8BE70
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct SharedPtr_140B8BE70
{
    void* pObject;                          // 0x00
    RefCount_140B8BE70* pRefCount;          // 0x08
};

inline void Release_140B8BE70(SharedPtr_140B8BE70& tShared)
{
    RefCount_140B8BE70* pRefCount = tShared.pRefCount;
    if (pRefCount && _InterlockedExchangeAdd(&pRefCount->nUses, -1) == 1)
    {
        pRefCount->Destroy();
        long nWeaks = _InterlockedExchangeAdd(&pRefCount->nWeaks, -1);
        if (nWeaks - 1 == 0)
            pRefCount->DeleteThis();
    }
}

struct Buffer_140B8BE70
{
    void* pData;                            // +0x00
    unsigned long long nLength;             // +0x08
    long long nCapacity;                    // +0x10, negative: storage not owned
};

inline void FreeBuffer_140B8BE70(Buffer_140B8BE70& tBuffer)
{
    if (tBuffer.nCapacity >= 0)
    {
        void* pMemory = tBuffer.pData;
        sub_0000000140B3AC60()->Free(pMemory);
    }
}

struct Object_140B8BE70
{
    char unk0x00[0x40];
    Tagged14005F1C0 tHeld;                  // 0x40
    char unk0x48[0x70 - 0x48];
    Buffer_140B8BE70 tBuffer70;             // 0x70
    char unk0x88[0xA8 - 0x88];
    Buffer_140B8BE70 tBufferA8;             // 0xA8
    char unk0xC0[0xD8 - 0xC0];
    Buffer_140B8BE70 tBufferD8;             // 0xD8
    char unk0xF0[0x108 - 0xF0];
    SharedPtr_140B8BE70 tShared;            // 0x108
};

// Destructor: drops the shared reference, frees the three owned buffers, then destroys the held object.
// 0x0000000140B8BE70
void sub_0000000140B8BE70(Object_140B8BE70* pThis)
{
    Release_140B8BE70(pThis->tShared);
    FreeBuffer_140B8BE70(pThis->tBufferD8);
    FreeBuffer_140B8BE70(pThis->tBufferA8);
    FreeBuffer_140B8BE70(pThis->tBuffer70);
    DestroyHeld_140B8BE70(&pThis->tHeld);
}
