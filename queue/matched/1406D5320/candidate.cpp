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

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

void sub_0000000140663DD0(void* pObject);   // 0x0000000140663DD0
// iblis: differs called here as the owned object's destructor, with only the object; other units pass more arguments

struct Holder_1406D5320
{
    char pad00[0x10];
    void* pObject;                          // 0x10
};

// Destroys and frees the owned object (when there is one); returns the holder.
// 0x00000001406D5320
Holder_1406D5320* sub_00000001406D5320(Holder_1406D5320* pHolder)
{
    void* pObject = pHolder->pObject;
    if (pObject)
    {
        sub_0000000140663DD0(pObject);
        GetAllocator()->Free(pObject);
    }
    return pHolder;
}
