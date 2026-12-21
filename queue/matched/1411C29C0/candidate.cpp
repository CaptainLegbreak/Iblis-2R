extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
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

extern const char g_00000001417F0D68[];   // 0x00000001417F0D68
struct ProtoString_1413B9650;
// the shared empty string
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
// GetEmptyString(): makes sure the shared empty string exists.
void sub_0000000140713320();   // 0x0000000140713320
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

struct Message_1412A1230
{
    const void* pVtbl;
    void* pUnknown;
    unsigned int nHasBits;
    int nCachedSize;
    void* p18;
    ProtoString_1413B9650* p20;
    void* p28;
    void* p30;
    void* p38;
    unsigned int n40;
    bool b44;
    void* p48;
    void* p50;
    ProtoString_1413B9650* p58;

    Message_1412A1230() : pVtbl(g_00000001417F0D68), pUnknown(nullptr)
    {
        sub_0000000140713320();
        auto pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        nHasBits = 0;
        _ReadWriteBarrier();
        p20 = pEmpty;
        p58 = pEmpty;
        p18 = nullptr;
        p28 = nullptr;
        p30 = nullptr;
        n40 = 0;
        p38 = nullptr;
        p48 = nullptr;
        p50 = nullptr;
        b44 = false;
    }
    static void* operator new(unsigned long long nSize) noexcept
    {
        return GetAllocator()->Allocate(nSize, 0x10);
    }
};

struct RepeatedPtrField_14015C740
{
    Message_1412A1230** ppElements;   // 0x00
    int nSize;                 // 0x08
    int nAllocated;            // 0x0C
    int nCapacity;             // 0x10
};

// RepeatedPtrFieldBase::Reserve(): grows the element array.
void sub_0000000140A692E0(RepeatedPtrField_14015C740* pField, int nCapacity);   // 0x0000000140A692E0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

// Add(): reuses a cleared element when one is left, otherwise appends a new message.
// 0x00000001411C29C0
Message_1412A1230* sub_00000001411C29C0(RepeatedPtrField_14015C740* pField)
{
    if (pField->nSize < pField->nAllocated)
        return pField->ppElements[pField->nSize++];
    if (pField->nAllocated == pField->nCapacity)
        sub_0000000140A692E0(pField, pField->nCapacity + 1);
    Message_1412A1230* pMessage = new Message_1412A1230;
    ++pField->nAllocated;
    pField->ppElements[pField->nSize++] = pMessage;
    return pMessage;
}
