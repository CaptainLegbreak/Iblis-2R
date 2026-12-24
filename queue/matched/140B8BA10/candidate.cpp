struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Buffer_140B8BA10
{
    void* pData;                    // 0x00
    char pad08[0x10 - 0x8];
    long long nHandle;              // 0x10
    char pad18[0x30 - 0x18];

    ~Buffer_140B8BA10()
    {
        if (nHandle >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Object_140B8BA10
{
    char pad00[0x18];
    const void* pVtbl18;            // 0x18
    char pad20[0x38 - 0x20];
    char tMember38[0x130 - 0x38];   // 0x38
    Buffer_140B8BA10 tSecond;       // 0x130
    Buffer_140B8BA10 tFirst;        // 0x160
};

extern const char g_00000001416697B8[];   // 0x00000001416697B8
struct Object_140B8C150;
void sub_0000000140B8C150(Object_140B8C150* pThis);   // 0x0000000140B8C150

// Frees the two allocator buffers (+0x190, then +0x160), destroys the member at +0x38 and drops the +0x18 subobject to its base vtable.
// 0x0000000140B8BA10
void sub_0000000140B8BA10(Object_140B8BA10* pThis)
{
    pThis->tFirst.~Buffer_140B8BA10();
    pThis->tSecond.~Buffer_140B8BA10();
    sub_0000000140B8C150((Object_140B8C150*)pThis->tMember38);
    pThis->pVtbl18 = g_00000001416697B8;
}
