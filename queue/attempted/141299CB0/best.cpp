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

extern const char g_00000001417EFEE0[];   // 0x00000001417CB828
inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

struct Object_141299CB0
{
    const void* pVtbl;                      // 0x00
    void* pFirst;                           // 0x08
    void* pSecond;                          // 0x10
    void* pThird;                           // 0x18
    void* pFourth;                          // 0x20
    int nValue;                             // 0x28

    Object_141299CB0()
    {
        pVtbl = g_00000001417EFEE0;
        pFirst = nullptr;
        pSecond = nullptr;
        pThird = nullptr;
        nValue = 0;
        pFourth = nullptr;
    }
};
// 0x0000000141299CB0
Object_141299CB0* sub_0000000141299CB0()
{
    Object_141299CB0* pObject = static_cast<Object_141299CB0*>(GetAllocator()->Alloc(0x30, 0x10));
    if (pObject)
        return new (pObject) Object_141299CB0();
    return nullptr;
}
