// Creates the object (0x160 bytes, from the engine allocator) with its two inline-buffer strings empty, and returns
// it in pResult (null when the allocation fails).
struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_0000000141E3F448;   // 0x0000000141E3F448
extern IAllocator* g_0000000141E3F510;   // 0x0000000141E3F510

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141E3F510)
    {
        g_0000000141E3F448.pVtbl = g_000000014169B820;
        g_0000000141E3F510 = reinterpret_cast<IAllocator*>(&g_0000000141E3F448);
    }
    return g_0000000141E3F510;
}

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

// A string with an inline buffer of N bytes; the top bit of the capacity marks the inline buffer.
template <unsigned long long N>
struct InlineString_140BF54A0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aInline[N];
    InlineString_140BF54A0()
    {
        nSize = 0;
        pData = aInline;
        nCapacity = 0x8000000000000000ULL | (N - 4);
        aInline[0] = 0;
    }
};

extern const char g_00000001416A40D0[];   // 0x00000001416A40D0

struct Object_140BF54A0
{
    const void* pVtbl;                      // 0x00
    int nFlags;                             // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    int n28;                                // 0x28
    InlineString_140BF54A0<0x40> tFirst;    // 0x30
    InlineString_140BF54A0<0x80> tSecond;   // 0x88
    char unk0x120[0x38];
    int n158;                               // 0x158

    Object_140BF54A0()
    {
        nFlags = 0xF;
        pVtbl = g_00000001416A40D0;
        p10 = nullptr;
        p18 = nullptr;
        p20 = nullptr;
        n28 = 0;
        n158 = 99;
    }
};

struct Ref_140BF54A0
{
    Object_140BF54A0* pObject;
};

// 0x0000000140BF54A0
Ref_140BF54A0* sub_0000000140BF54A0(Ref_140BF54A0* pResult)
{
    void* pMemory = GetAllocator()->Allocate(sizeof(Object_140BF54A0), 0x10);
    pResult->pObject = pMemory ? new (pMemory) Object_140BF54A0() : nullptr;
    return pResult;
}
