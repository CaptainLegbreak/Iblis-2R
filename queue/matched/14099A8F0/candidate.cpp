typedef long FT_Long;
typedef unsigned long FT_ULong;
typedef int FT_Int;
typedef unsigned long long FT_UInt64;

#define FT_MOVE_SIGN( x_, x, s ) \
  do { if ( x_ < 0 ) { x = 0 - x; s = -s; } } while ( 0 )
#define NEG_LONG( a ) (FT_Long)( (FT_ULong)0 - (FT_ULong)(a) )

// FreeType's FT_DivFix, inlined into the caller in the original.
inline FT_Long FT_DivFix_14099A8F0( FT_Long a_, FT_Long b_ )
{
    FT_Int     s = 1;
    FT_UInt64  a, b, q;
    FT_Long    q_;

    a = (FT_UInt64)a_;
    b = (FT_UInt64)b_;

    FT_MOVE_SIGN( a_, a, s );
    FT_MOVE_SIGN( b_, b, s );

    q = b > 0 ? ( ( a << 16 ) + ( b >> 1 ) ) / b
              : 0x7FFFFFFFUL;

    q_ = (FT_Long)q;

    return s < 0 ? NEG_LONG( q_ ) : q_;
}

struct Owner_14099A8F0
{
    char _unk000[0x228];
    FT_Long* pValues;           // 0x228
};

struct Object_14099A840;
struct TT_ExecContextRec_14099A6F0;
long sub_000000014099A6F0(TT_ExecContextRec_14099A6F0* pObject);   // 0x000000014099A6F0

// 0x000000014099A8F0
void sub_000000014099A8F0(Owner_14099A8F0* pThis, unsigned int nIndex, FT_Long nDelta)
{
    FT_Long nScale = ((int)sub_000000014099A6F0((TT_ExecContextRec_14099A6F0*)(reinterpret_cast<Object_14099A840*>(pThis))));
    pThis->pValues[nIndex] = FT_DivFix_14099A8F0(nDelta, nScale);
}
