struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

extern const char g_000000014171E280[];   // 0x000000014171E280
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct Array_1406B4820;
void sub_00000001406B4820(Array_1406B4820* pThis);   // 0x00000001406B4820

struct Object_14137D620
{
    const void* pVtbl;                      // 0x00
    void* pHandle;                          // 0x08
    void* p10;                              // 0x10
    long long nId;                          // 0x18
    char pad20[0x40 - 0x20];
    char tMember1[0x58 - 0x40];               // 0x40
    char tMember2[8];                       // 0x58
};

// Destructor body: destroys the members at 0x58 and 0x40, releases the handle when its id is valid, then resets the
// vtable to the base's.
// 0x000000014137D620
void sub_000000014137D620(Object_14137D620* pObject)
{
    pObject->pVtbl = g_000000014171E280;
    sub_00000001406B4820((Array_1406B4820*)pObject->tMember2);
    sub_00000001406B4820((Array_1406B4820*)pObject->tMember1);
    if (pObject->nId >= 0)
    {
        void* pHandle = pObject->pHandle;
        sub_0000000140B3AC60()->Free(pHandle);
    }

    pObject->pVtbl = g_000000014167F0C8;
}
