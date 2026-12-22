inline unsigned Varint_00000001413C3940(unsigned n)
{
    if (n < 0x80)
        return 1;
    if (n < 0x4000)
        return 2;
    if (n < 0x200000)
        return 3;
    return n < 0x10000000 ? 4 : 5;
}

struct Text_00000001413C3940
{
    char prefix[8];
    unsigned nSize;                     // 0x08
};

struct Message_00000001413C3940
{
    void* pVtbl;                        // 0x00
    char pad08[0x8];
    int nUnknownSize;                   // 0x10
    char pad14[0x1C];
    unsigned nHasBits;                  // 0x30
    int nCachedSize;                    // 0x34
    Text_00000001413C3940* pName;       // 0x38
    void** ppItems;                     // 0x40
    int nItems;                         // 0x48
};

int sub_00000001413C4940(void* pItem);   // 0x00000001413C4940

// 0x00000001413C3940
int sub_00000001413C3940(Message_00000001413C3940* self)
{
    int total = 0;
    unsigned flags = self->nHasBits;
    if (((flags & 0xFFu) != 0) & ((flags & 1u) != 0))
    {
        unsigned n = self->pName->nSize;
        total = n + 1 + Varint_00000001413C3940(n);
    }
    total += self->nItems;
    for (int i = 0; i < self->nItems; ++i)
        total += sub_00000001413C4940(self->ppItems[i]);
    total += self->nUnknownSize;
    self->nCachedSize = total;
    return total;
}
