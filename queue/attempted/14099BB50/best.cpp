// The Debug build's source for this function (Iblis-2R-Debug 0x143222A20) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

// FT_MulDiv, from FreeType 2.9.1 (src/raster/ftmisc.h), so that the compiler knows which registers it leaves alone.
// Copyright 2005-2018 by David Turner, Robert Wilhelm, and Werner Lemberg; FreeType project license.
#define FT_BEGIN_STMNT  do {
#define FT_END_STMNT    } while ( 0 )
#define FT_MOVE_SIGN( x, x_unsigned, s ) \
  FT_BEGIN_STMNT                         \
    if ( x < 0 )                         \
    {                                    \
      x_unsigned = 0U - (x_unsigned);    \
      s          = -s;                   \
    }                                    \
  FT_END_STMNT
#define NEG_LONG( a )                                \
          (FT_Long)( (FT_ULong)0 - (FT_ULong)(a) )

typedef unsigned __int64 FT_UInt64;
typedef signed int FT_Int;
typedef signed long FT_Long;
typedef unsigned long FT_ULong;

// 0x0000000140962BD0
__declspec(noinline) FT_Long sub_0000000140962BD0(FT_Long a_, FT_Long b_, FT_Long c_)
{
  FT_Int     s = 1;
  FT_UInt64  a, b, c, d;
  FT_Long    d_;

  a = (FT_UInt64)a_;
  b = (FT_UInt64)b_;
  c = (FT_UInt64)c_;

  FT_MOVE_SIGN( a_, a, s );
  FT_MOVE_SIGN( b_, b, s );
  FT_MOVE_SIGN( c_, c, s );

  d = c > 0 ? ( a * b + ( c >> 1 ) ) / c
            : 0x7FFFFFFFUL;

  d_ = (FT_Long)d;

  return s < 0 ? NEG_LONG( d_ ) : d_;
}


namespace dbg_143222350 {
typedef int (*Fn_143222350)(void*, int, int);
struct Object_143222350;
struct Object_143222350_1;
struct Object_143222350_2;
struct Object_143222350_3;
struct Object_143222350_3
{
    int n00;                                // 0x00
    int n04;                                // 0x04
};
struct Object_143222350_2
{
    int n00;                                // 0x00
    int n04;                                // 0x04
};
struct Object_143222350
{
    void* _unk0x00[1];
    int _unk0x08;
    unsigned short n0C;                     // 0x0C
    short _unk0x0E;
    Object_143222350_3* p10;                // 0x10
    Object_143222350_2* p18;                // 0x18
    void* _unk0x20[4];
};
struct Object_143222350_1
{
    char _unk0x00[0x18];
    int n18;                                // 0x18
    char _unk0x1C[0x1C];
    Object_143222350 t38;                   // 0x38
    Object_143222350 t78;                   // 0x78
    char _unk0xB8[0x10A];
    unsigned short n1C2;                    // 0x1C2
    unsigned short n1C4;                    // 0x1C4
    char _unk0x1C6[0x8];
    short n1CE;                             // 0x1CE
    short n1D0;                             // 0x1D0
    char _unk0x1D2[0x46];
    unsigned char n218;                     // 0x218
    char _unk0x219[0xFC];
    unsigned char n315;                     // 0x315
    char _unk0x316[0x2];
    int n318;                               // 0x318
    char _unk0x31C[0xC];
    Fn_143222350 p328;                      // 0x328
};

static __forceinline int Call_sub_0000000140962BD0(int a0, int a1, int a2) { return (int)sub_0000000140962BD0((signed long)a0, (signed long)a1, (signed long)a2); }

static __forceinline bool sub_0000000143222350(Object_143222350_1* pArg1, int* pArg2, int* pArg3, Object_143222350* pArg4, unsigned short* pArg5)
{
    Object_143222350 tLocal1;
    unsigned short nLocal2;
    if (pArg1->n218 & 1)
    {
        tLocal1 = pArg1->t38;
        nLocal2 = pArg1->n1C2;
    }
    else
    {
        tLocal1 = pArg1->t78;
        nLocal2 = pArg1->n1C4;
    }
    if ((unsigned int)nLocal2 >= tLocal1.n0C)
    {
        if (pArg1->n315)
            pArg1->n18 = 134;
        *pArg5 = 0;
        return true;
    }
    *pArg4 = tLocal1;
    *pArg5 = nLocal2;
    int nLocal3 = pArg1->p328(pArg1, tLocal1.p18[(unsigned long long)(unsigned int)nLocal2].n00 - tLocal1.p10[(unsigned long long)(unsigned int)nLocal2].n00, tLocal1.p18[(unsigned long long)(unsigned int)nLocal2].n04 - tLocal1.p10[(unsigned long long)(unsigned int)nLocal2].n04);
    *pArg2 = Call_sub_0000000140962BD0(nLocal3, pArg1->n1CE, pArg1->n318);
    *pArg3 = Call_sub_0000000140962BD0(nLocal3, pArg1->n1D0, pArg1->n318);
    return false;
}

}
namespace dbg_143222520 {
struct Object_143222520;
struct Object_143222520_1;
struct Object_143222520_2;
struct Object_143222520_3;
struct Object_143222520_3
{
    int n00;                                // 0x00
    int n04;                                // 0x04
};
struct Object_143222520_2
{
    char _unk0x00[0x78];
    int n78;                                // 0x78
};
struct Object_143222520_1
{
    char _unk0x00[0x90];
    Object_143222520_2* p90;                // 0x90
};
struct Object_143222520
{
    Object_143222520_1* p00;                // 0x00
    char _unk0x08[0xC8];
    Object_143222520_3* pD0;                // 0xD0
    char _unk0xD8[0x8];
    unsigned char* pE0;                     // 0xE0
    char _unk0xE8[0xE6];
    short n1CE;                             // 0x1CE
    short n1D0;                             // 0x1D0
    char _unk0x1D2[0x1A1];
    unsigned char n373;                     // 0x373
    unsigned char n374;                     // 0x374
    unsigned char n375;                     // 0x375
};

static __forceinline void sub_0000000143222520(Object_143222520* pArg1, unsigned short nArg2, int nArg3, int nArg4, unsigned char nArg5)
{
    if (pArg1->n1CE)
    {
        if (pArg1->p00->p90->n78 != 40 || !pArg1->n373)
            pArg1->pD0[(unsigned long long)(unsigned int)nArg2].n00 += nArg3;
        if (nArg5)
            pArg1->pE0[(unsigned long long)(unsigned int)nArg2] |= 8;
    }
    if (pArg1->n1D0)
    {
        if (pArg1->p00->p90->n78 != 40 || !pArg1->n373 || !pArg1->n374 || !pArg1->n375)
            pArg1->pD0[(unsigned long long)(unsigned int)nArg2].n04 += nArg4;
        if (nArg5)
            pArg1->pE0[(unsigned long long)(unsigned int)nArg2] |= 16;
    }
}

}
struct Object_143222A20;
struct Object_143222A20_1;
struct Object_143222A20_1
{
    void* _unk0x00[3];
    void* p18;                              // 0x18
    void* _unk0x20[4];
};
struct Object_143222A20
{
    char _unk0x00[0x18];
    int n18;                                // 0x18
    char _unk0x1C[0xA8];
    unsigned short nC4;                     // 0xC4
    short nC6;                              // 0xC6
    char _unk0xC8[0x8];
    void* pD0;                              // 0xD0
    char _unk0xD8[0x10];
    unsigned short* pE8;                    // 0xE8
    char _unk0xF0[0x110];
    unsigned short n200;                    // 0x200
    char _unk0x202[0x113];
    unsigned char n315;                     // 0x315
};

static __forceinline bool sub_0000000143222350(void* a0, void* a1, void* a2, void* a3, void* a4) { return dbg_143222350::sub_0000000143222350((dbg_143222350::Object_143222350_1*)a0, (int*)a1, (int*)a2, (dbg_143222350::Object_143222350*)a3, (unsigned short*)a4); }
static __forceinline void sub_0000000143222520(void* a0, unsigned short a1, int a2, int a3, unsigned char a4) { dbg_143222520::sub_0000000143222520((dbg_143222520::Object_143222520*)a0, (unsigned short)a1, a2, a3, (unsigned char)a4); }

// 0x000000014099BB50
void sub_000000014099BB50(Object_143222A20* pArg1, unsigned int* pArg2)
{
    if (pArg2[0] >= 2)
    {
        if (pArg1->n315)
            pArg1->n18 = 134;
        return;
    }
    Object_143222A20_1 tLocal1;
    int nLocal2;
    int nLocal3;
    unsigned short nLocal4;
    if (sub_0000000143222350(pArg1, &nLocal2, &nLocal3, &tLocal1, &nLocal4))
        return;
    unsigned short nLocal5;
    if (!pArg1->n200)
        nLocal5 = pArg1->nC4;
    else if (pArg1->n200 == 1 && pArg1->nC6 > 0)
        nLocal5 = (unsigned short)(pArg1->pE8[pArg1->nC6 - 1] + 1);
    else
        nLocal5 = 0;
    for (unsigned short nLocal6 = 0; nLocal6 < nLocal5; ++nLocal6)
    {
        if (tLocal1.p18 != pArg1->pD0 || nLocal4 != nLocal6)
            sub_0000000143222520(pArg1, nLocal6, nLocal2, nLocal3, 0);
    }
}
