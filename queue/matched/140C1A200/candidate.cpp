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

// The message string: data pointer, size, capacity and a 16-byte inline buffer.
struct ProtoString_14132B2C0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aInline[0x10];
    ProtoString_14132B2C0()
    {
        nSize = 0;
        pData = aInline;
        nCapacity = 0x800000000000000FULL;
        aInline[0] = 0;
    }
};
// the shared empty string
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }


struct Message_140C1A200
{
    char pad00[0x10];
    unsigned int aHasBits[1];   // 0x10
    char pad14[0x4];
    ProtoString_14132B2C0* pString;   // 0x18
};

extern "C" unsigned long long __cdecl strlen(const char* pText);
#pragma intrinsic(strlen)

// assigns from text and length
struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};

// set_ of a string field from a C string: marks it present, gives it its own string on first use, then copies the
// text in.
// 0x0000000140C1A200
void sub_0000000140C1A200(Message_140C1A200* pThis, const char* pValue)
{
    pThis->aHasBits[0] |= 0x2;
    if (pThis->pString == g_0000000141CFBD30)
    {
        pThis->pString = new (GetAllocator()->Allocate(sizeof(ProtoString_14132B2C0), 0x10)) ProtoString_14132B2C0();
    }
    ((String_1400357E0*)(pThis->pString))->assign(pValue, *pValue ? strlen(pValue) : 0);
}
