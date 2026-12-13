struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Handle_14063C440
{
    void* pHandle;                  // 0x00
    void* p08;                      // 0x08
    long long nId;                  // 0x10 negative when nothing is held
};

struct Element_14063C440
{
    char pad00[0x18];                // 0x00
    Handle_14063C440 tHandle;     // 0x18
    char pad[0x550 - 0x18 - sizeof(Handle_14063C440)];
};

// 0x000000014063C440
// Destroys the elements in [pFirst, pLast): releases each held handle.
void sub_000000014063C440(Element_14063C440* pFirst, Element_14063C440* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        if (pFirst->tHandle.nId >= 0)
        {
            void* pHandle = pFirst->tHandle.pHandle;
            sub_0000000140BB4BD0()->Free(pHandle);
            pFirst->tHandle.pHandle = 0;
        }
    }
}
