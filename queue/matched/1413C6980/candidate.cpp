struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

extern void* g_0000000141806860[];   // 0x0000000141806860
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Array_140724520;
void sub_0000000140724520(Array_140724520* pThis);   // 0x0000000140724520

struct Object_1413C6980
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
// 0x00000001413C6980
void sub_00000001413C6980(Object_1413C6980* pObject)
{
    pObject->pVtbl = (const char*)g_0000000141806860;
    sub_0000000140724520((Array_140724520*)pObject->tMember);
    if (pObject->nId >= 0)
    {
        void* pHandle = pObject->pHandle;
        sub_0000000140BB4BD0()->Free(pHandle);
    }

    pObject->pVtbl = g_000000014176C5F0;
}
