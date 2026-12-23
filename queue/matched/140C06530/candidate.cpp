struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Buffer_140C06530
{
    void* pData;                    // 0x00
    char pad08[0x10 - 0x08];
    long long nHandle;              // 0x10
    char pad18[0x30 - 0x18];

    ~Buffer_140C06530()
    {
        if (nHandle >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Object_140C06530
{
    char pad00[0x18];
    const void* pVtbl18;            // 0x18
    char pad20[0x38 - 0x20];
    char tMember38[0x160 - 0x38];   // 0x38
    Buffer_140C06530 tSecond;       // 0x160
    Buffer_140C06530 tFirst;        // 0x190
};

extern const char g_0000000141737BC8[];   // 0x0000000141737BC8
struct Object_140C06C70;
void sub_0000000140C06C70(Object_140C06C70* pThis);   // 0x0000000140C06C70

// Frees the two allocator buffers (+0x190, then +0x160), destroys the member at +0x38 and drops the +0x18 subobject to its base vtable.
// 0x0000000140C06530
void sub_0000000140C06530(Object_140C06530* pThis)
{
    pThis->tFirst.~Buffer_140C06530();
    pThis->tSecond.~Buffer_140C06530();
    sub_0000000140C06C70((Object_140C06C70*)pThis->tMember38);
    pThis->pVtbl18 = g_0000000141737BC8;
}
