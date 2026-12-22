struct Adapter_140B2F0D0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);   // 0x20
};
Adapter_140B2F0D0* sub_0000000140B2F0D0();   // 0x0000000140B2F0D0
extern const char g_00000001417774A8[];   // 0x00000001417774A8

struct Impl_140B2F7A0
{
    void* _unk00[2];        // 0x00
    char* pItems;           // 0x10
};

struct Object_140B2F7A0
{
    const void* pVtbl;      // 0x00
    void* _unk08[3];        // 0x08
    Impl_140B2F7A0* pImpl;  // 0x20
};

// 0x0000000140B2F7A0
void sub_0000000140B2F7A0(Object_140B2F7A0* pThis)
{
    Adapter_140B2F0D0* pAlloc = sub_0000000140B2F0D0();
    if (pThis)
    {
        pThis->pVtbl = g_00000001417774A8;
        Impl_140B2F7A0* pImpl = pThis->pImpl;
        if (pImpl)
        {
            char* pItems = pImpl->pItems;
            if ((pImpl->pItems))
                sub_0000000140B2F0D0()->Free(pItems - 8);
            sub_0000000140B2F0D0()->Free(pImpl);
        }
        pAlloc->Free(pThis);
    }
}
