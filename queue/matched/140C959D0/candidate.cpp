#include <cstring>
#include <new>

struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }
extern void* g_00000001417A5CD0[];   // 0x00000001417A5CD0

// protobuf's GetEmptyString: makes sure the shared empty string exists and returns it.
inline ProtoString_1413B9650* GetEmptyString()
{
    ::google::protobuf::internal::GetEmptyString();
    return g_0000000141DEAF58;
}

struct UnknownFieldSet_Message
{
    void* pFields;                          // 0x00
    UnknownFieldSet_Message() : pFields(nullptr) {}
};

struct RepeatedPtrField_Message
{
    void** ppElements;                      // 0x00
    int nCurrent;                           // 0x08
    int nAllocated;                         // 0x0C
    int nTotal;                             // 0x10
    RepeatedPtrField_Message() : ppElements(nullptr), nCurrent(0), nAllocated(0), nTotal(0) {}
};

struct Message_0000000140D77D30
{
    const void* pVtbl;                      // 0x00
    UnknownFieldSet_Message tUnknown;       // 0x08
    unsigned int has_bits[1];               // 0x10
    int _cached_size_;                      // 0x14
    ProtoString_1413B9650* f_18;            // 0x18
    ProtoString_1413B9650* f_20;            // 0x20
    void* f_28;                             // 0x28
    void* f_30;                             // 0x30
    void* f_38;                             // 0x38
    void* f_40;                             // 0x40
    RepeatedPtrField_Message f_48;          // 0x48
    void* f_60;                             // 0x60
    void* f_68;                             // 0x68
    void* f_70;                             // 0x70
    void* f_78;                             // 0x78
    void* f_80;                             // 0x80
    void* f_88;                             // 0x88
    void* f_90;                             // 0x90
    void* f_98;                             // 0x98
    void* f_A0;                             // 0xA0

    Message_0000000140D77D30(const Message_0000000140D77D30& from) : pVtbl(g_00000001417A5CD0)
    {
        SharedCtor();
        MergeFrom(from);
    }
    void SharedCtor()
    {
        ProtoString_1413B9650* pEmpty = GetEmptyString();
        _cached_size_ = 0;
        f_18 = pEmpty;
        f_20 = pEmpty;
        f_28 = nullptr;
        f_30 = nullptr;
        f_38 = nullptr;
        f_40 = nullptr;
        f_60 = nullptr;
        f_68 = nullptr;
        f_70 = nullptr;
        f_78 = nullptr;
        f_80 = nullptr;
        f_88 = nullptr;
        f_90 = nullptr;
        f_98 = nullptr;
        f_A0 = nullptr;
        ::memset(has_bits, 0, sizeof(has_bits));
    }
    void MergeFrom(const Message_0000000140D77D30& from);   // 0x0000000140D77D30
};

// The user report with a number of its own beside it.
struct Report_140C959D0
{
    Message_0000000140D77D30 tMessage;      // 0x00
    int nA8;                                // 0xA8
};

// Copies the report into the memory given.
// 0x0000000140C959D0
Report_140C959D0* sub_0000000140C959D0(Report_140C959D0* pTo, const Report_140C959D0& tFrom)
{
    return new (pTo) Report_140C959D0(tFrom);
}
