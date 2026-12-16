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

struct Stored_140CE2E60
{
    virtual void Destroy(int bFree);
};

// The stored object: on the heap when bit 0 is set, otherwise in place.
inline Stored_140CE2E60* GetStored_140CE2E60(Tagged14005F1C0* pTagged)
{
    return pTagged->bHeap ? (Stored_140CE2E60*)(pTagged->nValue & ~1ull) : (Stored_140CE2E60*)pTagged;
}

inline void DestroyTagged_140CE2E60(Tagged14005F1C0* pTagged)
{
    Stored_140CE2E60* pStored = GetStored_140CE2E60(pTagged);
    if (pStored)
    {
        pStored->Destroy(0);
        sub_000000014005F1C0(pTagged);
    }
}

struct Buffer
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};

inline void FreeBuffer(Buffer& buffer)
{
    if (buffer.nCapacity >= 0)
    {
        void* pMemory = buffer.pData;
        sub_0000000140BB4BD0()->Free(pMemory);
    }
}

struct Object_140CE2E60
{
    char unk0x00[0x18];
    Buffer tBuffer;                     // 0x18
    char unk0x30[0x40 - 0x30];
    Tagged14005F1C0 t40;                // 0x40
    char unk0x48[0x68 - 0x48];
    Tagged14005F1C0 t68;                // 0x68
};

// Destructor body: destroys the two tagged objects at +0x68 and +0x40, then frees the owned buffer at +0x18.
// 0x0000000140CE2E60
void sub_0000000140CE2E60(Object_140CE2E60* pThis)
{
    DestroyTagged_140CE2E60(&pThis->t68);
    DestroyTagged_140CE2E60(&pThis->t40);
    FreeBuffer(pThis->tBuffer);
}
