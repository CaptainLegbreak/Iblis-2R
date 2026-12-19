struct Unknown_14074CA20
{
    char prefix[8];
    unsigned long long count;
};
int Size(Unknown_14074CA20**);   // 0x0000000140A6CFB0

inline unsigned Varint(unsigned n)
{
    if (n < 0x80)
        return 1;
    if (n < 0x4000)
        return 2;
    if (n < 0x200000)
        return 3;
    return n < 0x10000000 ? 4 : 5;
}

// A message with a fixed 32-bit field (bit 0) and a varint field (bit 1).
struct Message_14127A430
{
    void* vptr;                             // 0x00
    Unknown_14074CA20* unknown;             // 0x08
    unsigned flags;                         // 0x10
    unsigned cached;                        // 0x14
    unsigned fixed;                         // 0x18
    unsigned number;                        // 0x1C
};

// Computes and caches the message size, then returns it with its length prefix.
// 0x000000014127A430
unsigned sub_000000014127A430(Message_14127A430* self)
{
    unsigned total = 0;
    unsigned flags = self->flags;
    if (static_cast<unsigned char>(flags))
    {
        total = (flags & 1) ? 5 : 0;
        if (static_cast<unsigned char>(flags >> 1) & 1)
            total += 1 + Varint(self->number);
    }
    if (self->unknown && self->unknown->count)
        total += Size(&self->unknown);
    self->cached = total;
    return Varint(total) + total;
}
