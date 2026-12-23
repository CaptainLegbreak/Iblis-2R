// A protobuf oneof's mutable accessor, as protoc writes it: when another field of the oneof is set it is cleared
// first (every field is a message, so each case deletes it), then a new message is made for field 1.
#include "D2R/Allocator.h"

// The messages a oneof field can hold: deleted through their virtual destructor.
struct Message_14128D160
{
    virtual ~Message_14128D160();
};

extern const char g_00000001417EF0F0[];   // 0x00000001417EF0F0

// The message held by field 1, built empty.
struct Field1_14128D160
{
    const void* pVtbl;                  // 0x00
    void* pUnknownFields;               // 0x08
    unsigned int dwHasBits;             // 0x10
    int nCachedSize;                    // 0x14
    void* pFirst;                       // 0x18
    struct List
    {
        void* pData;                    // 0x00
        int nUsed;                      // 0x08
        int nTotal;                     // 0x0C

        List() : pData(nullptr), nUsed(0), nTotal(0) {}
    } tList;                            // 0x20

    Field1_14128D160() : pVtbl(g_00000001417EF0F0), pUnknownFields(nullptr)
    {
        dwHasBits = 0;
        nCachedSize = 0;
        pFirst = nullptr;
    }
};

struct Owner_14128D160
{
    char unk00[0x18];
    union ValueUnion
    {
        Field1_14128D160* pField1;
        Message_14128D160* pField2;
        Message_14128D160* pField3;
        Message_14128D160* pField4;
        Message_14128D160* pField5;
        Message_14128D160* pField6;
        Message_14128D160* pField7;
        Message_14128D160* pField8;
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
    bool has_field1() const { return value_case() == kField1; }
    void set_has_field1() { _oneof_case_[0] = kField1; }

    void clear_value()
    {
        switch (value_case())
        {
        case kField1:
            delete (Message_14128D160*)value_.pField1;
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
            delete value_.pField7;
            break;
        case kField8:
            delete value_.pField8;
            break;
        case VALUE_NOT_SET:
            break;
        }
    }

    Field1_14128D160* mutable_field1();
};

// 0x000000014128D160
Field1_14128D160* Owner_14128D160::mutable_field1()
{
    if (!has_field1())
    {
        clear_value();
        // non-original: the allocator is read before the case is stored, as the original does; the inlined order is not known.
        IAllocator* pAllocator = g_pAllocator;
        set_has_field1();
        if (!pAllocator)
            pAllocator = g_pAllocator = new (&g_DefaultAllocator) DefaultAllocator;
        void* pMemory = pAllocator->Allocate(sizeof(Field1_14128D160), 0x10);
        value_.pField1 = pMemory ? new (pMemory) Field1_14128D160 : nullptr;
    }
    return value_.pField1;
}
