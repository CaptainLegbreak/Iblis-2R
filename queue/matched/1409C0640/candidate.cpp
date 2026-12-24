struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

extern const char g_0000000141678E28[];   // 0x0000000141678E28
extern const char g_000000014167A2D8[];   // 0x000000014167A2D8
extern const char g_0000000141645A60[];   // 0x0000000141645A60

struct Object_1409C4E20
{
    const void* pVtbl;                      // 0x00
    char unk0x08[0x20 - 0x08];
    const void* pSecondVtbl;                // 0x20
    char unk0x28[0x38 - 0x28];
    void* pData;                            // 0x38
    long long nSize;                        // 0x40
    long long nCapacity;                    // 0x48  negative: the buffer is not owned
};

void sub_00000001409C4E20(Object_1409C4E20* pThis);   // 0x00000001409C4E20

// Destructor: runs the shared teardown, frees the owned buffer at 0x38, then falls back to the base vtable.
// 0x00000001409C0640
void sub_00000001409C0640(Object_1409C4E20* pObject)
{
    pObject->pVtbl = g_0000000141678E28;
    pObject->pSecondVtbl = g_000000014167A2D8;
    sub_00000001409C4E20(pObject);
    if (pObject->nCapacity >= 0)
    {
        void* pData = pObject->pData;
        sub_0000000140B3AC60()->Free(pData);
        pObject->pData = nullptr;
    }
    pObject->pVtbl = g_0000000141645A60;
}
