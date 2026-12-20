// Full-runtime message size: field 1 (a string: tag, length varint and bytes) and field 2 (a 32-bit varint) when
// present, plus the unknown fields; caches the total.
struct Unknown_14074CA20
{
    char prefix[8];
    unsigned long long count;               // 0x08
};
int Size(Unknown_14074CA20** ppUnknown);   // 0x0000000140A6CFB0

struct Text_14118A9B0
{
    char prefix[8];
    unsigned size;                          // 0x08
};

struct Message_14118A9B0
{
    void* vptr;                             // 0x00
    Unknown_14074CA20* unknown;             // 0x08
    unsigned flags;                         // 0x10
    unsigned cached;                        // 0x14
    Text_14118A9B0* text;                   // 0x18
    unsigned number;                        // 0x20
};

inline unsigned Varint_14118A9B0(unsigned n)
{
    if (n < 0x80)
        return 1;
    if (n < 0x4000)
        return 2;
    if (n < 0x200000)
        return 3;
    return n < 0x10000000 ? 4 : 5;
}

// 0x000000014118A9B0
unsigned sub_000000014118A9B0(Message_14118A9B0* self)
{
    unsigned total = 0;
    unsigned flags = self->flags;
    if (static_cast<unsigned char>(flags))
    {
        if (flags & 1)
        {
            unsigned n = self->text->size;
            total = n + 1 + Varint_14118A9B0(n);
        }
        if (static_cast<unsigned char>(flags >> 1) & 1)
            total += 1 + Varint_14118A9B0(self->number);
    }
    if (self->unknown && self->unknown->count)
        total += Size(&self->unknown);
    self->cached = total;
    return total;
}
