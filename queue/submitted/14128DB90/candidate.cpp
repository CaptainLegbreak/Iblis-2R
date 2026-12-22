// A protobuf oneof's mutable accessor, as protoc writes it: when another field of the oneof is set it is cleared
// first (every field is a message, so each case deletes it), then a new message is made for field 5.
#include "D2R/Allocator.h"

// The messages a oneof field can hold: deleted through their virtual destructor.
struct Message_14128DB90
{
    virtual ~Message_14128DB90();
};

extern const char g_00000001417EEE90[];   // 0x00000001417EEE90

// The message held by field 5: its vtable, the unknown fields, a repeated field, the has-bits and cached size.
struct Field5_14128DB90
{
    const void* pVtbl;                  // 0x00
    void* pUnknownFields;               // 0x08
    void* pArena;                       // 0x10
    long long nCount;                   // 0x18
    void* pElements;                    // 0x20
    unsigned long long qwHasBits;       // 0x28  the has-bits, then the cached size

    Field5_14128DB90()
    {
        pVtbl = g_00000001417EEE90;
        pUnknownFields = nullptr;
        pElements = nullptr;
        qwHasBits = 0;
        pArena = nullptr;
        nCount = 0;
    }
};

struct Owner_14128DB90
{
    char unk00[0x28];
    union ValueUnion
    {
        Message_14128DB90* pField3;
        Message_14128DB90* pField4;
        Field5_14128DB90* pField5;
        Message_14128DB90* pField6;
        Message_14128DB90* pField7;
        Message_14128DB90* pField8;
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
    bool has_field5() const { return value_case() == kField5; }
    void set_has_field5() { _oneof_case_[0] = kField5; }

    void clear_value()
    {
        switch (value_case())
        {
        case kField3:
            delete value_.pField3;
            break;
        case kField4:
            delete value_.pField4;
            break;
        case kField5:
            delete (Message_14128DB90*)value_.pField5;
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

    Field5_14128DB90* mutable_field5();
};

// 0x000000014128DB90
Field5_14128DB90* Owner_14128DB90::mutable_field5()
{
    if (!has_field5())
    {
        clear_value();
        // non-original: the allocator is read before the case is stored, as the original does; the inlined order is not known.
        IAllocator* pAllocator = g_pAllocator;
        set_has_field5();
        if (!pAllocator)
            pAllocator = g_pAllocator = new (&g_DefaultAllocator) DefaultAllocator;
        void* pMemory = pAllocator->Allocate(sizeof(Field5_14128DB90), 0x10);
        value_.pField5 = pMemory ? new (pMemory) Field5_14128DB90 : nullptr;
    }
    return value_.pField5;
}
