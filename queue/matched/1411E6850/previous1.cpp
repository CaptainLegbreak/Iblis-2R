// A scalar deleting destructor: the destructor, then operator delete through the default allocator (inlined).
struct IAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780
struct GeneratedMessage;
void sub_00000001411E68B0(GeneratedMessage* __restrict pThis);   // 0x00000001411E68B0

// 0x00000001411E6850
void* sub_00000001411E6850(void* pObject, unsigned int nFlags)
{
    sub_00000001411E68B0(reinterpret_cast<GeneratedMessage*>(pObject));
    if (nFlags & 1)
    {
        IAllocator* pAllocator = g_0000000141F2E780;
        if (!pAllocator)
        {
            g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
            pAllocator = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
            g_0000000141F2E780 = pAllocator;
        }
        if (pObject)
            pAllocator->Free(pObject);
    }
    return pObject;
}
