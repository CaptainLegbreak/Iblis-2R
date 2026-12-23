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

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

// The message string: data pointer, size, capacity and a 16-byte inline buffer.
struct ProtoString_1413B9650
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aInline[0x10];
    ProtoString_1413B9650()
    {
        nSize = 0;
        pData = aInline;
        nCapacity = 0x800000000000000FULL;
        aInline[0] = 0;
    }
};
// the shared empty string
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

struct Message_141164D00
{
    char pad00[0x10];
    unsigned int aHasBits[1];   // 0x10
    char pad14[0x5c];
    ProtoString_1413B9650* pString;   // 0x58
};

// assigns from text and length
struct String_140035890
{
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
};

// set_ of a string field: marks it present, gives it its own string on first use, then copies the value in.
// 0x0000000141164D00
void sub_0000000141164D00(Message_141164D00* pThis, const ProtoString_1413B9650* pValue)
{
    pThis->aHasBits[0] |= 0x800;
    if (pThis->pString == g_0000000141DEAF58)
    {
        pThis->pString = new (GetAllocator()->Allocate(sizeof(ProtoString_1413B9650), 0x10)) ProtoString_1413B9650();
    }
    ProtoString_1413B9650* pString = pThis->pString;
    if (pString != pValue)
        ((String_140035890*)pString)->assign(pValue->pData, pValue->nSize);
}
