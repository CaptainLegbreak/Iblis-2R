struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Handle_14088C010
{
    void* pHandle;                  // 0x00
    void* p08;                      // 0x08
    long long nId;                  // 0x10 negative when nothing is held
};

struct Element_14088C010
{
    char pad00[0x8];                // 0x00
    Handle_14088C010 tHandle;     // 0x8
    char pad[0x120 - 0x8 - sizeof(Handle_14088C010)];
};

// 0x000000014088C010
// Destroys the elements in [pFirst, pLast): releases each held handle.
void sub_000000014088C010(Element_14088C010* pFirst, Element_14088C010* pLast)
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
