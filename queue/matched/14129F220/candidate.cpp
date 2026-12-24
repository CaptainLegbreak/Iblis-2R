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

extern const char g_00000001417F15F8[];   // 0x00000001417F15F8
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

// An empty tree header right after the vtable, as the map inside an extension set starts out.
struct Tree_14129F220
{
    void* p00;                      // 0x00
    void* pFirst;                   // 0x08
    void* pLast;                    // 0x10
    bool b18;                       // 0x18
    void* p20;                      // 0x20

    Tree_14129F220() : p00(nullptr)
    {
        pFirst = this;
        pLast = this;
        b18 = false;
        p20 = nullptr;
    }
};

// A generated protobuf (2.x) message, 0x80 bytes.
struct Message_14129F220
{
    const void* pVtbl;                         // 0x00
    Tree_14129F220 tTree;                      // 0x08
    void* pUnknownFields;                      // 0x30
    unsigned int aHasBits[1];                  // 0x38
    int nCachedSize;                           // 0x3C
    void* n40;                                 // 0x40
    void* n48;                                 // 0x48
    void* n50;                                 // 0x50
    ProtoString_1413B9650* p58;                // 0x58
    ProtoString_1413B9650* p60;                // 0x60
    ProtoString_1413B9650* p68;                // 0x68
    void* n70;                                 // 0x70
    void* n78;                                 // 0x78

    Message_14129F220()
        : pVtbl(g_00000001417F15F8), pUnknownFields(nullptr)
    {
        SharedCtor();
    }
    void SharedCtor()
    {
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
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

struct RepeatedPtrField_14129F220
{
    Message_14129F220** ppElements;   // 0x00
    int nSize;                 // 0x08
    int nAllocated;            // 0x0C
    int nCapacity;             // 0x10
};

// RepeatedPtrFieldBase::Reserve(): grows the element array.
void Reserve(RepeatedPtrField_14129F220* pField, int nCapacity);   // 0x0000000140A692E0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

// Add(): reuses a cleared element when one is left, otherwise appends a new message.
// 0x000000014129F220
Message_14129F220* sub_000000014129F220(RepeatedPtrField_14129F220* pField)
{
    if (pField->nSize < pField->nAllocated)
        return pField->ppElements[pField->nSize++];
    if (pField->nAllocated == pField->nCapacity)
        Reserve(pField, pField->nCapacity + 1);
    Message_14129F220* pMessage = new Message_14129F220;
    ++pField->nAllocated;
    pField->ppElements[pField->nSize++] = pMessage;
    return pMessage;
}
