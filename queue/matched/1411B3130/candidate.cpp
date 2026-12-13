struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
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
extern const char g_00000001417CFE50[];   // 0x00000001417CFE50
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}
inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }
struct Object_1411B3130
{
    const void* pVtbl;   // 0x00
    void* pOwner;   // 0x08
    void* pMetadata;   // 0x10
    void* pFirst;   // 0x18
    void* pSecond;   // 0x20
    int nCachedSize;   // 0x28
    Object_1411B3130()
    {
        pVtbl = g_00000001417CFE50;
        pOwner = 0;
        pFirst = 0;
        pSecond = 0;
        nCachedSize = 0;
        pMetadata = 0;
    }
};
// 0x00000001411B3130
Object_1411B3130* sub_00000001411B3130()
{
    void* pMemory = GetAllocator()->Alloc(0x30, 16);
    return pMemory ? new (pMemory) Object_1411B3130() : 0;
}
