// _iup_worker_interpolate from the published source of FreeType 2.9.1 (src/truetype/ttinterp.c, src/base/ftcalc.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 1996-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

#define BOUNDS( x, n )   ( (FT_UInt)(x)  >= (FT_UInt)(n)  )
#define SUB_LONG( a, b )                             \
          (FT_Long)( (FT_ULong)(a) - (FT_ULong)(b) )
#define ADD_LONG( a, b )                             \
          (FT_Long)( (FT_ULong)(a) + (FT_ULong)(b) )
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

typedef __int64 FT_Int64;
typedef unsigned __int64 FT_UInt64;
typedef signed long FT_Pos;
typedef struct FT_Vector_
{
  FT_Pos x;                     /* 0x000 */
  unsigned char  unk0x004[0x4]; /* 0x004 */
} FT_Vector;
typedef unsigned char FT_Bool;
typedef signed int FT_Int;
typedef unsigned int FT_UInt;
typedef signed long FT_Long;
typedef unsigned long FT_ULong;
typedef signed long FT_F26Dot6;
typedef signed long FT_Fixed;
typedef struct IUP_WorkerRec_
{
  FT_Vector* orgs;              /* 0x000 */
  FT_Vector* curs;              /* 0x008 */
  FT_Vector* orus;              /* 0x010 */
  FT_UInt max_points;           /* 0x018 */
  unsigned char  unk0x01C[0x4]; /* 0x01C */
} IUP_WorkerRec, *IUP_Worker;

static __forceinline FT_Long FT_DivFix(FT_Long a_, FT_Long b_)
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

static __forceinline FT_Long FT_MulFix(FT_Long a_, FT_Long b_)
{

  FT_Int64  ab = (FT_Int64)a_ * (FT_Int64)b_;

  /* this requires arithmetic right shift of signed numbers */
  return (FT_Long)( ( ab + 0x8000L - ( ab < 0 ) ) >> 16 );

}

// `__restrict` on `worker` is not in FreeType's source; it says what link-time code generation knew. Proof that nothing else here overlaps
// it: the function has three calls, 0x14099D2B0, 0x14099D2DA and 0x14099D2FC, all in 0x14099D130 (Ins_IUP), and its address is taken
// nowhere in the image. Each passes the address of the caller's own local record V ([rsp+30h]), which goes to nothing else. The points
// that are read and written through it (orgs, curs, orus) are the glyph zone's arrays, never the record on the stack.
// 0x000000014099CEF0
void sub_000000014099CEF0(IUP_Worker __restrict worker, FT_UInt p1, FT_UInt p2, FT_UInt ref1, FT_UInt ref2)
{
  FT_UInt     i;
  FT_F26Dot6  orus1, orus2, org1, org2, cur1, cur2, delta1, delta2;

  if ( p1 > p2 )
    return;

  if ( BOUNDS( ref1, worker->max_points ) ||
       BOUNDS( ref2, worker->max_points ) )
    return;

  orus1 = worker->orus[ref1].x;
  orus2 = worker->orus[ref2].x;

  if ( orus1 > orus2 )
  {
    FT_F26Dot6  tmp_o;
    FT_UInt     tmp_r;

    tmp_o = orus1;
    orus1 = orus2;
    orus2 = tmp_o;

    tmp_r = ref1;
    ref1  = ref2;
    ref2  = tmp_r;
  }

  org1   = worker->orgs[ref1].x;
  org2   = worker->orgs[ref2].x;
  cur1   = worker->curs[ref1].x;
  cur2   = worker->curs[ref2].x;
  delta1 = SUB_LONG( cur1, org1 );
  delta2 = SUB_LONG( cur2, org2 );

  if ( cur1 == cur2 || orus1 == orus2 )
  {

    /* trivial snap or shift of untouched points */
    for ( i = p1; i <= p2; i++ )
    {
      FT_F26Dot6  x = worker->orgs[i].x;

      if ( x <= org1 )
        x = ADD_LONG( x, delta1 );

      else if ( x >= org2 )
        x = ADD_LONG( x, delta2 );

      else
        x = cur1;

      worker->curs[i].x = x;
    }
  }
  else
  {
    FT_Fixed  scale       = 0;
    FT_Bool   scale_valid = 0;

    /* interpolation */
    for ( i = p1; i <= p2; i++ )
    {
      FT_F26Dot6  x = worker->orgs[i].x;

      if ( x <= org1 )
        x = ADD_LONG( x, delta1 );

      else if ( x >= org2 )
        x = ADD_LONG( x, delta2 );

      else
      {
        if ( !scale_valid )
        {
          scale_valid = 1;
          scale       = FT_DivFix( SUB_LONG( cur2, cur1 ),
                                   SUB_LONG( orus2, orus1 ) );
        }

        x = ADD_LONG( cur1,
                      FT_MulFix( SUB_LONG( worker->orus[i].x, orus1 ),
                                 scale ) );
      }
      worker->curs[i].x = x;
    }
  }
}
