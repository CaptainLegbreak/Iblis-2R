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
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}
extern const char g_000000014171BBD8[];   // 0x000000014171BBD8
struct String_141357C00
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[0x10];
    String_141357C00() { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000Full; *pData = 0; }
};
inline void* __cdecl operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }
struct Object_141357C00
{
    const void* pVtbl;
    String_141357C00 tName;
    void* p30;
    void* p38;
    int n40;
    Object_141357C00() : pVtbl(g_000000014171BBD8), p30(0), p38(0), n40(0) {}
};
// 0x0000000141357C00
Object_141357C00* sub_0000000141357C00()
{
    return new (GetAllocator()->Alloc(0x48, 16)) Object_141357C00;
}
