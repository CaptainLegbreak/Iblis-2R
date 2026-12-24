// Ported by tools/clone_port.py from the verified 0x00000001411918C0 (sub_00000001411918C0): the same code once relocations are masked.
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
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

extern const char g_00000001417EB500[];   // 0x00000001417EB500
struct ProtoString_1413B9650;
// the shared empty string
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
// GetEmptyString(): makes sure the shared empty string exists.
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }
// iblis: differs ported from a verified twin with the same code (tools/clone_port.py)
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

struct UnknownFieldSet_1411918C0
{
    void* pFields;
    UnknownFieldSet_1411918C0() : pFields(nullptr) {}
};

// A generated protobuf (2.x) message, 0x20 bytes.
struct Message_1411918C0
{
    const void* pVtbl;                         // 0x00
    UnknownFieldSet_1411918C0 tUnknownFields;  // 0x08
    unsigned int n10;
    unsigned int n14;
    unsigned int n18;
    unsigned int n1C;

    Message_1411918C0()
        : pVtbl(g_00000001417EB500)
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

struct RepeatedPtrField_1411918C0
{
    Message_1411918C0** ppElements;   // 0x00
    int nSize;                 // 0x08
    int nAllocated;            // 0x0C
    int nCapacity;             // 0x10
};

// RepeatedPtrFieldBase::Reserve(): grows the element array (declared on the shared field type).
struct Array_140A692E0;
struct Array_140A692E0
{
    void Reserve(int nMinimum);   // 0x0000000140A692E0
};

// Add(): reuses a cleared element when one is left, otherwise appends a new message.
// 0x000000014127A5F0
Message_1411918C0* sub_000000014127A5F0(RepeatedPtrField_1411918C0* pField)
{
    if (pField->nSize < pField->nAllocated)
        return pField->ppElements[pField->nSize++];
    if (pField->nAllocated == pField->nCapacity)
        (reinterpret_cast<Array_140A692E0*>(pField))->Reserve(pField->nCapacity + 1);
    Message_1411918C0* pMessage = new Message_1411918C0;
    ++pField->nAllocated;
    pField->ppElements[pField->nSize++] = pMessage;
    return pMessage;
}
