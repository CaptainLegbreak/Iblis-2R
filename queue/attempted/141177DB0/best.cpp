struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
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

extern const char g_00000001417CB828[];   // 0x00000001417CB828
inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

struct Object_141177DB0
{
    const void* pVtbl;                      // 0x00
    void* pData;                            // 0x08
    int nCount;                             // 0x10
    int nCapacity;                          // 0x14
    int nFlags;                             // 0x18
    int nExtra;                             // 0x1C

    Object_141177DB0()
    {
        pVtbl = g_00000001417CB828;
        pData = nullptr;
        nCapacity = 0;
        nFlags = 0;
        nExtra = 0;
        nCount = 0;
    }
};
// 0x0000000141177DB0
Object_141177DB0* sub_0000000141177DB0()
{
    Object_141177DB0* pObject = static_cast<Object_141177DB0*>(GetAllocator()->Alloc(0x20, 0x10));
    if (pObject)
        return new (pObject) Object_141177DB0();
    return nullptr;
}
