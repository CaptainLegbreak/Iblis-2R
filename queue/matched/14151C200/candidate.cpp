struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

extern const char g_0000000141820CA0[];   // 0x0000000141820CA0
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Array_140724520;
void sub_0000000140724520(Array_140724520* pThis);   // 0x0000000140724520

struct Object_14151C200
{
    const void* pVtbl;                      // 0x00
    void* pHandle;                          // 0x08
    void* p10;                              // 0x10
    long long nId;                          // 0x18
    char pad20[0x38 - 0x20];
    char tMember1[0x58 - 0x38];               // 0x38
    char tMember2[8];                       // 0x58
};

// Destructor body: destroys the members at 0x58 and 0x38, releases the handle when its id is valid, then resets the
// vtable to the base's.
// 0x000000014151C200
void sub_000000014151C200(Object_14151C200* pObject)
{
    pObject->pVtbl = g_0000000141820CA0;
    sub_0000000140724520((Array_140724520*)pObject->tMember2);
    sub_0000000140724520((Array_140724520*)pObject->tMember1);
    if (pObject->nId >= 0)
    {
        void* pHandle = pObject->pHandle;
        sub_0000000140BB4BD0()->Free(pHandle);
    }

    pObject->pVtbl = g_000000014176C5F0;
}
