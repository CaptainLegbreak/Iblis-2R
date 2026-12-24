// A protobuf oneof's mutable accessor, as protoc writes it: when another field of the oneof is set it is cleared
// first (every field is a message, so each case deletes it), then a new message is made for field 6.
#include "D2R/Allocator.h"

// The messages a oneof field can hold: deleted through their virtual destructor.
struct Message_141208AE0
{
    virtual ~Message_141208AE0();
};

extern const char g_0000000141701730[];   // 0x0000000141701730

// The message held by field 6: its vtable, the unknown fields, the has-bits and cached size, and one bool.
struct Field6_141208AE0
{
    const void* pVtbl;         // 0x00
    void* pUnknownFields;               // 0x08
    unsigned char aHasBits[8];          // 0x10  the has-bits, then the cached size
    bool bValue;                        // 0x18

    Field6_141208AE0()
    {
        pVtbl = g_0000000141701730;
        pUnknownFields = nullptr;
        for (int i = 0; i < 8; ++i)
            aHasBits[i] = 0;
        bValue = false;
    }
};

struct Owner_141208AE0
{
    char unk00[0x18];
    union ValueUnion
    {
        Message_141208AE0* pField1;
        Message_141208AE0* pField2;
        Message_141208AE0* pField3;
        Message_141208AE0* pField4;
        Message_141208AE0* pField5;
        Field6_141208AE0* pField6;
        Message_141208AE0* pField7;
        Message_141208AE0* pField8;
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
            delete (Message_141208AE0*)value_.pField6;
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

    Field6_141208AE0* mutable_field6();
};

// 0x0000000141208AE0
Field6_141208AE0* Owner_141208AE0::mutable_field6()
{
    if (!has_field6())
    {
        clear_value();
        // non-original: the allocator is read before the case is stored, as the original does; the inlined order is not known.
        IAllocator* pAllocator = g_pAllocator;
        set_has_field6();
        if (!pAllocator)
            pAllocator = g_pAllocator = new (&g_DefaultAllocator) DefaultAllocator;
        void* pMemory = pAllocator->Allocate(sizeof(Field6_141208AE0), 0x10);
        value_.pField6 = pMemory ? new (pMemory) Field6_141208AE0 : nullptr;
    }
    return value_.pField6;
}
