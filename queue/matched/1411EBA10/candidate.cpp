// Ported by tools/clone_port.py from the verified 0x000000014110D310 (sub_000000014110D310): the same code once relocations are masked.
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

extern const char g_00000001416FCB58[];   // 0x00000001416FCB58
struct ProtoString_14132B2C0;
// the shared empty string
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
// GetEmptyString(): makes sure the shared empty string exists.
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }
// iblis: differs ported from a verified twin with the same code (tools/clone_port.py)
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

struct UnknownFieldSet_14110D310
{
    void* pFields;
    UnknownFieldSet_14110D310() : pFields(nullptr) {}
};

// A generated protobuf (2.x) message, 0x20 bytes.
struct Message_14110D310
{
    const void* pVtbl;                         // 0x00
    UnknownFieldSet_14110D310 tUnknownFields;  // 0x08
    unsigned int n10;
    unsigned int n14;
    unsigned int n18;
    unsigned int n1C;

    Message_14110D310()
        : pVtbl(g_00000001416FCB58)
    {
        SharedCtor();
    }
    void SharedCtor()
    {
        n14 = 0;
        n18 = 0;
        n1C = 0;
        n10 = 0;
    }
    static void* operator new(unsigned long long nSize) noexcept
    {
        return GetAllocator()->Allocate(nSize, 0x10);
    }
};

struct RepeatedPtrField_14110D310
{
    Message_14110D310** ppElements;   // 0x00
    int nSize;                 // 0x08
    int nAllocated;            // 0x0C
    int nCapacity;             // 0x10
};

// RepeatedPtrFieldBase::Reserve(): grows the element array (declared on the shared field type).
struct Array_1409EF5D0;
struct Array_1409EF5D0
{
    void Reserve(int nMinimum);   // 0x00000001409EF5D0
};

// Add(): reuses a cleared element when one is left, otherwise appends a new message.
// 0x00000001411EBA10
Message_14110D310* sub_00000001411EBA10(RepeatedPtrField_14110D310* pField)
{
    if (pField->nSize < pField->nAllocated)
        return pField->ppElements[pField->nSize++];
    if (pField->nAllocated == pField->nCapacity)
        (reinterpret_cast<Array_1409EF5D0*>(pField))->Reserve(pField->nCapacity + 1);
    Message_14110D310* pMessage = new Message_14110D310;
    ++pField->nAllocated;
    pField->ppElements[pField->nSize++] = pMessage;
    return pMessage;
}
