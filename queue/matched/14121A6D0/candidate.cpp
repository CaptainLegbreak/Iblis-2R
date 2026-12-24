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

extern const char g_0000000141703EF8[];   // 0x0000000141703EF8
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

// An empty tree header right after the vtable, as the map inside an extension set starts out.
struct Tree_14121A6D0
{
    void* p00;                      // 0x00
    void* pFirst;                   // 0x08
    void* pLast;                    // 0x10
    bool b18;                       // 0x18
    void* p20;                      // 0x20

    Tree_14121A6D0() : p00(nullptr)
    {
        pFirst = this;
        pLast = this;
        b18 = false;
        p20 = nullptr;
    }
};

// A generated protobuf (2.x) message, 0x80 bytes.
struct Message_14121A6D0
{
    const void* pVtbl;                         // 0x00
    Tree_14121A6D0 tTree;                      // 0x08
    void* pUnknownFields;                      // 0x30
    unsigned int aHasBits[1];                  // 0x38
    int nCachedSize;                           // 0x3C
    void* n40;                                 // 0x40
    void* n48;                                 // 0x48
    void* n50;                                 // 0x50
    ProtoString_14132B2C0* p58;                // 0x58
    ProtoString_14132B2C0* p60;                // 0x60
    ProtoString_14132B2C0* p68;                // 0x68
    void* n70;                                 // 0x70
    void* n78;                                 // 0x78

    Message_14121A6D0()
        : pVtbl(g_0000000141703EF8), pUnknownFields(nullptr)
    {
        SharedCtor();
    }
    void SharedCtor()
    {
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p58 = pEmpty;
        p60 = pEmpty;
        p68 = pEmpty;
        n40 = 0;
        n48 = 0;
        n50 = 0;
        n70 = 0;
        n78 = 0;
    }
    static void* operator new(unsigned long long nSize) noexcept
    {
        return GetAllocator()->Allocate(nSize, 0x10);
    }
};

struct RepeatedPtrField_14121A6D0
{
    Message_14121A6D0** ppElements;   // 0x00
    int nSize;                 // 0x08
    int nAllocated;            // 0x0C
    int nCapacity;             // 0x10
};

// RepeatedPtrFieldBase::Reserve(): grows the element array.
void Reserve(RepeatedPtrField_14121A6D0* pField, int nCapacity);   // 0x00000001409EF5D0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

// Add(): reuses a cleared element when one is left, otherwise appends a new message.
// 0x000000014121A6D0
Message_14121A6D0* sub_000000014121A6D0(RepeatedPtrField_14121A6D0* pField)
{
    if (pField->nSize < pField->nAllocated)
        return pField->ppElements[pField->nSize++];
    if (pField->nAllocated == pField->nCapacity)
        Reserve(pField, pField->nCapacity + 1);
    Message_14121A6D0* pMessage = new Message_14121A6D0;
    ++pField->nAllocated;
    pField->ppElements[pField->nSize++] = pMessage;
    return pMessage;
}
