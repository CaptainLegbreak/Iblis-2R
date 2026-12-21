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

extern const char g_00000001417D5930[];   // 0x00000001417D5930
struct ProtoString_1413B9650;
// the shared empty string
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
// GetEmptyString(): makes sure the shared empty string exists.
void sub_0000000140713320();   // 0x0000000140713320
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

struct UnknownFieldSet_1411DC3B0
{
    void* pFields;
    UnknownFieldSet_1411DC3B0() : pFields(nullptr) {}
};

// A generated protobuf (2.x) message, 0x58 bytes.
struct Message_1411DC3B0
{
    const void* pVtbl;                         // 0x00
    UnknownFieldSet_1411DC3B0 tUnknownFields;  // 0x08
    unsigned int aHasBits[1];                  // 0x10
    int nCachedSize;                           // 0x14
    void* n18;
    void* n20;
    void* n28;
    unsigned int n30;
    unsigned char pad34[0x4];
    void* n38;
    void* n40;
    void* n48;
    unsigned int n50;
    unsigned char pad54[0x4];

    Message_1411DC3B0()
        : pVtbl(g_00000001417D5930)
    {
        SharedCtor();
    }
    void SharedCtor()
    {
        n20 = 0;
        n28 = 0;
        n30 = 0;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        n18 = 0;
        n50 = 0;
        n38 = 0;
        n40 = 0;
        n48 = 0;
    }
    static void* operator new(unsigned long long nSize) noexcept
    {
        return GetAllocator()->Allocate(nSize, 0x10);
    }
};

struct RepeatedPtrField_1411DC3B0
{
    Message_1411DC3B0** ppElements;   // 0x00
    int nSize;                 // 0x08
    int nAllocated;            // 0x0C
    int nCapacity;             // 0x10
};

// RepeatedPtrFieldBase::Reserve(): grows the element array (declared on the shared field type).
struct RepeatedPtrField_14015C740;
void sub_0000000140A692E0(RepeatedPtrField_14015C740* pField, int nCapacity);   // 0x0000000140A692E0

// Add(): reuses a cleared element when one is left, otherwise appends a new message.
// 0x00000001411DC3B0
Message_1411DC3B0* sub_00000001411DC3B0(RepeatedPtrField_1411DC3B0* pField)
{
    if (pField->nSize < pField->nAllocated)
        return pField->ppElements[pField->nSize++];
    if (pField->nAllocated == pField->nCapacity)
        sub_0000000140A692E0(reinterpret_cast<RepeatedPtrField_14015C740*>(pField), pField->nCapacity + 1);
    Message_1411DC3B0* pMessage = new Message_1411DC3B0;
    ++pField->nAllocated;
    pField->ppElements[pField->nSize++] = pMessage;
    return pMessage;
}
