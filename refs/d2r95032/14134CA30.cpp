struct Object_14134CA30
{
    virtual void Destroy(int nFlags);
};

struct sub_0000000140069E80_Slot
{
    unsigned long long nTagged;             // 0x00
};

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Owner_14134CA30
{
    char pad00[0x10];
    void* pData;                            // 0x10
    char pad18[0x8];
    long long nCapacity;                    // 0x20
    char pad28[0x38 - 0x28];
    sub_0000000140069E80_Slot tSlot;                   // 0x38
    char pad40[0x60 - 0x40];
    sub_0000000140069E80_Slot tSlot60;                 // 0x60
};


IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
union Tagged14005F1C0 { unsigned char bHeap : 1; unsigned long long nValue; };
void sub_000000014005F1C0(Tagged14005F1C0* pSlot);   // 0x000000014005F1C0

inline void DestroySlot_14134CA30(sub_0000000140069E80_Slot* pSlot)
{
    Object_14134CA30* pObject;
    if (*(unsigned char*)pSlot & 1)
        pObject = (Object_14134CA30*)(pSlot->nTagged & ~1ull);
    else
        pObject = (Object_14134CA30*)pSlot;
    if (pObject)
    {
        pObject->Destroy(0);
        sub_000000014005F1C0(reinterpret_cast<Tagged14005F1C0*>(pSlot));
    }

}

// 0x000000014134CA30
void sub_000000014134CA30(Owner_14134CA30* pThis)
{
    DestroySlot_14134CA30(&pThis->tSlot60);
    DestroySlot_14134CA30(&pThis->tSlot);
    if (pThis->nCapacity >= 0)
    {
        void* pMemory = pThis->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
    }
}
