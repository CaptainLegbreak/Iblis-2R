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

extern const char g_0000000141810100[];   // 0x0000000141810100
struct ProtoString_1413B9650;
// the shared empty string
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
// GetEmptyString(): makes sure the shared empty string exists.
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

struct UnknownFieldSet_141270300
{
    void* pFields;
    UnknownFieldSet_141270300() : pFields(nullptr) {}
};

// A generated protobuf (2.x) message, 0x30 bytes.
struct Message_14141E470
{
    const void* pVtbl;                         // 0x00
    UnknownFieldSet_141270300 tUnknownFields;  // 0x08
    unsigned int aHasBits[1];                  // 0x10
    int n14;                                   // 0x14
    int n18;                                   // 0x18
    unsigned char pad1C[0x28 - 0x1C];
    unsigned int n28;                          // 0x28
    unsigned char pad2C[0x4];

    Message_14141E470()
        : pVtbl(g_0000000141810100)
    {
        SharedCtor();
    }
    void SharedCtor()
    {
        n14 = 0;
        n18 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        n28 = 0;
    }
    static void* operator new(unsigned long long nSize) noexcept
    {
        return GetAllocator()->Allocate(nSize, 0x10);
    }
};
struct RepeatedPtrField_14141E470
{
    Message_14141E470** ppElements;   // 0x00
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
// 0x000000014141E470
Message_14141E470* sub_000000014141E470(RepeatedPtrField_14141E470* pField)
{
    if (pField->nSize < pField->nAllocated)
        return pField->ppElements[pField->nSize++];
    if (pField->nAllocated == pField->nCapacity)
        (reinterpret_cast<Array_140A692E0*>(pField))->Reserve(pField->nCapacity + 1);
    Message_14141E470* pMessage = new Message_14141E470;
    ++pField->nAllocated;
    pField->ppElements[pField->nSize++] = pMessage;
    return pMessage;
}
