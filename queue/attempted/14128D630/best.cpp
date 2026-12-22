// A protobuf oneof's mutable accessor, as protoc writes it: when another field of the oneof is set it is cleared
// first (every field is a message, so each case deletes it), then a new message is made for field 6.
#include "D2R/Allocator.h"

// The messages a oneof field can hold: deleted through their virtual destructor.
struct Message_14128D630
{
    virtual ~Message_14128D630();
};

extern const char g_00000001417EED60[];   // 0x00000001417EED60

// The message held by field 6: its vtable, the unknown fields, the has-bits and cached size, and one bool.
struct Field6_14128D630
{
    const void* volatile pVtbl;         // 0x00
    void* pUnknownFields;               // 0x08
    unsigned int aHasBits[1];           // 0x10
    int nCachedSize;                    // 0x14
    bool bValue;                        // 0x18

    Field6_14128D630()
    {
        pUnknownFields = nullptr;
        pVtbl = g_00000001417EED60;
        nCachedSize = 0;
        bValue = false;
        aHasBits[0] = 0;
    }

    static void* operator new(unsigned long long nSize) noexcept
    {
        return GetAllocator()->Allocate(nSize, 0x10);
    }
};

struct Owner_14128D630
{
    char unk00[0x18];
    union ValueUnion
    {
        Message_14128D630* pField1;
        Message_14128D630* pField2;
        Message_14128D630* pField3;
        Message_14128D630* pField4;
        Message_14128D630* pField5;
        Field6_14128D630* pField6;
        Message_14128D630* pField7;
        Message_14128D630* pField8;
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
    bool has_field6() const { return value_case() == kField6; }
    void set_has_field6() { _oneof_case_[0] = kField6; }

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
            delete value_.pField5;
            break;
        case kField6:
            delete (Message_14128D630*)value_.pField6;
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
        _oneof_case_[0] = VALUE_NOT_SET;
    }

    Field6_14128D630* mutable_field6();
};

// 0x000000014128D630
Field6_14128D630* Owner_14128D630::mutable_field6()
{
    if (!has_field6())
    {
        clear_value();
        set_has_field6();
        value_.pField6 = new Field6_14128D630;
    }
    return value_.pField6;
}
