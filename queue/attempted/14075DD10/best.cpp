struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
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
extern const char g_00000001417528D0[];   // 0x00000001417528D0
struct Object_14075DD10
{
    const void* pVtbl;
    void* p08;
    void* p10;
    void* p18;
    int n20;
    bool b24;
};
// 0x000000014075DD10
Object_14075DD10* sub_000000014075DD10()
{
    Object_14075DD10* p = (Object_14075DD10*)GetAllocator()->Allocate(sizeof(Object_14075DD10), 0x10);
    if (!p)
        return 0;
    *p = Object_14075DD10{};
    p->pVtbl = g_00000001417528D0;
    return p;
}
