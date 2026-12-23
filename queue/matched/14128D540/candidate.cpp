// A protobuf oneof's mutable accessor, as protoc writes it: when another field of the oneof is set it is cleared
// first (every field is a message, so each case deletes it), then a new message is made for field 5.
#include "D2R/Allocator.h"

// The messages a oneof field can hold: deleted through their virtual destructor.
struct Message_14128D540
{
    virtual ~Message_14128D540();
};

extern const char g_00000001417EF058[];   // 0x00000001417EF058

// The message held by field 5, built empty.
struct Field5_14128D540
{
    const void* pVtbl;                  // 0x00
    void* pUnknownFields;               // 0x08
    unsigned int dwHasBits;             // 0x10
    int nCachedSize;                    // 0x14
    void* pFirst;                       // 0x18
    bool bSecond;                       // 0x20
    char aUnknown21[0x30 - 0x21];
    unsigned int nCase;                 // 0x30

    Field5_14128D540()
    {
        pVtbl = g_00000001417EF058;
        pUnknownFields = nullptr;
        dwHasBits = 0;
        nCachedSize = 0;
        pFirst = nullptr;
        bSecond = false;
        nCase = 0;
    }
};

struct Owner_14128D540
{
    char unk00[0x18];
    union ValueUnion
    {
        Message_14128D540* pField1;
        Message_14128D540* pField2;
        Message_14128D540* pField3;
        Message_14128D540* pField4;
        Field5_14128D540* pField5;
        Message_14128D540* pField6;
        Message_14128D540* pField7;
        Message_14128D540* pField8;
    } value_;                           // 0x18
    unsigned int _oneof_case_[1];       // 0x20

    enum ValueCase
    {
        kField1 = 1,
        kField2 = 2,
        kField3 = 3,
        kField4 = 4,
        kField5 = 5,
        kField6 = 6,
        kField7 = 7,
        kField8 = 8,
        VALUE_NOT_SET = 0,
    };

    ValueCase value_case() const { return static_cast<ValueCase>(_oneof_case_[0]); }
    bool has_field5() const { return value_case() == kField5; }
    void set_has_field5() { _oneof_case_[0] = kField5; }

    void clear_value()
    {
        switch (value_case())
        {
        case kField1:
            delete value_.pField1;
            break;
        case kField2:
            delete value_.pField2;
            break;
        case kField3:
            delete value_.pField3;
            break;
        case kField4:
            delete value_.pField4;
            break;
        case kField5:
            delete (Message_14128D540*)value_.pField5;
            break;
        case kField6:
            delete value_.pField6;
            break;
        case kField7:
            delete value_.pField7;
            break;
        case kField8:
            delete value_.pField8;
            break;
        case VALUE_NOT_SET:
            break;
        }
    }

    Field5_14128D540* mutable_field5();
};

// 0x000000014128D540
Field5_14128D540* Owner_14128D540::mutable_field5()
{
    if (!has_field5())
    {
        clear_value();
        // non-original: the allocator is read before the case is stored, as the original does; the inlined order is not known.
        IAllocator* pAllocator = g_pAllocator;
        set_has_field5();
        if (!pAllocator)
            pAllocator = g_pAllocator = new (&g_DefaultAllocator) DefaultAllocator;
        void* pMemory = pAllocator->Allocate(sizeof(Field5_14128D540), 0x10);
        value_.pField5 = pMemory ? new (pMemory) Field5_14128D540 : nullptr;
    }
    return value_.pField5;
}
