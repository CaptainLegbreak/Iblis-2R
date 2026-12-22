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

extern const char g_00000001417CE890[];   // 0x00000001417CE890
struct ProtoString_1413B9650;
// the shared empty string
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
// GetEmptyString(): makes sure the shared empty string exists.
void sub_0000000140713320();   // 0x0000000140713320
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

struct UnknownFieldSet_1411AE680
{
    void* pFields;
    UnknownFieldSet_1411AE680() : pFields(nullptr) {}
};

// A repeated field: its constructor zeroes it.
struct Repeated_1411AE680_30
{
    void* pElements;
    int n08;
    int n0C;
    Repeated_1411AE680_30()
        : pElements(0), n08(0), n0C(0)
    {
    }
};

// A repeated field: its constructor zeroes it.
struct Repeated_1411AE680_48
{
    void* pElements;
    int n08;
    int n0C;
    int n10;
    Repeated_1411AE680_48()
        : pElements(0), n08(0), n0C(0), n10(0)
    {
    }
};

// A generated protobuf (2.x) message, 0x68 bytes.
struct Message_1411AE680
{
    const void* pVtbl;                         // 0x00
    UnknownFieldSet_1411AE680 tUnknownFields;  // 0x08
    unsigned int aHasBits[1];                  // 0x10
    int nCachedSize;                           // 0x14
    void* n18;
    ProtoString_1413B9650* p20;
    ProtoString_1413B9650* p28;
    Repeated_1411AE680_30 tRepeated30;   // 0x30
    unsigned char pad40[0x8];
    Repeated_1411AE680_48 tRepeated48;   // 0x48
    void* n60;

    Message_1411AE680()
        : pVtbl(g_00000001417CE890)
    {
        SharedCtor();
    }
    void SharedCtor()
    {
        sub_0000000140713320();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p20 = pEmpty;
        p28 = pEmpty;
        n18 = 0;
        n60 = 0;
    }
    static void* operator new(unsigned long long nSize) noexcept
    {
        return GetAllocator()->Allocate(nSize, 0x10);
    }
};

struct RepeatedPtrField_1411AE680
{
    Message_1411AE680** ppElements;   // 0x00
    int nSize;                 // 0x08
    int nAllocated;            // 0x0C
    int nCapacity;             // 0x10
};

// RepeatedPtrFieldBase::Reserve(): grows the element array.
void sub_0000000140A692E0(RepeatedPtrField_1411AE680* pField, int nCapacity);   // 0x0000000140A692E0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

// Add(): reuses a cleared element when one is left, otherwise appends a new message.
// 0x00000001411AE680
Message_1411AE680* sub_00000001411AE680(RepeatedPtrField_1411AE680* pField)
{
    if (pField->nSize < pField->nAllocated)
        return pField->ppElements[pField->nSize++];
    if (pField->nAllocated == pField->nCapacity)
        sub_0000000140A692E0(pField, pField->nCapacity + 1);
    Message_1411AE680* pMessage = new Message_1411AE680;
    ++pField->nAllocated;
    pField->ppElements[pField->nSize++] = pMessage;
    return pMessage;
}
