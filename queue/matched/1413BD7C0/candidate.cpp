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

extern void* g_00000001418054B0[];   // 0x00000001418054B0
struct ProtoString_1413B9650;
// the shared empty string
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
// GetEmptyString(): makes sure the shared empty string exists.
struct ProtoString_1413B9650;
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

// The unknown fields, kept as a string with a 16-byte inline buffer.
struct LiteString_1413BD7C0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];

    LiteString_1413BD7C0()
        : pData(aBuffer), nSize(0), nCapacity(0x800000000000000full)
    {
        aBuffer[0] = 0;
    }
};

// A generated protobuf (2.x) message, 0x60 bytes.
struct Message_1413BD7C0
{
    const void* pVtbl;                         // 0x00
    LiteString_1413BD7C0 tUnknownFields;  // 0x08
    unsigned int aHasBits[1];                  // 0x30
    int nCachedSize;                           // 0x34
    int n38;                                   // 0x38
    int n3C;                                   // 0x3C
    int n40;                                   // 0x40
    int n44;                                   // 0x44
    void* p48;                                 // 0x48
    int n50;                                   // 0x50
    bool b54;                                  // 0x54
    ProtoString_1413B9650* pString58;          // 0x58

    Message_1413BD7C0()
        : pVtbl(g_00000001418054B0)
    {
        SharedCtor();
    }
    void SharedCtor()
    {
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        pString58 = pEmpty;
        nCachedSize = 0;
        n38 = 0;
        n3C = 0;
        n40 = 0;
        n44 = 0;
        n50 = 0;
        p48 = nullptr;
        b54 = false;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(unsigned long long nSize) noexcept
    {
        return GetAllocator()->Allocate(nSize, 0x10);
    }
};

// New(): a fresh default message.
// 0x00000001413BD7C0
Message_1413BD7C0* sub_00000001413BD7C0()
{
    return new Message_1413BD7C0;
}
