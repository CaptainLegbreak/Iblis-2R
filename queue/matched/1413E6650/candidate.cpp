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
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}
extern const char g_0000000141808768[];   // 0x0000000141808768
struct String_1413E6650
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[0x10];
    String_1413E6650() { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000Full; *pData = 0; }
};
inline void* __cdecl operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }
struct Object_1413E6650
{
    const void* pVtbl;
    String_1413E6650 tName;
    void* p30;
    void* p38;
    int n40;
    Object_1413E6650() : pVtbl(g_0000000141808768), p30(0), p38(0), n40(0) {}
};
// 0x00000001413E6650
Object_1413E6650* sub_00000001413E6650()
{
    return new (GetAllocator()->Alloc(0x48, 16)) Object_1413E6650;
}
