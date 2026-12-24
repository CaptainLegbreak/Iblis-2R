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

extern const char g_0000000141724A58[];   // 0x0000000141724A58
struct ProtoString_14132B2C0;
// the shared empty string
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
// GetEmptyString(): makes sure the shared empty string exists.
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

// The unknown fields, kept as a string with a 16-byte inline buffer.
struct LiteString_1412F4580
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];

    LiteString_1412F4580()
        : pData(aBuffer), nSize(0), nCapacity(0x800000000000000full)
    {
        *pData = 0;
    }
};

// A repeated field: its constructor zeroes it.
struct Repeated_1412F4580_48
{
    void* pElements;
    int n08;
    int n0C;
    int n10;
    Repeated_1412F4580_48()
        : pElements(0), n08(0), n0C(0), n10(0)
    {
    }
};

// A generated protobuf (2.x) message, 0x60 bytes.
struct Message_1412F4580
{
    const void* pVtbl;                         // 0x00
    LiteString_1412F4580 tUnknownFields;  // 0x08
    unsigned int aHasBits[1];                  // 0x30
    int nCachedSize;                           // 0x34
    ProtoString_14132B2C0* p38;
    ProtoString_14132B2C0* p40;
    Repeated_1412F4580_48 tRepeated48;   // 0x48

    Message_1412F4580()
        : pVtbl(g_0000000141724A58)
    {
        SharedCtor();
    }
    void SharedCtor()
    {
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p38 = pEmpty;
        p40 = pEmpty;
    }
    static void* operator new(unsigned long long nSize) noexcept
    {
        return GetAllocator()->Allocate(nSize, 0x10);
    }
};

struct RepeatedPtrField_1412F4580
{
    Message_1412F4580** ppElements;   // 0x00
    int nSize;                 // 0x08
    int nAllocated;            // 0x0C
    int nCapacity;             // 0x10
};

// RepeatedPtrFieldBase::Reserve(): grows the element array.
void Reserve(RepeatedPtrField_1412F4580* pField, int nCapacity);   // 0x00000001409EF5D0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

// Add(): reuses a cleared element when one is left, otherwise appends a new message.
// 0x00000001412F4580
Message_1412F4580* sub_00000001412F4580(RepeatedPtrField_1412F4580* pField)
{
    if (pField->nSize < pField->nAllocated)
        return pField->ppElements[pField->nSize++];
    if (pField->nAllocated == pField->nCapacity)
        Reserve(pField, pField->nCapacity + 1);
    Message_1412F4580* pMessage = new Message_1412F4580;
    ++pField->nAllocated;
    pField->ppElements[pField->nSize++] = pMessage;
    return pMessage;
}
