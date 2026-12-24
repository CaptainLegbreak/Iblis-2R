// A protobuf oneof's mutable accessor, as protoc writes it: when another field of the oneof is set it is cleared
// first (every field is a message, so each case deletes it), then a new message is made for field 7.
#include "D2R/Allocator.h"

// The messages a oneof field can hold: deleted through their virtual destructor.
struct Message_141209230
{
    virtual ~Message_141209230();
};

extern const char g_0000000141701860[];   // 0x0000000141701860

// The message held by field 7, built empty.
struct Field7_141209230
{
    const void* pVtbl;                  // 0x00
    void* pUnknownFields;               // 0x08
    unsigned int dwHasBits;             // 0x10
    int nCachedSize;                    // 0x14
    bool bValue;                        // 0x18
    int nValue;                         // 0x1C

    Field7_141209230()
    {
        pVtbl = g_0000000141701860;
        pUnknownFields = nullptr;
        dwHasBits = 0;
        nCachedSize = 0;
        bValue = false;
        nValue = 0;
    }
};

struct Owner_141209230
{
    char unk00[0x28];
    union ValueUnion
    {
        Message_141209230* pField3;
        Message_141209230* pField4;
        Message_141209230* pField5;
        Message_141209230* pField6;
        Field7_141209230* pField7;
        Message_141209230* pField8;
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
    bool has_field7() const { return value_case() == kField7; }
    void set_has_field7() { _oneof_case_[0] = kField7; }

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
            delete value_.pField5;
            break;
        case kField6:
            delete value_.pField6;
            break;
        case kField7:
            delete (Message_141209230*)value_.pField7;
            break;
        case kField8:
            delete value_.pField8;
            break;
        case VALUE_NOT_SET:
            break;
        }
    }

    Field7_141209230* mutable_field7();
};

// 0x0000000141209230
Field7_141209230* Owner_141209230::mutable_field7()
{
    if (!has_field7())
    {
        clear_value();
        // non-original: the allocator is read before the case is stored, as the original does; the inlined order is not known.
        IAllocator* pAllocator = g_pAllocator;
        set_has_field7();
        if (!pAllocator)
            pAllocator = g_pAllocator = new (&g_DefaultAllocator) DefaultAllocator;
        void* pMemory = pAllocator->Allocate(sizeof(Field7_141209230), 0x10);
        value_.pField7 = pMemory ? new (pMemory) Field7_141209230 : nullptr;
    }
    return value_.pField7;
}
