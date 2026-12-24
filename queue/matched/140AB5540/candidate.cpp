struct Hooks_140AC6E00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);   // 0x20
};
Hooks_140AC6E00* sub_0000000140AB60C0();   // 0x0000000140AB60C0
extern const char g_000000014168A180[];   // 0x000000014168A180

struct Impl_140AB5540
{
    void* _unk00[2];        // 0x00
    char* pItems;           // 0x10
};

struct Object_140AB5540
{
    const void* pVtbl;      // 0x00
    void* _unk08[3];        // 0x08
    Impl_140AB5540* pImpl;  // 0x20
};

// 0x0000000140AB5540
void sub_0000000140AB5540(Object_140AB5540* pThis)
{
    Hooks_140AC6E00* pAlloc = sub_0000000140AB60C0();
    if (pThis)
    {
        pThis->pVtbl = g_000000014168A180;
        Impl_140AB5540* pImpl = pThis->pImpl;
        if (pImpl)
        {
            char* pItems = pImpl->pItems;
            if ((pImpl->pItems))
                sub_0000000140AB60C0()->Free(pItems - 8);
            sub_0000000140AB60C0()->Free(pImpl);
        }
        pAlloc->Free(pThis);
    }
}
