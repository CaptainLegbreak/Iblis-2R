struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

extern const char g_0000000141766240[];   // 0x0000000141766240
extern const char g_00000001417674E8[];   // 0x00000001417674E8
extern const char g_00000001417320E0[];   // 0x00000001417320E0

struct Object_140A332A0
{
    const void* pVtbl;                      // 0x00
    char unk0x08[0x20 - 0x08];
    const void* pSecondVtbl;                // 0x20
    char unk0x28[0x38 - 0x28];
    void* pData;                            // 0x38
    long long nSize;                        // 0x40
    long long nCapacity;                    // 0x48  negative: the buffer is not owned
};

void sub_0000000140A37B10(Object_140A332A0* pObject);   // 0x0000000140A37B10

// Destructor: runs the shared teardown, frees the owned buffer at 0x38, then falls back to the base vtable.
// 0x0000000140A332A0
void sub_0000000140A332A0(Object_140A332A0* pObject)
{
    pObject->pVtbl = g_0000000141766240;
    pObject->pSecondVtbl = g_00000001417674E8;
    sub_0000000140A37B10(pObject);
    if (pObject->nCapacity >= 0)
    {
        void* pData = pObject->pData;
        sub_0000000140BB4BD0()->Free(pData);
        pObject->pData = nullptr;
    }
    pObject->pVtbl = g_00000001417320E0;
}
