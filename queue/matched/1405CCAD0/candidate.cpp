struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Handle_1405CCAD0
{
    void* pHandle;                  // 0x00
    void* p08;                      // 0x08
    long long nId;                  // 0x10 negative when nothing is held
};

struct Element_1405CCAD0
{
    char pad00[0x18];                // 0x00
    Handle_1405CCAD0 tHandle;     // 0x18
    char pad[0x550 - 0x18 - sizeof(Handle_1405CCAD0)];
};

// 0x00000001405CCAD0
// Destroys the elements in [pFirst, pLast): releases each held handle.
void sub_00000001405CCAD0(Element_1405CCAD0* pFirst, Element_1405CCAD0* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        if (pFirst->tHandle.nId >= 0)
        {
            void* pHandle = pFirst->tHandle.pHandle;
            sub_0000000140B3AC60()->Free(pHandle);
            pFirst->tHandle.pHandle = 0;
        }
    }
}
