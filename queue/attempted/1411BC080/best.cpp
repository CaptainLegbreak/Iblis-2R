struct sub_00000001411BC080_Sub;
struct sub_00000001411BC080_Metadata
{
    struct Container
    {
        void* p00;
        void* pUnknown;                              // +0x08
    }* pContainer;                                   // +0x00
};

struct sub_00000001411BC080_Msg
{
    const void* pVtbl;                               // +0x00
    sub_00000001411BC080_Metadata metadata;          // +0x08
    unsigned int nHasBits;                           // +0x10
    int nCachedSize;                                 // +0x14
    sub_00000001411BC080_Sub* pSub;                  // +0x18
};

extern sub_00000001411BC080_Msg* g_0000000141E0FB18;   // 0x0000000141E0FB18
int sub_000000014118E1C0(sub_00000001411BC080_Sub* pSub);   // 0x000000014118E1C0
int sub_0000000140A6CFB0(sub_00000001411BC080_Metadata* pMetadata);   // 0x0000000140A6CFB0

// Message byte size: one tag byte plus the sub-message's size when the first field is set (falling back to the
// default instance's), two bytes for the second field, plus any unknown fields. Caches and returns the total.
// 0x00000001411BC080
int sub_00000001411BC080(sub_00000001411BC080_Msg* m)
{
    int nTotal = 0;
    if (m->nHasBits & 0xFF)
    {
        if (m->nHasBits & 1)
            nTotal = sub_000000014118E1C0(m->pSub ? m->pSub : g_0000000141E0FB18->pSub) + 1;
        if ((m->nHasBits >> 1) & 1)
            nTotal += 2;
    }
    if (m->metadata.pContainer && m->metadata.pContainer->pUnknown)
        nTotal += sub_0000000140A6CFB0(&m->metadata);
    m->nCachedSize = nTotal;
    return nTotal;
}
