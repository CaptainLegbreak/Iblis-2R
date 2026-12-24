struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

extern void* g_00000001417195A0[];   // 0x00000001417195A0
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct Array_1406B4820;
void sub_00000001406B4820(Array_1406B4820* pThis);   // 0x00000001406B4820

struct Object_141338530
{
    const void* pVtbl;                      // 0x00
    void* pHandle;                          // 0x08
    void* p10;                              // 0x10
    long long nId;                          // 0x18
    char pad20[0x18];
    char tMember[8];                        // 0x38
};

// Destructor body: destroys the member at +0x38, releases the handle when its id is valid, then resets the vtable to
// the base's.
// 0x0000000141338530
void sub_0000000141338530(Object_141338530* pObject)
{
    pObject->pVtbl = (const char*)g_00000001417195A0;
    sub_00000001406B4820((Array_1406B4820*)pObject->tMember);
    if (pObject->nId >= 0)
    {
        void* pHandle = pObject->pHandle;
        sub_0000000140B3AC60()->Free(pHandle);
    }

    pObject->pVtbl = g_000000014167F0C8;
}
