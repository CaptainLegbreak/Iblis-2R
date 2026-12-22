// A protobuf oneof's mutable accessor, as protoc writes it: when another field of the oneof is set it is cleared
// first (every field is a message, so each case deletes it), then a new message is made for field 3.
#include "D2R/Allocator.h"

// The messages a oneof field can hold: deleted through their virtual destructor.
struct Message_14128D9B0
{
    virtual ~Message_14128D9B0();
};

extern const char g_00000001417EF0F0[];   // 0x00000001417EF0F0

// The message held by field 3: its vtable, the unknown fields, a repeated field, the has-bits and cached size.
struct Field3_14128D9B0
{
    const void* pVtbl;                  // 0x00
    void* pUnknownFields;               // 0x08
    void* pArena;                       // 0x10
    long long nCount;                   // 0x18
    void* pElements;                    // 0x20
    unsigned long long qwHasBits;       // 0x28  the has-bits, then the cached size

    Field3_14128D9B0()
    {
        pVtbl = g_00000001417EF0F0;
        pUnknownFields = nullptr;
        pElements = nullptr;
        qwHasBits = 0;
        pArena = nullptr;
        nCount = 0;
    }
};

struct Owner_14128D9B0
{
    char unk00[0x28];
    union ValueUnion
    {
        Field3_14128D9B0* pField3;
        Message_14128D9B0* pField4;
        Message_14128D9B0* pField5;
        Message_14128D9B0* pField6;
        Message_14128D9B0* pField7;
        Message_14128D9B0* pField8;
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
    bool has_field3() const { return value_case() == kField3; }
    void set_has_field3() { _oneof_case_[0] = kField3; }

    void clear_value()
    {
        switch (value_case())
        {
        case kField3:
            delete (Message_14128D9B0*)value_.pField3;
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
            delete value_.pField7;
            break;
        case kField8:
            delete value_.pField8;
            break;
        case VALUE_NOT_SET:
            break;
        }
    }

    Field3_14128D9B0* mutable_field3();
};

// 0x000000014128D9B0
Field3_14128D9B0* Owner_14128D9B0::mutable_field3()
{
    if (!has_field3())
    {
        clear_value();
        // non-original: the allocator is read before the case is stored, as the original does; the inlined order is not known.
        IAllocator* pAllocator = g_pAllocator;
        set_has_field3();
        if (!pAllocator)
            pAllocator = g_pAllocator = new (&g_DefaultAllocator) DefaultAllocator;
        void* pMemory = pAllocator->Allocate(sizeof(Field3_14128D9B0), 0x10);
        value_.pField3 = pMemory ? new (pMemory) Field3_14128D9B0 : nullptr;
    }
    return value_.pField3;
}
