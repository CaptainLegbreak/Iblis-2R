// A protobuf oneof's mutable accessor, as protoc writes it: when another field of the oneof is set it is cleared
// first (every field is a message, so each case deletes it), then a new message is made for field 7.
#include "D2R/Allocator.h"

// The messages a oneof field can hold: deleted through their virtual destructor.
struct Message_14128D720
{
    virtual ~Message_14128D720();
};

extern const char g_00000001417EEDF8[];   // 0x00000001417EEDF8

// The message held by field 7: its vtable, the unknown fields, the has-bits and cached size, a bool and an int.
struct Field7_14128D720
{
    const void* pVtbl;                  // 0x00
    void* pUnknownFields;               // 0x08
    unsigned int dwHasBits;             // 0x10
    int nCachedSize;                    // 0x14
    bool bValue;                        // 0x18
    int nValue;                         // 0x1C

    Field7_14128D720()
    {
        pVtbl = g_00000001417EEDF8;
        pUnknownFields = nullptr;
        dwHasBits = 0;
        nCachedSize = 0;
        bValue = false;
        nValue = 0;
    }
};

struct Owner_14128D720
{
    char unk00[0x18];
    union ValueUnion
    {
        Message_14128D720* pField1;
        Message_14128D720* pField2;
        Message_14128D720* pField3;
        Message_14128D720* pField4;
        Message_14128D720* pField5;
        Message_14128D720* pField6;
        Field7_14128D720* pField7;
        Message_14128D720* pField8;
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
    bool has_field7() const { return value_case() == kField7; }
    void set_has_field7() { _oneof_case_[0] = kField7; }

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
            delete value_.pField6;
            break;
        case kField7:
            delete (Message_14128D720*)value_.pField7;
            break;
        case kField8:
            delete value_.pField8;
            break;
        case VALUE_NOT_SET:
            break;
        }
    }

    Field7_14128D720* mutable_field7();
};

// 0x000000014128D720
Field7_14128D720* Owner_14128D720::mutable_field7()
{
    if (!has_field7())
    {
        clear_value();
        // non-original: the allocator is read before the case is stored, as the original does; the inlined order is not known.
        IAllocator* pAllocator = g_pAllocator;
        set_has_field7();
        if (!pAllocator)
            pAllocator = g_pAllocator = new (&g_DefaultAllocator) DefaultAllocator;
        void* pMemory = pAllocator->Allocate(sizeof(Field7_14128D720), 0x10);
        value_.pField7 = pMemory ? new (pMemory) Field7_14128D720 : nullptr;
    }
    return value_.pField7;
}
