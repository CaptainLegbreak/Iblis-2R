struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Handle_1408FD400
{
    void* pHandle;                  // 0x00
    void* p08;                      // 0x08
    long long nId;                  // 0x10 negative when nothing is held
};

struct Element_1408FD400
{
    char pad00[0x8];                // 0x00
    Handle_1408FD400 tHandle;     // 0x8
    char pad[0x120 - 0x8 - sizeof(Handle_1408FD400)];
};

// 0x00000001408FD400
// Destroys the elements in [pFirst, pLast): releases each held handle.
void sub_00000001408FD400(Element_1408FD400* pFirst, Element_1408FD400* pLast)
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
