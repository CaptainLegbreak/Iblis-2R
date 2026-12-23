// FreeType fixed-point matrix/offset scaling, with FT_MulFix inlined.
typedef long FT_Long;
typedef long long FT_Int64;

struct Src_1409D7D10
{
    char unk0x00[0x6a];
    short a;                                // 0x6a
    short b;                                // 0x6c
    short c;                                // 0x6e
    short d;                                // 0x70
};

struct Dst_1409D7D10
{
    int n0;                                 // 0x00
    int n4;                                 // 0x04
    int n8;                                 // 0x08
    int oC;                                 // 0x0C
    int o10;                                // 0x10
    int o14;                                // 0x14
    int o18;                                // 0x18
};

static inline FT_Long FT_MulFix(FT_Long a_, FT_Long b_)
{
    FT_Int64 ab = (FT_Int64)a_ * (FT_Int64)b_;
    return (FT_Long)((ab + 0x8000L - (ab < 0)) >> 16);
}

// 0x00000001409D7D10
void sub_00000001409D7D10(const Src_1409D7D10* p, Dst_1409D7D10* q)
{
    const int n = q->n8;
    q->oC = (FT_MulFix(p->a, n) + 0x3f) & ~0x3f;
    q->o10 = FT_MulFix(p->b, n) & ~0x3f;
    q->o14 = (FT_MulFix(p->c, n) + 0x20) & ~0x3f;
    q->o18 = (FT_MulFix(p->d, q->n4) + 0x20) & ~0x3f;
}
