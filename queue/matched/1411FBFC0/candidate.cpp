// A compiler-made scalar deleting destructor of a protobuf message whose oneof holds a string (field 1) or a
// scalar: the string is deleted when set, then the unknown-field metadata, then the base message's vtable.
#include "D2R/Allocator.h"

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

void sub_0000000140A02FE0(void* p0);   // 0x0000000140A02FE0

// Blizzard's string as protobuf's string: the capacity is negative while the text is in the local buffer.
struct String_1411FBFC0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    long long nCapacity;            // 0x10
    char aBuffer[16];               // 0x18

    String_1411FBFC0();
    ~String_1411FBFC0()
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Metadata_1411FBFC0
{
    void* p;
    ~Metadata_1411FBFC0() { sub_0000000140A02FE0(this); }
};

struct Message_1411FBFC0
{
    Message_1411FBFC0();
    virtual ~Message_1411FBFC0() {}
};

class Value_1411FBFC0 : public Message_1411FBFC0
{
public:
    enum ValueCase
    {
        kField1 = 1,
        kField2 = 2,
        VALUE_NOT_SET = 0,
    };

    Value_1411FBFC0();
    ~Value_1411FBFC0() override { SharedDtor(); }

    ValueCase value_case() const { return static_cast<ValueCase>(_oneof_case_[0]); }
    bool has_value() const { return value_case() != VALUE_NOT_SET; }

    void clear_value()
    {
        switch (value_case())
        {
        case kField1:
            delete value_.field1_;
            break;
        case kField2:
            break;
        case VALUE_NOT_SET:
            break;
        }
        _oneof_case_[0] = VALUE_NOT_SET;
    }

    void SharedDtor()
    {
        if (has_value())
            clear_value();
    }

    Metadata_1411FBFC0 _internal_metadata_;     // 0x08
    unsigned int _has_bits_[1];                 // 0x10
    int _cached_size_;                          // 0x14
    union ValueUnion
    {
        String_1411FBFC0* field1_;
        unsigned int field2_;
    } value_;                                   // 0x18
    unsigned int _oneof_case_[1];               // 0x20
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Value_1411FBFC0::Value_1411FBFC0() {}

// 0x00000001411FBFC0 thunk vdtor:Value_1411FBFC0
