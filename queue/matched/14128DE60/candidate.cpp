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

extern const char g_00000001417EF188[];   // 0x00000001417EF188
// GetEmptyString(): makes sure the shared empty string exists.
struct ProtoString_1413B9650;
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }

// One of the oneof's message alternatives (all are generated messages with a virtual destructor).
struct OneofMessage_14128DE60
{
    virtual ~OneofMessage_14128DE60();
};

// The alternative this accessor makes: a generated protobuf (2.x) message, 0x38 bytes.
struct Message_14128DE60
{
    const void* pVtbl;                      // 0x00
    void* pUnknownFields;                   // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* pRepeated20;                      // 0x20
    long long nRepeated28;                  // 0x28
    int nRepeated30;                        // 0x30

    Message_14128DE60()
        : pUnknownFields(nullptr), pVtbl(g_00000001417EF188), pRepeated20(nullptr), nRepeated28(0), nRepeated30(0)
    {
        SharedCtor();
    }
    void SharedCtor()
    {
        ::google::protobuf::internal::GetEmptyString();
        p10 = nullptr;
        p18 = nullptr;
    }
    static void* operator new(unsigned long long nSize) noexcept
    {
        return GetAllocator()->Allocate(nSize, 0x10);
    }
};

struct Owner_14128DE60
{
    char pad00[0x28];
    union
    {
        OneofMessage_14128DE60* pValue3;
        OneofMessage_14128DE60* pValue4;
        OneofMessage_14128DE60* pValue5;
        OneofMessage_14128DE60* pValue6;
        OneofMessage_14128DE60* pValue7;
        Message_14128DE60* pValue8;
    };                                      // 0x28
    int nValueCase;                         // 0x30
};

// mutable_<field 8>() of a generated message's oneof: clears the other alternative (deleting a message one) and makes
// a new message for case 8 when it is not the one set.
// non-original: __restrict stands for what LTCG knew (the allocator global is not reached through pThis), which lets
// the case store move after the global's load as in the image.
// 0x000000014128DE60
Message_14128DE60* sub_000000014128DE60(Owner_14128DE60* __restrict pThis)
{
    if (pThis->nValueCase != 8)
    {
        switch (pThis->nValueCase)
        {
        case 3:
            delete pThis->pValue3;
            break;
        case 4:
            delete pThis->pValue4;
            break;
        case 5:
            delete pThis->pValue5;
            break;
        case 6:
            delete pThis->pValue6;
            break;
        case 7:
            delete pThis->pValue7;
            break;
        case 8:
            delete reinterpret_cast<OneofMessage_14128DE60*>(pThis->pValue8);
            break;
        }
        pThis->nValueCase = 0;
        pThis->nValueCase = 8;
        pThis->pValue8 = new Message_14128DE60;
    }
    return pThis->pValue8;
}
