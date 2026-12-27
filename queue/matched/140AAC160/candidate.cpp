// The Debug build's source for this function (Iblis-2R-Debug 0x14350D170) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

namespace dbg_14350C830 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct Object_14350C830;
struct Object_14350C830
{
    void* sub_000000014350C830();
    unsigned long long m_basedest;          // 0x00
    char _unk0x08[0x8];
    unsigned long long m_currdest;          // 0x10
};

__forceinline void* Object_14350C830::sub_000000014350C830()
{
    BC_ASSERT((m_currdest) >= (m_basedest));
    BC_ASSERT_TEXT((long long)(this->m_currdest - this->m_basedest) <= 0x7FFFFFFF, "((ptrdiff_t)((m_currdest)-(m_basedest))) <= 0x7FFFFFFF");
    return (void*)(this->m_currdest - this->m_basedest);
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_14350C8E0 {
struct CBitOutput;
struct CBitOutput
{
    char _unk0x00[0x8];
    int m_bytesleft;                        // 0x08
    char _unk0x0C[0x4];
    unsigned char* m_currdest;              // 0x10
    unsigned int m_rack;                    // 0x18
    unsigned int m_rackbits;                // 0x1C
};

static __forceinline void sub_000000014350C8E0(CBitOutput* pArg1)
{
    while (pArg1->m_rackbits != 0)
    {
        if (pArg1->m_bytesleft != 0)
        {
            *pArg1->m_currdest = (unsigned char)pArg1->m_rack;
            ++pArg1->m_currdest;
            --pArg1->m_bytesleft;
        }
        pArg1->m_rack >>= 8;
        pArg1->m_rackbits -= pArg1->m_rackbits > 8 ? 8 : pArg1->m_rackbits;
    }
}

}
namespace dbg_143515C90 {
struct CBitOutput;
struct CBitOutput
{
    char _unk0x00[0x8];
    int m_bytesleft;                        // 0x08
    char _unk0x0C[0x4];
    unsigned char* m_currdest;              // 0x10
    unsigned int m_rack;                    // 0x18
    unsigned int m_rackbits;                // 0x1C
};

static __forceinline int sub_0000000143515C90(CBitOutput* pArg1, int nArg2, int nArg3)
{
    pArg1->m_rack |= nArg2 << pArg1->m_rackbits;
    pArg1->m_rackbits += nArg3;
    while (pArg1->m_rackbits >= 8)
    {
        if (pArg1->m_bytesleft == 0)
            return 0;
        *pArg1->m_currdest = (unsigned char)pArg1->m_rack;
        ++pArg1->m_currdest;
        --pArg1->m_bytesleft;
        pArg1->m_rack >>= 8;
        pArg1->m_rackbits -= 8;
    }
    return 1;
}

}
namespace dbg_143515100 {
struct HUFFNODE;
struct Object_143515100_1;
struct Object_143515100_1
{
    char _unk0x00[0x50B8];
    HUFFNODE* ap50B8[1];                    // 0x50B8
};
struct HUFFNODE
{
    char _unk0x00[0x18];
    HUFFNODE* parent;                       // 0x18
    HUFFNODE* child;                        // 0x20
};

static __forceinline int sub_0000000143515C90(void* a0, int a1, int a2) { return dbg_143515C90::sub_0000000143515C90((dbg_143515C90::CBitOutput*)a0, a1, a2); }

namespace CHuffmanEncoder { int EncodeSymbol(Object_143515100_1* pArg1, void* output, int symbol); }

static __forceinline int CHuffmanEncoder::EncodeSymbol(Object_143515100_1* pArg1, void* output, int symbol)
{
    int encoding = 0;
    int encodingbits = 0;
    HUFFNODE* parent;
    for (HUFFNODE* currnode = pArg1->ap50B8[symbol]; parent = currnode->parent; currnode = parent)
    {
        encoding <<= 1;
        encoding |= parent->child != currnode ? 1 : 0;
        ++encodingbits;
    }
    return sub_0000000143515C90(output, encoding, encodingbits);
}

}
struct Object_14350C9A0_1;
struct Object_143515100_1;
struct HUFFNODE;
struct Object_1435154C0_1;
struct CBitOutput;
struct Object_143515100_1
{
    int n00;                                // 0x00
    char _unk0x04[0x50B4];
    HUFFNODE* ap50B8[1];                    // 0x50B8
};

static __forceinline int sub_000000014350C830(void* a0) { return (int)(unsigned long long)((dbg_14350C830::Object_14350C830*)a0)->sub_000000014350C830(); }
static __forceinline void sub_000000014350C8E0(void* a0) { dbg_14350C8E0::sub_000000014350C8E0((dbg_14350C8E0::CBitOutput*)a0); }
namespace CHuffman {
void sub_0000000140AAB560(Object_14350C9A0_1*, int);   // 0x0000000140AAB560
}
namespace CHuffman {
void sub_0000000140AAB690(void*, unsigned char);   // 0x0000000140AAB690
}
namespace CHuffmanEncoder {
static __forceinline int EncodeSymbol(Object_143515100_1* a0, void* a1, int a2) { return dbg_143515100::CHuffmanEncoder::EncodeSymbol((dbg_143515100::Object_143515100_1*)a0, (void*)a1, a2); }
}
namespace CHuffman {
void sub_0000000140AABAA0(Object_1435154C0_1*, HUFFNODE*);   // 0x0000000140AABAA0
}
static __forceinline int sub_0000000143515C90(CBitOutput* a0, int a1, int a2) { return dbg_143515C90::sub_0000000143515C90((dbg_143515C90::CBitOutput*)a0, a1, a2); }

namespace CHuffmanEncoder { int Compress(Object_143515100_1* pArg1, CBitOutput* output, unsigned char* pArg3, int sourcesize, unsigned char hint); }

// 0x0000000140AAC160
int CHuffmanEncoder::Compress(Object_143515100_1* pArg1, CBitOutput* output, unsigned char* pArg3, int sourcesize, unsigned char hint)
{
    CHuffman::sub_0000000140AAB690(pArg1, hint);
    pArg1->n00 = !hint ? 1 : 0;
    if (!sub_0000000143515C90(output, hint, 8))
        return -1;
    unsigned char* currsource = pArg3;
    while (sourcesize-- != 0)
    {
        int symbol = *currsource;
        ++currsource;
        if (!pArg1->ap50B8[symbol])
        {
            CHuffmanEncoder::EncodeSymbol(pArg1, output, 257);
            if (!sub_0000000143515C90(output, symbol, 8))
                return -1;
            CHuffman::sub_0000000140AAB560((Object_14350C9A0_1*)pArg1, symbol);
            if (pArg1->n00 == 0)
                CHuffman::sub_0000000140AABAA0((Object_1435154C0_1*)pArg1, pArg1->ap50B8[symbol]);
        }
        else
            CHuffmanEncoder::EncodeSymbol(pArg1, output, symbol);
        if (pArg1->n00 != 0)
            CHuffman::sub_0000000140AABAA0((Object_1435154C0_1*)pArg1, pArg1->ap50B8[symbol]);
    }
    CHuffmanEncoder::EncodeSymbol(pArg1, output, 256);
    sub_000000014350C8E0(output);
    return sub_000000014350C830(output);
}
