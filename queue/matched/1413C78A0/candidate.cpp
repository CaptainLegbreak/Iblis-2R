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

extern const char g_00000001418062C0[];   // 0x00000001418062C0
struct ProtoString_1413B9650;
// the shared empty string
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
// GetEmptyString(): makes sure the shared empty string exists.
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

// The unknown fields, kept as a string with a 16-byte inline buffer.
struct LiteString_1413C78A0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];

    LiteString_1413C78A0()
        : pData(aBuffer), nSize(0), nCapacity(0x800000000000000full)
    {
        aBuffer[0] = 0;
    }
};

// A generated protobuf (2.x) message, 0x68 bytes.
struct Message_1413C78A0
{
    const void* pVtbl;                         // 0x00
    LiteString_1413C78A0 tUnknownFields;  // 0x08
    unsigned int aHasBits[1];                  // 0x30
    int nCachedSize;                           // 0x34
    ProtoString_1413B9650* p38;
    void* n40;
    ProtoString_1413B9650* p48;
    void* n50;
    void* n58;
    unsigned int n60;
    unsigned char pad64[0x4];

    Message_1413C78A0()
        : pVtbl(g_00000001418062C0)
    {
        SharedCtor();
    }
    void SharedCtor()
    {
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p38 = pEmpty;
        p48 = pEmpty;
        n40 = 0;
        n50 = 0;
        n58 = 0;
        n60 = 0;
    }
    static void* operator new(unsigned long long nSize) noexcept
    {
        return GetAllocator()->Allocate(nSize, 0x10);
    }
};

// New(): a fresh default message.
// 0x00000001413C78A0
Message_1413C78A0* sub_00000001413C78A0()
{
    return new Message_1413C78A0;
}
