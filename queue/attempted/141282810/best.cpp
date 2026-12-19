// The length-delimited size of a protobuf-lite message: its ByteSize (an optional uint64 field and two optional uint32
// fields, plus any unknown fields), cached in the message, plus the varint size of that length.
struct Unknown_14074CA20{char prefix[8];unsigned long long count;};
int Size(Unknown_14074CA20**); // 0x0000000140A6CFB0
unsigned VarintSize64(unsigned long long); // 0x0000000140A6BCC0

struct Message_141282810
{
    void* vptr;                             // 0x00
    Unknown_14074CA20* unknown;             // 0x08
    unsigned flags;                         // 0x10
    unsigned cached;                        // 0x14
    unsigned long long field1;              // 0x18
    unsigned field2;                        // 0x20
    unsigned field3;                        // 0x24
};

inline unsigned Varint(unsigned n){if(n<0x80)return 1;if(n<0x4000)return 2;if(n<0x200000)return 3;return n<0x10000000?4:5;}

inline unsigned ByteSize_141282810(Message_141282810* self)
{
    unsigned total = 0;
    unsigned flags = self->flags;
    if (static_cast<unsigned char>(flags))
    {
        if (flags & 1)
            total = 1 + VarintSize64(self->field1);
        if (static_cast<unsigned char>(flags >> 1) & 1)
            total += 1 + Varint(self->field2);
        if (static_cast<unsigned char>(flags >> 2) & 1)
            total += 1 + Varint(self->field3);
    }
    if (self->unknown && self->unknown->count)
        total += Size(&self->unknown);
    self->cached = total;
    return total;
}

// 0x0000000141282810
unsigned sub_0000000141282810(Message_141282810* self)
{
    unsigned size = ByteSize_141282810(self);
    return size + Varint(size);
}
