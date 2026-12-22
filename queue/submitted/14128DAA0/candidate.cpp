// A protobuf oneof's mutable accessor, as protoc writes it: when another field of the oneof is set it is cleared
// first (every field is a message, so each case deletes it), then a new message is made for field 4.
#include "D2R/Allocator.h"

// The messages a oneof field can hold: deleted through their virtual destructor.
struct Message_14128DAA0
{
    virtual ~Message_14128DAA0();
};

extern const char g_00000001417EECC8[];   // 0x00000001417EECC8

// The message held by field 4: its vtable, the unknown fields, a repeated field, the has-bits and cached size.
struct Field4_14128DAA0
{
    const void* pVtbl;                  // 0x00
    void* pUnknownFields;               // 0x08
    void* pArena;                       // 0x10
    long long nCount;                   // 0x18
    void* pElements;                    // 0x20
    unsigned long long qwHasBits;       // 0x28  the has-bits, then the cached size

    Field4_14128DAA0()
    {
        pVtbl = g_00000001417EECC8;
        pUnknownFields = nullptr;
        pElements = nullptr;
        qwHasBits = 0;
        pArena = nullptr;
        nCount = 0;
    }
};

struct Owner_14128DAA0
{
    char unk00[0x28];
    union ValueUnion
    {
        Message_14128DAA0* pField3;
        Field4_14128DAA0* pField4;
        Message_14128DAA0* pField5;
        Message_14128DAA0* pField6;
        Message_14128DAA0* pField7;
        Message_14128DAA0* pField8;
    } value_;                           // 0x28
    unsigned int _oneof_case_[1];       // 0x30

    enum ValueCase
    {
        kField3 = 3,
        kField4 = 4,
        kField5 = 5,
        kField6 = 6,
        kField7 = 7,
        kField8 = 8,
        VALUE_NOT_SET = 0,
    };

    ValueCase value_case() const { return static_cast<ValueCase>(_oneof_case_[0]); }
    bool has_field4() const { return value_case() == kField4; }
    void set_has_field4() { _oneof_case_[0] = kField4; }

    void clear_value()
    {
        switch (value_case())
        {
        case kField3:
            delete value_.pField3;
            break;
        case kField4:
            delete (Message_14128DAA0*)value_.pField4;
            break;
        case kField5:
            delete value_.pField5;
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

    Field4_14128DAA0* mutable_field4();
};

// 0x000000014128DAA0
Field4_14128DAA0* Owner_14128DAA0::mutable_field4()
{
    if (!has_field4())
    {
        clear_value();
        // non-original: the allocator is read before the case is stored, as the original does; the inlined order is not known.
        IAllocator* pAllocator = g_pAllocator;
        set_has_field4();
        if (!pAllocator)
            pAllocator = g_pAllocator = new (&g_DefaultAllocator) DefaultAllocator;
        void* pMemory = pAllocator->Allocate(sizeof(Field4_14128DAA0), 0x10);
        value_.pField4 = pMemory ? new (pMemory) Field4_14128DAA0 : nullptr;
    }
    return value_.pField4;
}
