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
struct Object
{
    const void* pVtbl;
};
extern const char g_00000001417388B0[];   // 0x00000001417388B0
struct Map_140545710;
void sub_0000000140545710(Map_140545710* pMap);   // 0x0000000140545710

// 0x0000000141342A50
Object* sub_0000000141342A50(Object* pObject, unsigned int nFlags)
{
    sub_0000000140545710(reinterpret_cast<Map_140545710*>((char*)pObject + 0x18));
    pObject->pVtbl = g_00000001417388B0;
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
