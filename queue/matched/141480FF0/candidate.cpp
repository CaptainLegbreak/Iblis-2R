// iblis: std:c++17
struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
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

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}
inline void* operator new(unsigned long long, void* p) noexcept { return p; }
int sub_000000014144F570();   // 0x000000014144F570
void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020
__forceinline bool Logs() { return sub_000000014144F570() && sub_000000014144F570() <= 4; }
extern const char g_0000000141645AF8[];   // 0x0000000141645AF8
extern const char g_00000001417336D8[];   // 0x00000001417336D8
extern const char g_00000001417336F0[];   // 0x00000001417336F0
// Says for each message whether it is one of those that are sent.
struct Sampler
{
    const void* pVtbl;                          // 0x00
    float fRate;                                // 0x08

    __forceinline Sampler(const void* p, float f) : pVtbl(p), fRate(f) {}
};
// One in so many of a sender's messages.
struct EverySampler : Sampler
{
    unsigned int nCount;                        // 0x10
    float fSum;                                 // 0x14

    __forceinline explicit EverySampler(float f) : Sampler(g_00000001417336F0, f), nCount(0), fSum(1.0f) {}
};
// All or none of a sender's messages, by the sender's number.
struct SenderSampler : Sampler
{
    unsigned int nSender;                       // 0x10
    bool bIn;                                   // 0x14

    __forceinline SenderSampler(float f, unsigned int n) : Sampler(g_00000001417336D8, f), nSender(n), bIn(IsIn(f, n)) {}
    static __forceinline bool IsIn(float f, unsigned int n)
    {
        if (f == 1.0f)
            return true;
        if (f == 0.0f)
            return false;
        return n % static_cast<int>(1.0f / f) == 0;
    }
};
struct RefCount_141480FF0
{
    const void* pVtbl;                          // 0x00
    int nUses;                                  // 0x08
    int nWeaks;                                 // 0x0c

    __forceinline RefCount_141480FF0(const void* pTable) : nUses(1), nWeaks(1) { pVtbl = pTable; }
};
// The control block with the object in place.
template <class T>
struct Control_141480FF0 : RefCount_141480FF0
{
    T tObject;                                  // 0x10

    template <class... A>
    __forceinline Control_141480FF0(const A&... a) : RefCount_141480FF0(g_0000000141645AF8), tObject(a...) {}
};
struct Shared_141480FF0
{
    Sampler* pObject;                           // 0x00
    RefCount_141480FF0* pRep;                   // 0x08

    __forceinline Shared_141480FF0() : pObject(nullptr), pRep(nullptr) {}
    __forceinline Shared_141480FF0(Sampler* p, RefCount_141480FF0* pCount) : pObject(p), pRep(pCount) {}
    Shared_141480FF0(const Shared_141480FF0& t);
};
template <class T, class... A>
__forceinline Shared_141480FF0 MakeShared(const A&... a)
{
    void* const p = GetAllocator()->Allocate(sizeof(Control_141480FF0<T>), 0x10);
    Control_141480FF0<T>* const pControl = p ? new (p) Control_141480FF0<T>(a...) : nullptr;
    return Shared_141480FF0(&pControl->tObject, pControl);
}
// Makes the sampler of a kind: 0 counts, 1 goes by the sender.
// 0x0000000141480FF0
Shared_141480FF0 sub_0000000141480FF0(int nKind, float fRate, unsigned int nSender)
{
    if (fRate < 0.0f || fRate > 1.0f)
    {
        if (Logs())
            sub_0000000140B57020("Telemetry", 4, "<>", 0, "FlowControl: Rate %f is out of range", fRate);
        return Shared_141480FF0();
    }
    switch (nKind)
    {
    case 0:
        return MakeShared<EverySampler>(fRate);
    case 1:
        return MakeShared<SenderSampler>(fRate, nSender);
    }
    if (Logs())
        sub_0000000140B57020("Telemetry", 4, "<>", 0, "FlowControl: Invalid type %d", nKind);
    return Shared_141480FF0();
}
