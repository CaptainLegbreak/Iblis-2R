
// 0x14099D130's body, in the unit because link-time code generation knew what it does with its arguments and registers
namespace callee_14099D130 {
// Ins_IUP from the published source of FreeType 2.9.1 (src/truetype/ttinterp.c, src/base/ftcalc.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 1996-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

#define FT_FACE( x )          ( (FT_Face)(x) )
#define FT_FACE_DRIVER( x )   FT_FACE( x )->driver
#define TT_INTERPRETER_VERSION_40  40
#define SUBPIXEL_HINTING_MINIMAL                                             \
          ( ((TT_Driver)FT_FACE_DRIVER( exc->face ))->interpreter_version == \
            TT_INTERPRETER_VERSION_40 )
#define TRUE   1
#define FT_CURVE_TAG_TOUCH_X       8
#define FT_CURVE_TAG_TOUCH_Y      16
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
typedef unsigned char FT_Byte;
typedef signed short FT_Short;
typedef unsigned short FT_UShort;
typedef signed int FT_Int;
typedef unsigned int FT_UInt;
typedef signed long FT_Long;
typedef unsigned long FT_ULong;
typedef signed long FT_F26Dot6;
typedef signed long FT_Fixed;
typedef struct FT_DriverRec_* FT_Driver;
typedef struct FT_FaceRec_* FT_Face;
typedef struct FT_FaceRec_
{
  unsigned char  unk0x000[0x90]; /* 0x000 */
  FT_Driver driver;              /* 0x090 */
  unsigned char  unk0x098[0x40]; /* 0x098 */
} FT_FaceRec;
typedef struct FT_DriverRec_  FT_DriverRec;
typedef struct TT_FaceRec_* TT_Face;
typedef struct TT_FaceRec_  TT_FaceRec;
typedef struct TT_GlyphZoneRec_
{
  unsigned char  unk0x000[0x8]; /* 0x000 */
  FT_UShort max_points;         /* 0x008 */
  unsigned char  unk0x00A[0x2]; /* 0x00A */
  FT_UShort n_points;           /* 0x00C */
  FT_Short n_contours;          /* 0x00E */
  FT_Vector* org;               /* 0x010 */
  FT_Vector* cur;               /* 0x018 */
  FT_Vector* orus;              /* 0x020 */
  FT_Byte* tags;                /* 0x028 */
  FT_UShort* contours;          /* 0x030 */
  FT_UShort first_point;        /* 0x038 */
  unsigned char  unk0x03A[0x6]; /* 0x03A */
} TT_GlyphZoneRec, *TT_GlyphZone;
typedef struct TT_ExecContextRec_* TT_ExecContext;
typedef struct TT_DriverRec_* TT_Driver;
typedef struct TT_DriverRec_
{
  unsigned char  unk0x000[0x78]; /* 0x000 */
  FT_UInt interpreter_version;   /* 0x078 */
  unsigned char  unk0x07C[0x4];  /* 0x07C */
} TT_DriverRec;
typedef struct TT_ExecContextRec_
{
  TT_Face face;                                 /* 0x000 */
  unsigned char  unk0x008[0x30];                /* 0x008 */
  TT_GlyphZoneRec zp0, zp1, zp2, pts, twilight; /* 0x038 */
  unsigned char  unk0x178[0xA0];                /* 0x178 */
  FT_Byte opcode;                               /* 0x218 */
  unsigned char  unk0x219[0x15A];               /* 0x219 */
  FT_Bool backward_compatibility;               /* 0x373 */
  FT_Bool iupx_called;                          /* 0x374 */
  FT_Bool iupy_called;                          /* 0x375 */
  unsigned char  unk0x376[0x12];                /* 0x376 */
} TT_ExecContextRec;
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

// _iup_worker_interpolate
// `__restrict` on `worker` is not in FreeType's source; it says what link-time code generation knew. Proof that nothing else here overlaps
// it: the function has three calls, 0x14099D2B0, 0x14099D2DA and 0x14099D2FC, all in 0x14099D130 (Ins_IUP), and its address is taken
// nowhere in the image. Each passes the address of the caller's own local record V ([rsp+30h]), which goes to nothing else. The points
// that are read and written through it (orgs, curs, orus) are the glyph zone's arrays, never the record on the stack.
// 0x000000014099CEF0
static __declspec(noinline) void sub_000000014099CEF0(IUP_Worker __restrict worker, FT_UInt p1, FT_UInt p2, FT_UInt ref1, FT_UInt ref2)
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

static __forceinline void _iup_worker_shift(IUP_Worker worker, FT_UInt p1, FT_UInt p2, FT_UInt p)
{
  FT_UInt     i;
  FT_F26Dot6  dx;

  dx = SUB_LONG( worker->curs[p].x, worker->orgs[p].x );
  if ( dx != 0 )
  {
    for ( i = p1; i < p; i++ )
      worker->curs[i].x = ADD_LONG( worker->curs[i].x, dx );

    for ( i = p + 1; i <= p2; i++ )
      worker->curs[i].x = ADD_LONG( worker->curs[i].x, dx );
  }
}

// 0x000000014099D130
static __declspec(noinline) void sub_000000014099D130(TT_ExecContext exc)
{
  IUP_WorkerRec  V;
  FT_Byte        mask;

  FT_UInt   first_point;   /* first point of contour        */
  FT_UInt   end_point;     /* end point (last+1) of contour */

  FT_UInt   first_touched; /* first touched point in contour   */
  FT_UInt   cur_touched;   /* current touched point in contour */

  FT_UInt   point;         /* current point   */
  FT_Short  contour;       /* current contour */

  /* See `ttinterp.h' for details on backward compatibility mode.  */
  /* Allow IUP until it has been called on both axes.  Immediately */
  /* return on subsequent ones.                                    */
  if ( SUBPIXEL_HINTING_MINIMAL    &&
       exc->backward_compatibility )
  {
    if ( exc->iupx_called && exc->iupy_called )
      return;

    if ( exc->opcode & 1 )
      exc->iupx_called = TRUE;
    else
      exc->iupy_called = TRUE;
  }

  /* ignore empty outlines */
  if ( exc->pts.n_contours == 0 )
    return;

  if ( exc->opcode & 1 )
  {
    mask   = FT_CURVE_TAG_TOUCH_X;
    V.orgs = exc->pts.org;
    V.curs = exc->pts.cur;
    V.orus = exc->pts.orus;
  }
  else
  {
    mask   = FT_CURVE_TAG_TOUCH_Y;
    V.orgs = (FT_Vector*)( (FT_Pos*)exc->pts.org + 1 );
    V.curs = (FT_Vector*)( (FT_Pos*)exc->pts.cur + 1 );
    V.orus = (FT_Vector*)( (FT_Pos*)exc->pts.orus + 1 );
  }
  V.max_points = exc->pts.n_points;

  contour = 0;
  point   = 0;

  do
  {
    end_point   = exc->pts.contours[contour] - exc->pts.first_point;
    first_point = point;

    if ( BOUNDS( end_point, exc->pts.n_points ) )
      end_point = exc->pts.n_points - 1;

    while ( point <= end_point && ( exc->pts.tags[point] & mask ) == 0 )
      point++;

    if ( point <= end_point )
    {
      first_touched = point;
      cur_touched   = point;

      point++;

      while ( point <= end_point )
      {
        if ( ( exc->pts.tags[point] & mask ) != 0 )
        {
          sub_000000014099CEF0( &V,
                                   cur_touched + 1,
                                   point - 1,
                                   cur_touched,
                                   point );
          cur_touched = point;
        }

        point++;
      }

      if ( cur_touched == first_touched )
        _iup_worker_shift( &V, first_point, end_point, cur_touched );
      else
      {
        sub_000000014099CEF0( &V,
                                 (FT_UShort)( cur_touched + 1 ),
                                 end_point,
                                 cur_touched,
                                 first_touched );

        if ( first_touched > 0 )
          sub_000000014099CEF0( &V,
                                   first_point,
                                   first_touched - 1,
                                   cur_touched,
                                   first_touched );
      }
    }
    contour++;
  } while ( contour < exc->pts.n_contours );
}
}

// 0x14099C480's body, in the unit because link-time code generation knew what it does with its arguments and registers
namespace callee_14099C480 {
// Ins_MIRP from the published source of FreeType 2.9.1 (src/truetype/ttinterp.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 1996-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

#define ADD_LONG( a, b )                             \
          (FT_Long)( (FT_ULong)(a) + (FT_ULong)(b) )
#define BOUNDS( x, n )   ( (FT_UInt)(x)  >= (FT_UInt)(n)  )
#define BOUNDSL( x, n )  ( (FT_ULong)(x) >= (FT_ULong)(n) )
#define FT_ABS( a )     ( (a) < 0 ? -(a) : (a) )
#define SUB_LONG( a, b )                             \
          (FT_Long)( (FT_ULong)(a) - (FT_ULong)(b) )
#define DUALPROJ( v1, v2 )                                   \
          exc->func_dualproj( exc,                           \
                              SUB_LONG( (v1)->x, (v2)->x ),  \
                              SUB_LONG( (v1)->y, (v2)->y ) )
#define PROJECT( v1, v2 )                                   \
          exc->func_project( exc,                           \
                             SUB_LONG( (v1)->x, (v2)->x ),  \
                             SUB_LONG( (v1)->y, (v2)->y ) )
#define NEG_LONG( a )                                \
          (FT_Long)( (FT_ULong)0 - (FT_ULong)(a) )

enum
{
  FT_Err_Invalid_Reference = 0x86
};

typedef signed int FT_Int32;
typedef unsigned int FT_UInt32;
typedef signed long FT_Pos;
typedef struct FT_Vector_
{
  FT_Pos x; /* 0x000 */
  FT_Pos y; /* 0x004 */
} FT_Vector;
typedef unsigned char FT_Bool;
typedef unsigned char FT_Byte;
typedef unsigned short FT_UShort;
typedef signed int FT_Int;
typedef unsigned int FT_UInt;
typedef signed long FT_Long;
typedef unsigned long FT_ULong;
typedef signed short FT_F2Dot14;
typedef signed long FT_F26Dot6;
typedef int FT_Error;
typedef struct FT_UnitVector_
{
  FT_F2Dot14 x; /* 0x000 */
  FT_F2Dot14 y; /* 0x002 */
} FT_UnitVector;
typedef struct TT_GlyphZoneRec_
{
  unsigned char  unk0x000[0xC];  /* 0x000 */
  FT_UShort n_points;            /* 0x00C */
  unsigned char  unk0x00E[0x2];  /* 0x00E */
  FT_Vector* org;                /* 0x010 */
  FT_Vector* cur;                /* 0x018 */
  unsigned char  unk0x020[0x20]; /* 0x020 */
} TT_GlyphZoneRec, *TT_GlyphZone;
typedef struct TT_ExecContextRec_* TT_ExecContext;
typedef struct TT_GraphicsState_
{
  FT_UShort rp0;                  /* 0x000 */
  FT_UShort rp1;                  /* 0x002 */
  FT_UShort rp2;                  /* 0x004 */
  unsigned char  unk0x006[0x8];   /* 0x006 */
  FT_UnitVector freeVector;       /* 0x00E */
  unsigned char  unk0x012[0x6];   /* 0x012 */
  FT_F26Dot6 minimum_distance;    /* 0x018 */
  unsigned char  unk0x01C[0x4];   /* 0x01C */
  FT_Bool auto_flip;              /* 0x020 */
  unsigned char  unk0x021[0x3];   /* 0x021 */
  FT_F26Dot6 control_value_cutin; /* 0x024 */
  FT_F26Dot6 single_width_cutin;  /* 0x028 */
  FT_F26Dot6 single_width_value;  /* 0x02C */
  unsigned char  unk0x030[0xC];   /* 0x030 */
  FT_UShort gep0;                 /* 0x03C */
  FT_UShort gep1;                 /* 0x03E */
  unsigned char  unk0x040[0x4];   /* 0x040 */
} TT_GraphicsState;
typedef struct TT_Size_Metrics_
{
  unsigned char  unk0x000[0x14]; /* 0x000 */
  FT_F26Dot6 compensations[4];   /* 0x014 */
  unsigned char  unk0x024[0x4];  /* 0x024 */
} TT_Size_Metrics;
typedef FT_F26Dot6 (*TT_Round_Func)( TT_ExecContext exc, FT_F26Dot6 distance, FT_F26Dot6 compensation );
typedef void (*TT_Move_Func)( TT_ExecContext exc, TT_GlyphZone zone, FT_UShort point, FT_F26Dot6 distance );
typedef FT_F26Dot6 (*TT_Project_Func)( TT_ExecContext exc, FT_Pos dx, FT_Pos dy );
typedef FT_F26Dot6 (*TT_Get_CVT_Func)( TT_ExecContext exc, FT_ULong idx );
typedef struct TT_ExecContextRec_
{
  unsigned char  unk0x000[0x18];                   /* 0x000 */
  FT_Error error;                                  /* 0x018 */
  unsigned char  unk0x01C[0x1C];                   /* 0x01C */
  TT_GlyphZoneRec zp0, zp1, zp2, pts, twilight;    /* 0x038 */
  unsigned char  unk0x178[0x20];                   /* 0x178 */
  TT_Size_Metrics tt_metrics;                      /* 0x198 */
  TT_GraphicsState GS;                             /* 0x1C0 */
  unsigned char  unk0x204[0x14];                   /* 0x204 */
  FT_Byte opcode;                                  /* 0x218 */
  unsigned char  unk0x219[0xB];                    /* 0x219 */
  FT_ULong cvtSize;                                /* 0x224 */
  unsigned char  unk0x228[0xED];                   /* 0x228 */
  FT_Bool pedantic_hinting;                        /* 0x315 */
  unsigned char  unk0x316[0xA];                    /* 0x316 */
  TT_Round_Func func_round;                        /* 0x320 */
  TT_Project_Func func_project, func_dualproj, func_freeProj; /* 0x328 */
  TT_Move_Func func_move;                          /* 0x340 */
  unsigned char  unk0x348[0x10];                   /* 0x348 */
  TT_Get_CVT_Func func_read_cvt;                   /* 0x358 */
  unsigned char  unk0x360[0x28];                   /* 0x360 */
} TT_ExecContextRec;

static __forceinline FT_Int32 TT_MulFix14(FT_Int32 a, FT_Int b)
{
  FT_Int32   sign;
  FT_UInt32  ah, al, mid, lo, hi;

  sign = a ^ b;

  if ( a < 0 )
    a = -a;
  if ( b < 0 )
    b = -b;

  ah = (FT_UInt32)( ( a >> 16 ) & 0xFFFFU );
  al = (FT_UInt32)( a & 0xFFFFU );

  lo    = al * b;
  mid   = ah * b;
  hi    = mid >> 16;
  mid   = ( mid << 16 ) + ( 1 << 13 ); /* rounding */
  lo   += mid;
  if ( lo < mid )
    hi += 1;

  mid = ( lo >> 14 ) | ( hi << 18 );

  return sign >= 0 ? (FT_Int32)mid : -(FT_Int32)mid;
}

static __forceinline FT_F26Dot6 Round_None(TT_ExecContext exc, FT_F26Dot6 distance, FT_F26Dot6 compensation)
{
  FT_F26Dot6  val;

(void)exc;

  if ( distance >= 0 )
  {
    val = ADD_LONG( distance, compensation );
    if ( val < 0 )
      val = 0;
  }
  else
  {
    val = SUB_LONG( distance, compensation );
    if ( val > 0 )
      val = 0;
  }
  return val;
}

// 0x000000014099C480
static __declspec(noinline) void sub_000000014099C480(TT_ExecContext exc, FT_Long* args)
{
  FT_UShort   point;
  FT_ULong    cvtEntry;

  FT_F26Dot6  cvt_dist,
              distance,
              cur_dist,
              org_dist,
              control_value_cutin,
              minimum_distance;

  minimum_distance    = exc->GS.minimum_distance;
  control_value_cutin = exc->GS.control_value_cutin;
  point               = (FT_UShort)args[0];
  cvtEntry            = (FT_ULong)( ADD_LONG( args[1], 1 ) );

  /* XXX: UNDOCUMENTED! cvt[-1] = 0 always */

  if ( BOUNDS( point,       exc->zp1.n_points ) ||
       BOUNDSL( cvtEntry,   exc->cvtSize + 1 )  ||
       BOUNDS( exc->GS.rp0, exc->zp0.n_points ) )
  {
    if ( exc->pedantic_hinting )
      exc->error = FT_Err_Invalid_Reference;
    goto Fail;
  }

  if ( !cvtEntry )
    cvt_dist = 0;
  else
    cvt_dist = exc->func_read_cvt( exc, cvtEntry - 1 );

  /* single width test */

  if ( FT_ABS( cvt_dist - exc->GS.single_width_value ) <
       exc->GS.single_width_cutin )
  {
    if ( cvt_dist >= 0 )
      cvt_dist =  exc->GS.single_width_value;
    else
      cvt_dist = -exc->GS.single_width_value;
  }

  /* UNDOCUMENTED!  The MS rasterizer does that with */
  /* twilight points (confirmed by Greg Hitchcock)   */
  if ( exc->GS.gep1 == 0 )
  {
    exc->zp1.org[point].x = exc->zp0.org[exc->GS.rp0].x +
                            TT_MulFix14( cvt_dist,
                                         exc->GS.freeVector.x );
    exc->zp1.org[point].y = exc->zp0.org[exc->GS.rp0].y +
                            TT_MulFix14( cvt_dist,
                                         exc->GS.freeVector.y );
    exc->zp1.cur[point]   = exc->zp1.org[point];
  }

  org_dist = DUALPROJ( &exc->zp1.org[point], &exc->zp0.org[exc->GS.rp0] );
  cur_dist = PROJECT ( &exc->zp1.cur[point], &exc->zp0.cur[exc->GS.rp0] );

  /* auto-flip test */

  if ( exc->GS.auto_flip )
  {
    if ( ( org_dist ^ cvt_dist ) < 0 )
      cvt_dist = -cvt_dist;
  }

  /* control value cut-in and round */

  if ( ( exc->opcode & 4 ) != 0 )
  {
    /* XXX: UNDOCUMENTED!  Only perform cut-in test when both points */
    /*      refer to the same zone.                                  */

    if ( exc->GS.gep0 == exc->GS.gep1 )
    {
      FT_F26Dot6  delta;

      /* XXX: According to Greg Hitchcock, the following wording is */
      /*      the right one:                                        */
      /*                                                            */
      /*        When the absolute difference between the value in   */
      /*        the table [CVT] and the measurement directly from   */
      /*        the outline is _greater_ than the cut_in value, the */
      /*        outline measurement is used.                        */
      /*                                                            */
      /*      This is from `instgly.doc'.  The description in       */
      /*      `ttinst2.doc', version 1.66, is thus incorrect since  */
      /*      it implies `>=' instead of `>'.                       */

      delta = SUB_LONG( cvt_dist, org_dist );
      if ( delta < 0 )
        delta = NEG_LONG( delta );

      if ( delta > control_value_cutin )
        cvt_dist = org_dist;
    }

    distance = exc->func_round(
                 exc,
                 cvt_dist,
                 exc->tt_metrics.compensations[exc->opcode & 3] );
  }
  else
  {

    distance = Round_None(
                 exc,
                 cvt_dist,
                 exc->tt_metrics.compensations[exc->opcode & 3] );
  }

  /* minimum distance test */

  if ( ( exc->opcode & 8 ) != 0 )
  {
    if ( org_dist >= 0 )
    {
      if ( distance < minimum_distance )
        distance = minimum_distance;
    }
    else
    {
      if ( distance > NEG_LONG( minimum_distance ) )
        distance = NEG_LONG( minimum_distance );
    }
  }

  exc->func_move( exc,
                  &exc->zp1,
                  point,
                  SUB_LONG( distance, cur_dist ) );

Fail:
  exc->GS.rp1 = exc->GS.rp0;

  if ( ( exc->opcode & 16 ) != 0 )
    exc->GS.rp0 = point;

  exc->GS.rp2 = point;
}
}

// 0x14099C200's body, in the unit because link-time code generation knew what it does with its arguments and registers
namespace callee_14099C200 {
// Ins_MDRP from the published source of FreeType 2.9.1 (src/truetype/ttinterp.c, src/base/ftcalc.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 1996-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

#define BOUNDS( x, n )   ( (FT_UInt)(x)  >= (FT_UInt)(n)  )
#define SUB_LONG( a, b )                             \
          (FT_Long)( (FT_ULong)(a) - (FT_ULong)(b) )
#define DUALPROJ( v1, v2 )                                   \
          exc->func_dualproj( exc,                           \
                              SUB_LONG( (v1)->x, (v2)->x ),  \
                              SUB_LONG( (v1)->y, (v2)->y ) )
#define FAST_DUALPROJ( v )                          \
          exc->func_dualproj( exc, (v)->x, (v)->y )
#define FT_UNUSED( arg )  ( (arg) = (arg) )
#define ADD_LONG( a, b )                             \
          (FT_Long)( (FT_ULong)(a) + (FT_ULong)(b) )
#define NEG_LONG( a )                                \
          (FT_Long)( (FT_ULong)0 - (FT_ULong)(a) )
#define PROJECT( v1, v2 )                                   \
          exc->func_project( exc,                           \
                             SUB_LONG( (v1)->x, (v2)->x ),  \
                             SUB_LONG( (v1)->y, (v2)->y ) )

enum
{
  FT_Err_Invalid_Reference = 0x86
};

typedef __int64 FT_Int64;
typedef signed long FT_Pos;
typedef struct FT_Vector_
{
  FT_Pos x; /* 0x000 */
  FT_Pos y; /* 0x004 */
} FT_Vector;
typedef unsigned char FT_Bool;
typedef unsigned char FT_Byte;
typedef unsigned short FT_UShort;
typedef unsigned int FT_UInt;
typedef signed long FT_Long;
typedef unsigned long FT_ULong;
typedef signed long FT_F26Dot6;
typedef signed long FT_Fixed;
typedef int FT_Error;
typedef struct FT_Size_Metrics_
{
  unsigned char  unk0x000[0x4];  /* 0x000 */
  FT_Fixed x_scale;              /* 0x004 */
  FT_Fixed y_scale;              /* 0x008 */
  unsigned char  unk0x00C[0x10]; /* 0x00C */
} FT_Size_Metrics;
typedef struct TT_GlyphZoneRec_
{
  unsigned char  unk0x000[0xC];  /* 0x000 */
  FT_UShort n_points;            /* 0x00C */
  unsigned char  unk0x00E[0x2];  /* 0x00E */
  FT_Vector* org;                /* 0x010 */
  FT_Vector* cur;                /* 0x018 */
  FT_Vector* orus;               /* 0x020 */
  unsigned char  unk0x028[0x18]; /* 0x028 */
} TT_GlyphZoneRec, *TT_GlyphZone;
typedef struct TT_ExecContextRec_* TT_ExecContext;
typedef struct TT_GraphicsState_
{
  FT_UShort rp0;                 /* 0x000 */
  FT_UShort rp1;                 /* 0x002 */
  FT_UShort rp2;                 /* 0x004 */
  unsigned char  unk0x006[0x12]; /* 0x006 */
  FT_F26Dot6 minimum_distance;   /* 0x018 */
  unsigned char  unk0x01C[0xC];  /* 0x01C */
  FT_F26Dot6 single_width_cutin; /* 0x028 */
  FT_F26Dot6 single_width_value; /* 0x02C */
  unsigned char  unk0x030[0xC];  /* 0x030 */
  FT_UShort gep0;                /* 0x03C */
  FT_UShort gep1;                /* 0x03E */
  unsigned char  unk0x040[0x4];  /* 0x040 */
} TT_GraphicsState;
typedef struct TT_Size_Metrics_
{
  unsigned char  unk0x000[0x14]; /* 0x000 */
  FT_F26Dot6 compensations[4];   /* 0x014 */
  unsigned char  unk0x024[0x4];  /* 0x024 */
} TT_Size_Metrics;
typedef FT_F26Dot6 (*TT_Round_Func)( TT_ExecContext exc, FT_F26Dot6 distance, FT_F26Dot6 compensation );
typedef void (*TT_Move_Func)( TT_ExecContext exc, TT_GlyphZone zone, FT_UShort point, FT_F26Dot6 distance );
typedef FT_F26Dot6 (*TT_Project_Func)( TT_ExecContext exc, FT_Pos dx, FT_Pos dy );
typedef struct TT_ExecContextRec_
{
  unsigned char  unk0x000[0x18];                   /* 0x000 */
  FT_Error error;                                  /* 0x018 */
  unsigned char  unk0x01C[0x1C];                   /* 0x01C */
  TT_GlyphZoneRec zp0, zp1, zp2, pts, twilight;    /* 0x038 */
  unsigned char  unk0x178[0x4];                    /* 0x178 */
  FT_Size_Metrics metrics;                         /* 0x17C */
  TT_Size_Metrics tt_metrics;                      /* 0x198 */
  TT_GraphicsState GS;                             /* 0x1C0 */
  unsigned char  unk0x204[0x14];                   /* 0x204 */
  FT_Byte opcode;                                  /* 0x218 */
  unsigned char  unk0x219[0xFC];                   /* 0x219 */
  FT_Bool pedantic_hinting;                        /* 0x315 */
  unsigned char  unk0x316[0xA];                    /* 0x316 */
  TT_Round_Func func_round;                        /* 0x320 */
  TT_Project_Func func_project, func_dualproj, func_freeProj; /* 0x328 */
  TT_Move_Func func_move;                          /* 0x340 */
  unsigned char  unk0x348[0x40];                   /* 0x348 */
} TT_ExecContextRec;

static __forceinline FT_Long FT_MulFix(FT_Long a_, FT_Long b_)
{

  FT_Int64  ab = (FT_Int64)a_ * (FT_Int64)b_;

  /* this requires arithmetic right shift of signed numbers */
  return (FT_Long)( ( ab + 0x8000L - ( ab < 0 ) ) >> 16 );

}

static __forceinline FT_F26Dot6 Round_None(TT_ExecContext exc, FT_F26Dot6 distance, FT_F26Dot6 compensation)
{
  FT_F26Dot6  val;

  FT_UNUSED( exc );

  if ( distance >= 0 )
  {
    val = ADD_LONG( distance, compensation );
    if ( val < 0 )
      val = 0;
  }
  else
  {
    val = SUB_LONG( distance, compensation );
    if ( val > 0 )
      val = 0;
  }
  return val;
}

// 0x000000014099C200
static __declspec(noinline) void sub_000000014099C200(TT_ExecContext exc, FT_Long* args)
{
  FT_UShort   point = 0;
  FT_F26Dot6  org_dist, distance, minimum_distance;

  minimum_distance = exc->GS.minimum_distance;

  point = (FT_UShort)args[0];

  if ( BOUNDS( point,       exc->zp1.n_points ) ||
       BOUNDS( exc->GS.rp0, exc->zp0.n_points ) )
  {
    if ( exc->pedantic_hinting )
      exc->error = FT_Err_Invalid_Reference;
    goto Fail;
  }

  /* XXX: Is there some undocumented feature while in the */
  /*      twilight zone?                                  */

  /* XXX: UNDOCUMENTED: twilight zone special case */

  if ( exc->GS.gep0 == 0 || exc->GS.gep1 == 0 )
  {
    FT_Vector*  vec1 = &exc->zp1.org[point];
    FT_Vector*  vec2 = &exc->zp0.org[exc->GS.rp0];

    org_dist = DUALPROJ( vec1, vec2 );
  }
  else
  {
    FT_Vector*  vec1 = &exc->zp1.orus[point];
    FT_Vector*  vec2 = &exc->zp0.orus[exc->GS.rp0];

    if ( exc->metrics.x_scale == exc->metrics.y_scale )
    {
      /* this should be faster */
      org_dist = DUALPROJ( vec1, vec2 );
      org_dist = FT_MulFix( org_dist, exc->metrics.x_scale );
    }
    else
    {
      FT_Vector  vec;

      vec.x = FT_MulFix( SUB_LONG( vec1->x, vec2->x ),
                         exc->metrics.x_scale );
      vec.y = FT_MulFix( SUB_LONG( vec1->y, vec2->y ),
                         exc->metrics.y_scale );

      org_dist = FAST_DUALPROJ( &vec );
    }
  }

  /* single width cut-in test */

  /* |org_dist - single_width_value| < single_width_cutin */
  if ( exc->GS.single_width_cutin > 0          &&
       org_dist < exc->GS.single_width_value +
                    exc->GS.single_width_cutin &&
       org_dist > exc->GS.single_width_value -
                    exc->GS.single_width_cutin )
  {
    if ( org_dist >= 0 )
      org_dist = exc->GS.single_width_value;
    else
      org_dist = -exc->GS.single_width_value;
  }

  /* round flag */

  if ( ( exc->opcode & 4 ) != 0 )
  {
      distance = exc->func_round(
                   exc,
                   org_dist,
                   exc->tt_metrics.compensations[exc->opcode & 3] );
  }
  else
    distance = Round_None(
                 exc,
                 org_dist,
                 exc->tt_metrics.compensations[exc->opcode & 3] );

  /* minimum distance flag */

  if ( ( exc->opcode & 8 ) != 0 )
  {
    if ( org_dist >= 0 )
    {
      if ( distance < minimum_distance )
        distance = minimum_distance;
    }
    else
    {
      if ( distance > NEG_LONG( minimum_distance ) )
        distance = NEG_LONG( minimum_distance );
    }
  }

  /* now move the point */

  org_dist = PROJECT( exc->zp1.cur + point, exc->zp0.cur + exc->GS.rp0 );

  exc->func_move( exc, &exc->zp1, point, SUB_LONG( distance, org_dist ) );

Fail:
  exc->GS.rp1 = exc->GS.rp0;
  exc->GS.rp2 = point;

  if ( ( exc->opcode & 16 ) != 0 )
    exc->GS.rp0 = point;
}
}
// TT_RunIns from the published source of FreeType 2.9.1 (src/truetype/ttinterp.c, src/base/ftcalc.c, src/base/fttrigon.c, src/raster/ftmisc.h),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 1996-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// Copyright 2001-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// Copyright 2005-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

extern "C" void* memmove(void* pDest, const void* pSource, unsigned long long nSize);

#define FT_FACE( x )          ( (FT_Face)(x) )
#define FT_FACE_DRIVER( x )   FT_FACE( x )->driver
#define TT_INTERPRETER_VERSION_40  40
#define SUBPIXEL_HINTING_MINIMAL                                             \
          ( ((TT_Driver)FT_FACE_DRIVER( exc->face ))->interpreter_version == \
            TT_INTERPRETER_VERSION_40 )
#define FT_FACE_FLAG_TRICKY            ( 1L << 13 )
#define FT_IS_TRICKY( face ) \
          ( (face)->face_flags & FT_FACE_FLAG_TRICKY )
#define FALSE  0
#define FT_MAX( a, b )  ( (a) > (b) ? (a) : (b) )
#define FT_TRACE( level, varformat )  do { } while ( 0 )
#define FT_TRACE5( varformat )  FT_TRACE( 5, varformat )
#define FT_ABS( a )     ( (a) < 0 ? -(a) : (a) )
#define FT_TRIG_SAFE_MSB   29
#define FT_ANGLE_PI  ( 180L << 16 )
#define FT_ANGLE_PI2  ( FT_ANGLE_PI / 2 )
#define FT_TRIG_MAX_ITERS  23
#define FT_TYPEOF( type )
#define FT_PAD_FLOOR( x, n )  ( (x) & ~FT_TYPEOF( x )( (n) - 1 ) )
#define FT_PAD_ROUND( x, n )  FT_PAD_FLOOR( (x) + (n) / 2, n )
#define FT_TRIG_SCALE      0xDBD95B16UL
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
#define FT_UNUSED( arg )  ( (arg) = (arg) )
#define ADD_LONG( a, b )                             \
          (FT_Long)( (FT_ULong)(a) + (FT_ULong)(b) )
#define TT_INTERPRETER_VERSION_35  35
#define NO_SUBPIXEL_HINTING                                                  \
          ( ((TT_Driver)FT_FACE_DRIVER( exc->face ))->interpreter_version == \
            TT_INTERPRETER_VERSION_35 )
#define FT_CURVE_TAG_TOUCH_X       8
#define FT_CURVE_TAG_TOUCH_Y      16
#define TT_Round_Off             5
#define SUB_LONG( a, b )                             \
          (FT_Long)( (FT_ULong)(a) - (FT_ULong)(b) )
#define TT_Round_To_Grid         1
#define FT_PIX_FLOOR( x )     ( (x) & ~FT_TYPEOF( x )63 )
#define FT_PIX_ROUND_LONG( x )     FT_PIX_FLOOR( ADD_LONG( (x), 32 ) )
#define TT_Round_Up_To_Grid      4
#define FT_PIX_CEIL_LONG( x )      FT_PIX_FLOOR( ADD_LONG( (x), 63 ) )
#define TT_Round_Down_To_Grid    3
#define TT_Round_To_Half_Grid    0
#define TT_Round_To_Double_Grid  2
#define FT_PAD_ROUND_LONG( x, n )  FT_PAD_FLOOR( ADD_LONG( (x), (n) / 2 ), \
                                                 n )
#define TT_Round_Super           6
#define TT_Round_Super_45        7
#define TRUE   1
#define BOUNDS( x, n )   ( (FT_UInt)(x)  >= (FT_UInt)(n)  )
#define FAILURE  1
#define SUCCESS  0
#define MUL_LONG( a, b )                             \
          (FT_Long)( (FT_ULong)(a) * (FT_ULong)(b) )
#define FT_CURVE_TAG_TOUCH_BOTH    ( FT_CURVE_TAG_TOUCH_X | \
                                     FT_CURVE_TAG_TOUCH_Y )
#define ft_memmove  memmove
#define FT_MEM_MOVE( dest, source, count )               \
          ft_memmove( dest, source, (FT_Offset)(count) )
#define FT_ARRAY_MOVE( dest, source, count )                     \
          FT_MEM_MOVE( dest,                                     \
                       source,                                   \
                       (FT_Offset)(count) * sizeof ( *(dest) ) )
#define PROJECT( v1, v2 )                                   \
          exc->func_project( exc,                           \
                             SUB_LONG( (v1)->x, (v2)->x ),  \
                             SUB_LONG( (v1)->y, (v2)->y ) )
#define BOUNDSL( x, n )  ( (FT_ULong)(x) >= (FT_ULong)(n) )
#define FAST_PROJECT( v )                          \
          exc->func_project( exc, (v)->x, (v)->y )
#define FT_BOOL( x )  ( (FT_Bool)( x ) )
#define DUALPROJ( v1, v2 )                                   \
          exc->func_dualproj( exc,                           \
                              SUB_LONG( (v1)->x, (v2)->x ),  \
                              SUB_LONG( (v1)->y, (v2)->y ) )
#define FAST_DUALPROJ( v )                          \
          exc->func_dualproj( exc, (v)->x, (v)->y )
#define ARRAY_BOUND_ERROR                         \
    do                                            \
    {                                             \
      exc->error = FT_Err_Invalid_Reference; \
      return;                                     \
    } while (0)
#define FT_CURVE_TAG_ON            1
#define TT_CONFIG_OPTION_MAX_RUNNABLE_OPCODES  1000000L
#define FT_TRACE4( varformat )  FT_TRACE( 4, varformat )
#define FT_TRACE1( varformat )  FT_TRACE( 1, varformat )

enum
{
  FT_Err_Ok = 0,
  tt_coderange_glyph = 3,
  FT_Err_Bad_Argument = 0x84,
  FT_Err_Code_Overflow = 0x83,
  FT_Err_DEF_In_Glyf_Bytecode = 0x9c,
  FT_Err_Debug_OpCode = 0x87,
  FT_Err_Divide_By_Zero = 0x85,
  FT_Err_ENDF_In_Exec_Stream = 0x88,
  FT_Err_Execution_Too_Long = 0x8b,
  FT_Err_Invalid_CodeRange = 0x8a,
  FT_Err_Invalid_Opcode = 0x80,
  FT_Err_Invalid_Reference = 0x86,
  FT_Err_Nested_DEFS = 0x89,
  FT_Err_Stack_Overflow = 0x82,
  FT_Err_Too_Few_Arguments = 0x81,
  FT_Err_Too_Many_Function_Defs = 0x8c,
  FT_Err_Too_Many_Instruction_Defs = 0x8d
};

typedef unsigned short FT_UInt16;
typedef signed int FT_Int32;
typedef unsigned int FT_UInt32;
typedef __int64 FT_Int64;
typedef unsigned __int64 FT_UInt64;
typedef signed long FT_Pos;
typedef struct FT_Vector_
{
  FT_Pos x; /* 0x000 */
  FT_Pos y; /* 0x004 */
} FT_Vector;
typedef unsigned __int64 size_t;
typedef unsigned char FT_Bool;
typedef signed char FT_Char;
typedef unsigned char FT_Byte;
typedef signed short FT_Short;
typedef unsigned short FT_UShort;
typedef signed int FT_Int;
typedef unsigned int FT_UInt;
typedef signed long FT_Long;
typedef unsigned long FT_ULong;
typedef signed short FT_F2Dot14;
typedef signed long FT_F26Dot6;
typedef signed long FT_Fixed;
typedef int FT_Error;
typedef size_t FT_Offset;
typedef struct FT_UnitVector_
{
  FT_F2Dot14 x; /* 0x000 */
  FT_F2Dot14 y; /* 0x002 */
} FT_UnitVector;
typedef struct FT_DriverRec_* FT_Driver;
typedef struct FT_FaceRec_* FT_Face;
typedef struct FT_SizeRec_* FT_Size;
typedef struct FT_FaceRec_
{
  unsigned char  unk0x000[0x8];  /* 0x000 */
  FT_Long face_flags;            /* 0x008 */
  unsigned char  unk0x00C[0x4];  /* 0x00C */
  FT_Long num_glyphs;            /* 0x010 */
  unsigned char  unk0x014[0x6C]; /* 0x014 */
  FT_Size size;                  /* 0x080 */
  unsigned char  unk0x088[0x8];  /* 0x088 */
  FT_Driver driver;              /* 0x090 */
  unsigned char  unk0x098[0x40]; /* 0x098 */
} FT_FaceRec;
typedef struct FT_Size_Metrics_
{
  FT_UShort x_ppem;              /* 0x000 */
  FT_UShort y_ppem;              /* 0x002 */
  FT_Fixed x_scale;              /* 0x004 */
  FT_Fixed y_scale;              /* 0x008 */
  unsigned char  unk0x00C[0x10]; /* 0x00C */
} FT_Size_Metrics;
typedef struct FT_SizeRec_
{
  FT_Face face;                  /* 0x000 */
  unsigned char  unk0x008[0x10]; /* 0x008 */
  FT_Size_Metrics metrics;       /* 0x018 */
  unsigned char  unk0x034[0xC];  /* 0x034 */
} FT_SizeRec;
typedef struct FT_ModuleRec_
{
  unsigned char  unk0x000[0x18]; /* 0x000 */
} FT_ModuleRec;
typedef struct FT_DriverRec_
{
  FT_ModuleRec root;             /* 0x000 */
  unsigned char  unk0x018[0x20]; /* 0x018 */
} FT_DriverRec;
typedef struct GX_BlendRec_ *GX_Blend;
typedef struct TT_FaceRec_* TT_Face;
typedef struct TT_FaceRec_
{
  FT_FaceRec root;                /* 0x000 */
  unsigned char  unk0x0D8[0x2C0]; /* 0x0D8 */
  FT_Short* cvt;                  /* 0x398 */
  unsigned char  unk0x3A0[0x30];  /* 0x3A0 */
  GX_Blend blend;                 /* 0x3D0 */
  unsigned char  unk0x3D8[0xB8];  /* 0x3D8 */
} TT_FaceRec;
typedef struct TT_GlyphZoneRec_
{
  unsigned char  unk0x000[0x8]; /* 0x000 */
  FT_UShort max_points;         /* 0x008 */
  unsigned char  unk0x00A[0x2]; /* 0x00A */
  FT_UShort n_points;           /* 0x00C */
  FT_Short n_contours;          /* 0x00E */
  FT_Vector* org;               /* 0x010 */
  FT_Vector* cur;               /* 0x018 */
  FT_Vector* orus;              /* 0x020 */
  FT_Byte* tags;                /* 0x028 */
  FT_UShort* contours;          /* 0x030 */
  FT_UShort first_point;        /* 0x038 */
  unsigned char  unk0x03A[0x6]; /* 0x03A */
} TT_GlyphZoneRec, *TT_GlyphZone;
typedef struct TT_ExecContextRec_* TT_ExecContext;
typedef struct TT_SizeRec_* TT_Size;
typedef struct TT_DriverRec_* TT_Driver;
typedef struct TT_GraphicsState_
{
  FT_UShort rp0;                  /* 0x000 */
  FT_UShort rp1;                  /* 0x002 */
  FT_UShort rp2;                  /* 0x004 */
  FT_UnitVector dualVector;       /* 0x006 */
  FT_UnitVector projVector;       /* 0x00A */
  FT_UnitVector freeVector;       /* 0x00E */
  unsigned char  unk0x012[0x2];   /* 0x012 */
  FT_Long loop;                   /* 0x014 */
  FT_F26Dot6 minimum_distance;    /* 0x018 */
  FT_Int round_state;             /* 0x01C */
  FT_Bool auto_flip;              /* 0x020 */
  unsigned char  unk0x021[0x3];   /* 0x021 */
  FT_F26Dot6 control_value_cutin; /* 0x024 */
  FT_F26Dot6 single_width_cutin;  /* 0x028 */
  FT_F26Dot6 single_width_value;  /* 0x02C */
  FT_UShort delta_base;           /* 0x030 */
  FT_UShort delta_shift;          /* 0x032 */
  FT_Byte instruct_control;       /* 0x034 */
  FT_Bool scan_control;           /* 0x035 */
  unsigned char  unk0x036[0x2];   /* 0x036 */
  FT_Int scan_type;               /* 0x038 */
  FT_UShort gep0;                 /* 0x03C */
  FT_UShort gep1;                 /* 0x03E */
  FT_UShort gep2;                 /* 0x040 */
  unsigned char  unk0x042[0x2];   /* 0x042 */
} TT_GraphicsState;
typedef struct TT_CodeRange_
{
  FT_Byte* base;                /* 0x000 */
  FT_Long size;                 /* 0x008 */
  unsigned char  unk0x00C[0x4]; /* 0x00C */
} TT_CodeRange;
typedef TT_CodeRange TT_CodeRangeTable[3];
typedef struct TT_DefRecord_
{
  FT_Int range;                 /* 0x000 */
  FT_Long start;                /* 0x004 */
  FT_Long end;                  /* 0x008 */
  FT_UInt opc;                  /* 0x00C */
  FT_Bool active;               /* 0x010 */
  FT_Bool inline_delta;         /* 0x011 */
  unsigned char  unk0x012[0x2]; /* 0x012 */
  FT_ULong sph_fdef_flags;      /* 0x014 */
} TT_DefRecord, *TT_DefArray;
typedef struct TT_Size_Metrics_
{
  FT_Long x_ratio;              /* 0x000 */
  FT_Long y_ratio;              /* 0x004 */
  FT_UShort ppem;               /* 0x008 */
  unsigned char  unk0x00A[0x2]; /* 0x00A */
  FT_Long ratio;                /* 0x00C */
  FT_Fixed scale;               /* 0x010 */
  FT_F26Dot6 compensations[4];  /* 0x014 */
  unsigned char  unk0x024[0x1]; /* 0x024 */
  FT_Bool rotated;              /* 0x025 */
  FT_Bool stretched;            /* 0x026 */
  unsigned char  unk0x027[0x1]; /* 0x027 */
} TT_Size_Metrics;
typedef struct TT_SizeRec_
{
  FT_SizeRec root;                  /* 0x000 */
  FT_Size_Metrics* metrics;         /* 0x040 */
  unsigned char  unk0x048[0x78];    /* 0x048 */
  TT_CodeRangeTable codeRangeTable; /* 0x0C0 */
  TT_GraphicsState GS;              /* 0x0F0 */
  unsigned char  unk0x134[0x4];     /* 0x134 */
  FT_Long* cvt;                     /* 0x138 */
  unsigned char  unk0x140[0x8];     /* 0x140 */
  FT_Long* storage;                 /* 0x148 */
  TT_GlyphZoneRec twilight;         /* 0x150 */
  unsigned char  unk0x190[0x10];    /* 0x190 */
} TT_SizeRec;
typedef struct TT_DriverRec_
{
  FT_DriverRec root;             /* 0x000 */
  unsigned char  unk0x038[0x40]; /* 0x038 */
  FT_UInt interpreter_version;   /* 0x078 */
  unsigned char  unk0x07C[0x4];  /* 0x07C */
} TT_DriverRec;
typedef FT_F26Dot6 (*TT_Round_Func)( TT_ExecContext exc, FT_F26Dot6 distance, FT_F26Dot6 compensation );
typedef void (*TT_Move_Func)( TT_ExecContext exc, TT_GlyphZone zone, FT_UShort point, FT_F26Dot6 distance );
typedef FT_F26Dot6 (*TT_Project_Func)( TT_ExecContext exc, FT_Pos dx, FT_Pos dy );
typedef FT_Long (*TT_Cur_Ppem_Func)( TT_ExecContext exc );
typedef FT_F26Dot6 (*TT_Get_CVT_Func)( TT_ExecContext exc, FT_ULong idx );
typedef void (*TT_Set_CVT_Func)( TT_ExecContext exc, FT_ULong idx, FT_F26Dot6 value );
typedef struct TT_CallRec_
{
  FT_Int Caller_Range;          /* 0x000 */
  FT_Long Caller_IP;            /* 0x004 */
  FT_Long Cur_Count;            /* 0x008 */
  unsigned char  unk0x00C[0x4]; /* 0x00C */
  TT_DefRecord *Def;            /* 0x010 */
} TT_CallRec, *TT_CallStack;
typedef struct TT_ExecContextRec_
{
  TT_Face face;                                    /* 0x000 */
  TT_Size size;                                    /* 0x008 */
  unsigned char  unk0x010[0x8];                    /* 0x010 */
  FT_Error error;                                  /* 0x018 */
  FT_Long top;                                     /* 0x01C */
  FT_Long stackSize;                               /* 0x020 */
  unsigned char  unk0x024[0x4];                    /* 0x024 */
  FT_Long* stack;                                  /* 0x028 */
  FT_Long args;                                    /* 0x030 */
  FT_Long new_top;                                 /* 0x034 */
  TT_GlyphZoneRec zp0, zp1, zp2, pts, twilight;    /* 0x038 */
  FT_Long pointSize;                               /* 0x178 */
  FT_Size_Metrics metrics;                         /* 0x17C */
  TT_Size_Metrics tt_metrics;                      /* 0x198 */
  TT_GraphicsState GS;                             /* 0x1C0 */
  FT_Int curRange;                                 /* 0x204 */
  FT_Byte* code;                                   /* 0x208 */
  FT_Long IP;                                      /* 0x210 */
  FT_Long codeSize;                                /* 0x214 */
  FT_Byte opcode;                                  /* 0x218 */
  unsigned char  unk0x219[0x3];                    /* 0x219 */
  FT_Int length;                                   /* 0x21C */
  FT_Bool step_ins;                                /* 0x220 */
  unsigned char  unk0x221[0x3];                    /* 0x221 */
  FT_ULong cvtSize;                                /* 0x224 */
  FT_Long* cvt;                                    /* 0x228 */
  unsigned char  unk0x230[0x10];                   /* 0x230 */
  FT_UInt numFDefs;                                /* 0x240 */
  FT_UInt maxFDefs;                                /* 0x244 */
  TT_DefArray FDefs;                               /* 0x248 */
  FT_UInt numIDefs;                                /* 0x250 */
  FT_UInt maxIDefs;                                /* 0x254 */
  TT_DefArray IDefs;                               /* 0x258 */
  FT_UInt maxFunc;                                 /* 0x260 */
  FT_UInt maxIns;                                  /* 0x264 */
  FT_Int callTop, callSize;                        /* 0x268 */
  TT_CallStack callStack;                          /* 0x270 */
  unsigned char  unk0x278[0x8];                    /* 0x278 */
  TT_CodeRangeTable codeRangeTable;                /* 0x280 */
  FT_UShort storeSize;                             /* 0x2B0 */
  unsigned char  unk0x2B2[0x6];                    /* 0x2B2 */
  FT_Long* storage;                                /* 0x2B8 */
  FT_F26Dot6 period;                               /* 0x2C0 */
  FT_F26Dot6 phase;                                /* 0x2C4 */
  FT_F26Dot6 threshold;                            /* 0x2C8 */
  FT_Bool instruction_trap;                        /* 0x2CC */
  unsigned char  unk0x2CD[0x47];                   /* 0x2CD */
  FT_Bool is_composite;                            /* 0x314 */
  FT_Bool pedantic_hinting;                        /* 0x315 */
  unsigned char  unk0x316[0x2];                    /* 0x316 */
  FT_Long F_dot_P;                                 /* 0x318 */
  unsigned char  unk0x31C[0x4];                    /* 0x31C */
  TT_Round_Func func_round;                        /* 0x320 */
  TT_Project_Func func_project, func_dualproj, func_freeProj; /* 0x328 */
  TT_Move_Func func_move;                          /* 0x340 */
  TT_Move_Func func_move_orig;                     /* 0x348 */
  TT_Cur_Ppem_Func func_cur_ppem;                  /* 0x350 */
  TT_Get_CVT_Func func_read_cvt;                   /* 0x358 */
  TT_Set_CVT_Func func_write_cvt;                  /* 0x360 */
  TT_Set_CVT_Func func_move_cvt;                   /* 0x368 */
  FT_Bool grayscale;                               /* 0x370 */
  FT_Bool subpixel_hinting_lean;                   /* 0x371 */
  FT_Bool vertical_lcd_lean;                       /* 0x372 */
  FT_Bool backward_compatibility;                  /* 0x373 */
  FT_Bool iupx_called;                             /* 0x374 */
  FT_Bool iupy_called;                             /* 0x375 */
  FT_Bool grayscale_cleartype;                     /* 0x376 */
  unsigned char  unk0x377[0x1];                    /* 0x377 */
  FT_ULong loopcall_counter;                       /* 0x378 */
  FT_ULong loopcall_counter_max;                   /* 0x37C */
  FT_ULong neg_jump_counter;                       /* 0x380 */
  FT_ULong neg_jump_counter_max;                   /* 0x384 */
} TT_ExecContextRec;
typedef struct GX_BlendRec_
{
  FT_UInt num_axis;              /* 0x000 */
  unsigned char  unk0x004[0xC];  /* 0x004 */
  FT_Fixed* normalizedcoords;    /* 0x010 */
  unsigned char  unk0x018[0x78]; /* 0x018 */
} GX_BlendRec;
typedef FT_Fixed FT_Angle;
typedef struct IUP_WorkerRec_
{
  FT_Vector* orgs;              /* 0x000 */
  FT_Vector* curs;              /* 0x008 */
  FT_Vector* orus;              /* 0x010 */
  FT_UInt max_points;           /* 0x018 */
  unsigned char  unk0x01C[0x4]; /* 0x01C */
} IUP_WorkerRec, *IUP_Worker;

extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#define PACK( x, y )  ( ( x << 4 ) | y )

static
const FT_Byte  Pop_Push_Count[256] =
{
  /* opcodes are gathered in groups of 16 */
  /* please keep the spaces as they are   */

  /*  SVTCA  y  */  PACK( 0, 0 ),
  /*  SVTCA  x  */  PACK( 0, 0 ),
  /*  SPvTCA y  */  PACK( 0, 0 ),
  /*  SPvTCA x  */  PACK( 0, 0 ),
  /*  SFvTCA y  */  PACK( 0, 0 ),
  /*  SFvTCA x  */  PACK( 0, 0 ),
  /*  SPvTL //  */  PACK( 2, 0 ),
  /*  SPvTL +   */  PACK( 2, 0 ),
  /*  SFvTL //  */  PACK( 2, 0 ),
  /*  SFvTL +   */  PACK( 2, 0 ),
  /*  SPvFS     */  PACK( 2, 0 ),
  /*  SFvFS     */  PACK( 2, 0 ),
  /*  GPv       */  PACK( 0, 2 ),
  /*  GFv       */  PACK( 0, 2 ),
  /*  SFvTPv    */  PACK( 0, 0 ),
  /*  ISECT     */  PACK( 5, 0 ),

  /*  SRP0      */  PACK( 1, 0 ),
  /*  SRP1      */  PACK( 1, 0 ),
  /*  SRP2      */  PACK( 1, 0 ),
  /*  SZP0      */  PACK( 1, 0 ),
  /*  SZP1      */  PACK( 1, 0 ),
  /*  SZP2      */  PACK( 1, 0 ),
  /*  SZPS      */  PACK( 1, 0 ),
  /*  SLOOP     */  PACK( 1, 0 ),
  /*  RTG       */  PACK( 0, 0 ),
  /*  RTHG      */  PACK( 0, 0 ),
  /*  SMD       */  PACK( 1, 0 ),
  /*  ELSE      */  PACK( 0, 0 ),
  /*  JMPR      */  PACK( 1, 0 ),
  /*  SCvTCi    */  PACK( 1, 0 ),
  /*  SSwCi     */  PACK( 1, 0 ),
  /*  SSW       */  PACK( 1, 0 ),

  /*  DUP       */  PACK( 1, 2 ),
  /*  POP       */  PACK( 1, 0 ),
  /*  CLEAR     */  PACK( 0, 0 ),
  /*  SWAP      */  PACK( 2, 2 ),
  /*  DEPTH     */  PACK( 0, 1 ),
  /*  CINDEX    */  PACK( 1, 1 ),
  /*  MINDEX    */  PACK( 1, 0 ),
  /*  AlignPTS  */  PACK( 2, 0 ),
  /*  INS_$28   */  PACK( 0, 0 ),
  /*  UTP       */  PACK( 1, 0 ),
  /*  LOOPCALL  */  PACK( 2, 0 ),
  /*  CALL      */  PACK( 1, 0 ),
  /*  FDEF      */  PACK( 1, 0 ),
  /*  ENDF      */  PACK( 0, 0 ),
  /*  MDAP[0]   */  PACK( 1, 0 ),
  /*  MDAP[1]   */  PACK( 1, 0 ),

  /*  IUP[0]    */  PACK( 0, 0 ),
  /*  IUP[1]    */  PACK( 0, 0 ),
  /*  SHP[0]    */  PACK( 0, 0 ), /* loops */
  /*  SHP[1]    */  PACK( 0, 0 ), /* loops */
  /*  SHC[0]    */  PACK( 1, 0 ),
  /*  SHC[1]    */  PACK( 1, 0 ),
  /*  SHZ[0]    */  PACK( 1, 0 ),
  /*  SHZ[1]    */  PACK( 1, 0 ),
  /*  SHPIX     */  PACK( 1, 0 ), /* loops */
  /*  IP        */  PACK( 0, 0 ), /* loops */
  /*  MSIRP[0]  */  PACK( 2, 0 ),
  /*  MSIRP[1]  */  PACK( 2, 0 ),
  /*  AlignRP   */  PACK( 0, 0 ), /* loops */
  /*  RTDG      */  PACK( 0, 0 ),
  /*  MIAP[0]   */  PACK( 2, 0 ),
  /*  MIAP[1]   */  PACK( 2, 0 ),

  /*  NPushB    */  PACK( 0, 0 ),
  /*  NPushW    */  PACK( 0, 0 ),
  /*  WS        */  PACK( 2, 0 ),
  /*  RS        */  PACK( 1, 1 ),
  /*  WCvtP     */  PACK( 2, 0 ),
  /*  RCvt      */  PACK( 1, 1 ),
  /*  GC[0]     */  PACK( 1, 1 ),
  /*  GC[1]     */  PACK( 1, 1 ),
  /*  SCFS      */  PACK( 2, 0 ),
  /*  MD[0]     */  PACK( 2, 1 ),
  /*  MD[1]     */  PACK( 2, 1 ),
  /*  MPPEM     */  PACK( 0, 1 ),
  /*  MPS       */  PACK( 0, 1 ),
  /*  FlipON    */  PACK( 0, 0 ),
  /*  FlipOFF   */  PACK( 0, 0 ),
  /*  DEBUG     */  PACK( 1, 0 ),

  /*  LT        */  PACK( 2, 1 ),
  /*  LTEQ      */  PACK( 2, 1 ),
  /*  GT        */  PACK( 2, 1 ),
  /*  GTEQ      */  PACK( 2, 1 ),
  /*  EQ        */  PACK( 2, 1 ),
  /*  NEQ       */  PACK( 2, 1 ),
  /*  ODD       */  PACK( 1, 1 ),
  /*  EVEN      */  PACK( 1, 1 ),
  /*  IF        */  PACK( 1, 0 ),
  /*  EIF       */  PACK( 0, 0 ),
  /*  AND       */  PACK( 2, 1 ),
  /*  OR        */  PACK( 2, 1 ),
  /*  NOT       */  PACK( 1, 1 ),
  /*  DeltaP1   */  PACK( 1, 0 ),
  /*  SDB       */  PACK( 1, 0 ),
  /*  SDS       */  PACK( 1, 0 ),

  /*  ADD       */  PACK( 2, 1 ),
  /*  SUB       */  PACK( 2, 1 ),
  /*  DIV       */  PACK( 2, 1 ),
  /*  MUL       */  PACK( 2, 1 ),
  /*  ABS       */  PACK( 1, 1 ),
  /*  NEG       */  PACK( 1, 1 ),
  /*  FLOOR     */  PACK( 1, 1 ),
  /*  CEILING   */  PACK( 1, 1 ),
  /*  ROUND[0]  */  PACK( 1, 1 ),
  /*  ROUND[1]  */  PACK( 1, 1 ),
  /*  ROUND[2]  */  PACK( 1, 1 ),
  /*  ROUND[3]  */  PACK( 1, 1 ),
  /*  NROUND[0] */  PACK( 1, 1 ),
  /*  NROUND[1] */  PACK( 1, 1 ),
  /*  NROUND[2] */  PACK( 1, 1 ),
  /*  NROUND[3] */  PACK( 1, 1 ),

  /*  WCvtF     */  PACK( 2, 0 ),
  /*  DeltaP2   */  PACK( 1, 0 ),
  /*  DeltaP3   */  PACK( 1, 0 ),
  /*  DeltaCn[0] */ PACK( 1, 0 ),
  /*  DeltaCn[1] */ PACK( 1, 0 ),
  /*  DeltaCn[2] */ PACK( 1, 0 ),
  /*  SROUND    */  PACK( 1, 0 ),
  /*  S45Round  */  PACK( 1, 0 ),
  /*  JROT      */  PACK( 2, 0 ),
  /*  JROF      */  PACK( 2, 0 ),
  /*  ROFF      */  PACK( 0, 0 ),
  /*  INS_$7B   */  PACK( 0, 0 ),
  /*  RUTG      */  PACK( 0, 0 ),
  /*  RDTG      */  PACK( 0, 0 ),
  /*  SANGW     */  PACK( 1, 0 ),
  /*  AA        */  PACK( 1, 0 ),

  /*  FlipPT    */  PACK( 0, 0 ), /* loops */
  /*  FlipRgON  */  PACK( 2, 0 ),
  /*  FlipRgOFF */  PACK( 2, 0 ),
  /*  INS_$83   */  PACK( 0, 0 ),
  /*  INS_$84   */  PACK( 0, 0 ),
  /*  ScanCTRL  */  PACK( 1, 0 ),
  /*  SDPvTL[0] */  PACK( 2, 0 ),
  /*  SDPvTL[1] */  PACK( 2, 0 ),
  /*  GetINFO   */  PACK( 1, 1 ),
  /*  IDEF      */  PACK( 1, 0 ),
  /*  ROLL      */  PACK( 3, 3 ),
  /*  MAX       */  PACK( 2, 1 ),
  /*  MIN       */  PACK( 2, 1 ),
  /*  ScanTYPE  */  PACK( 1, 0 ),
  /*  InstCTRL  */  PACK( 2, 0 ),
  /*  INS_$8F   */  PACK( 0, 0 ),

  /*  INS_$90  */   PACK( 0, 0 ),
  /*  GETVAR   */   PACK( 0, 0 ), /* will be handled specially */
  /*  GETDATA  */   PACK( 0, 1 ),
  /*  INS_$93  */   PACK( 0, 0 ),
  /*  INS_$94  */   PACK( 0, 0 ),
  /*  INS_$95  */   PACK( 0, 0 ),
  /*  INS_$96  */   PACK( 0, 0 ),
  /*  INS_$97  */   PACK( 0, 0 ),
  /*  INS_$98  */   PACK( 0, 0 ),
  /*  INS_$99  */   PACK( 0, 0 ),
  /*  INS_$9A  */   PACK( 0, 0 ),
  /*  INS_$9B  */   PACK( 0, 0 ),
  /*  INS_$9C  */   PACK( 0, 0 ),
  /*  INS_$9D  */   PACK( 0, 0 ),
  /*  INS_$9E  */   PACK( 0, 0 ),
  /*  INS_$9F  */   PACK( 0, 0 ),

  /*  INS_$A0  */   PACK( 0, 0 ),
  /*  INS_$A1  */   PACK( 0, 0 ),
  /*  INS_$A2  */   PACK( 0, 0 ),
  /*  INS_$A3  */   PACK( 0, 0 ),
  /*  INS_$A4  */   PACK( 0, 0 ),
  /*  INS_$A5  */   PACK( 0, 0 ),
  /*  INS_$A6  */   PACK( 0, 0 ),
  /*  INS_$A7  */   PACK( 0, 0 ),
  /*  INS_$A8  */   PACK( 0, 0 ),
  /*  INS_$A9  */   PACK( 0, 0 ),
  /*  INS_$AA  */   PACK( 0, 0 ),
  /*  INS_$AB  */   PACK( 0, 0 ),
  /*  INS_$AC  */   PACK( 0, 0 ),
  /*  INS_$AD  */   PACK( 0, 0 ),
  /*  INS_$AE  */   PACK( 0, 0 ),
  /*  INS_$AF  */   PACK( 0, 0 ),

  /*  PushB[0]  */  PACK( 0, 1 ),
  /*  PushB[1]  */  PACK( 0, 2 ),
  /*  PushB[2]  */  PACK( 0, 3 ),
  /*  PushB[3]  */  PACK( 0, 4 ),
  /*  PushB[4]  */  PACK( 0, 5 ),
  /*  PushB[5]  */  PACK( 0, 6 ),
  /*  PushB[6]  */  PACK( 0, 7 ),
  /*  PushB[7]  */  PACK( 0, 8 ),
  /*  PushW[0]  */  PACK( 0, 1 ),
  /*  PushW[1]  */  PACK( 0, 2 ),
  /*  PushW[2]  */  PACK( 0, 3 ),
  /*  PushW[3]  */  PACK( 0, 4 ),
  /*  PushW[4]  */  PACK( 0, 5 ),
  /*  PushW[5]  */  PACK( 0, 6 ),
  /*  PushW[6]  */  PACK( 0, 7 ),
  /*  PushW[7]  */  PACK( 0, 8 ),

  /*  MDRP[00]  */  PACK( 1, 0 ),
  /*  MDRP[01]  */  PACK( 1, 0 ),
  /*  MDRP[02]  */  PACK( 1, 0 ),
  /*  MDRP[03]  */  PACK( 1, 0 ),
  /*  MDRP[04]  */  PACK( 1, 0 ),
  /*  MDRP[05]  */  PACK( 1, 0 ),
  /*  MDRP[06]  */  PACK( 1, 0 ),
  /*  MDRP[07]  */  PACK( 1, 0 ),
  /*  MDRP[08]  */  PACK( 1, 0 ),
  /*  MDRP[09]  */  PACK( 1, 0 ),
  /*  MDRP[10]  */  PACK( 1, 0 ),
  /*  MDRP[11]  */  PACK( 1, 0 ),
  /*  MDRP[12]  */  PACK( 1, 0 ),
  /*  MDRP[13]  */  PACK( 1, 0 ),
  /*  MDRP[14]  */  PACK( 1, 0 ),
  /*  MDRP[15]  */  PACK( 1, 0 ),

  /*  MDRP[16]  */  PACK( 1, 0 ),
  /*  MDRP[17]  */  PACK( 1, 0 ),
  /*  MDRP[18]  */  PACK( 1, 0 ),
  /*  MDRP[19]  */  PACK( 1, 0 ),
  /*  MDRP[20]  */  PACK( 1, 0 ),
  /*  MDRP[21]  */  PACK( 1, 0 ),
  /*  MDRP[22]  */  PACK( 1, 0 ),
  /*  MDRP[23]  */  PACK( 1, 0 ),
  /*  MDRP[24]  */  PACK( 1, 0 ),
  /*  MDRP[25]  */  PACK( 1, 0 ),
  /*  MDRP[26]  */  PACK( 1, 0 ),
  /*  MDRP[27]  */  PACK( 1, 0 ),
  /*  MDRP[28]  */  PACK( 1, 0 ),
  /*  MDRP[29]  */  PACK( 1, 0 ),
  /*  MDRP[30]  */  PACK( 1, 0 ),
  /*  MDRP[31]  */  PACK( 1, 0 ),

  /*  MIRP[00]  */  PACK( 2, 0 ),
  /*  MIRP[01]  */  PACK( 2, 0 ),
  /*  MIRP[02]  */  PACK( 2, 0 ),
  /*  MIRP[03]  */  PACK( 2, 0 ),
  /*  MIRP[04]  */  PACK( 2, 0 ),
  /*  MIRP[05]  */  PACK( 2, 0 ),
  /*  MIRP[06]  */  PACK( 2, 0 ),
  /*  MIRP[07]  */  PACK( 2, 0 ),
  /*  MIRP[08]  */  PACK( 2, 0 ),
  /*  MIRP[09]  */  PACK( 2, 0 ),
  /*  MIRP[10]  */  PACK( 2, 0 ),
  /*  MIRP[11]  */  PACK( 2, 0 ),
  /*  MIRP[12]  */  PACK( 2, 0 ),
  /*  MIRP[13]  */  PACK( 2, 0 ),
  /*  MIRP[14]  */  PACK( 2, 0 ),
  /*  MIRP[15]  */  PACK( 2, 0 ),

  /*  MIRP[16]  */  PACK( 2, 0 ),
  /*  MIRP[17]  */  PACK( 2, 0 ),
  /*  MIRP[18]  */  PACK( 2, 0 ),
  /*  MIRP[19]  */  PACK( 2, 0 ),
  /*  MIRP[20]  */  PACK( 2, 0 ),
  /*  MIRP[21]  */  PACK( 2, 0 ),
  /*  MIRP[22]  */  PACK( 2, 0 ),
  /*  MIRP[23]  */  PACK( 2, 0 ),
  /*  MIRP[24]  */  PACK( 2, 0 ),
  /*  MIRP[25]  */  PACK( 2, 0 ),
  /*  MIRP[26]  */  PACK( 2, 0 ),
  /*  MIRP[27]  */  PACK( 2, 0 ),
  /*  MIRP[28]  */  PACK( 2, 0 ),
  /*  MIRP[29]  */  PACK( 2, 0 ),
  /*  MIRP[30]  */  PACK( 2, 0 ),
  /*  MIRP[31]  */  PACK( 2, 0 )
};   // 0x000000014158E1C0
extern const FT_Angle g_000000014157C130[];   // 0x000000014157C130
// iblis: differs FreeType prototype; this unit spells the record types its own way
extern const FT_Char g_000000014158E020[256];   // 0x000000014158E020

static __forceinline void sub_0000000140966F80(FT_Vector* vec);

void sub_0000000140966F80(FT_Vector* vec);   // 0x0000000140966F80
// iblis: differs FreeType prototype; this unit spells the record types its own way

static __forceinline FT_Long FT_MulFix(FT_Long a_, FT_Long b_)
{

  FT_Int64  ab = (FT_Int64)a_ * (FT_Int64)b_;

  /* this requires arithmetic right shift of signed numbers */
  return (FT_Long)( ( ab + 0x8000L - ( ab < 0 ) ) >> 16 );

}

static __forceinline FT_Int32 TT_MulFix14(FT_Int32 a, FT_Int b)
{
  FT_Int32   sign;
  FT_UInt32  ah, al, mid, lo, hi;

  sign = a ^ b;

  if ( a < 0 )
    a = -a;
  if ( b < 0 )
    b = -b;

  ah = (FT_UInt32)( ( a >> 16 ) & 0xFFFFU );
  al = (FT_UInt32)( a & 0xFFFFU );

  lo    = al * b;
  mid   = ah * b;
  hi    = mid >> 16;
  mid   = ( mid << 16 ) + ( 1 << 13 ); /* rounding */
  lo   += mid;
  if ( lo < mid )
    hi += 1;

  mid = ( lo >> 14 ) | ( hi << 18 );

  return sign >= 0 ? (FT_Int32)mid : -(FT_Int32)mid;
}

static __forceinline FT_Int FT_MSB(FT_UInt32 z)
{
  FT_Int  shift = 0;

  /* determine msb bit index in `shift' */
  if ( z & 0xFFFF0000UL )
  {
    z     >>= 16;
    shift  += 16;
  }
  if ( z & 0x0000FF00UL )
  {
    z     >>= 8;
    shift  += 8;
  }
  if ( z & 0x000000F0UL )
  {
    z     >>= 4;
    shift  += 4;
  }
  if ( z & 0x0000000CUL )
  {
    z     >>= 2;
    shift  += 2;
  }
  if ( z & 0x00000002UL )
  {
 /* z     >>= 1; */
    shift  += 1;
  }

  return shift;
}

static __forceinline FT_Int ft_trig_prenorm(FT_Vector* vec)
{
  FT_Pos  x, y;
  FT_Int  shift;

  x = vec->x;
  y = vec->y;

  shift = FT_MSB( (FT_UInt32)( FT_ABS( x ) | FT_ABS( y ) ) );

  if ( shift <= FT_TRIG_SAFE_MSB )
  {
    shift  = FT_TRIG_SAFE_MSB - shift;
    vec->x = (FT_Pos)( (FT_ULong)x << shift );
    vec->y = (FT_Pos)( (FT_ULong)y << shift );
  }
  else
  {
    shift -= FT_TRIG_SAFE_MSB;
    vec->x = x >> shift;
    vec->y = y >> shift;
    shift  = -shift;
  }

  return shift;
}

static __forceinline void sub_0000000140966F80(FT_Vector* vec)
{
  FT_Angle         theta;
  FT_Int           i;
  FT_Fixed         x, y, xtemp, b;
  const FT_Angle  *arctanptr;

  x = vec->x;
  y = vec->y;

  /* Get the vector into [-PI/4,PI/4] sector */
  if ( y > x )
  {
    if ( y > -x )
    {
      theta =  FT_ANGLE_PI2;
      xtemp =  y;
      y     = -x;
      x     =  xtemp;
    }
    else
    {
      theta =  y > 0 ? FT_ANGLE_PI : -FT_ANGLE_PI;
      x     = -x;
      y     = -y;
    }
  }
  else
  {
    if ( y < -x )
    {
      theta = -FT_ANGLE_PI2;
      xtemp = -y;
      y     =  x;
      x     =  xtemp;
    }
    else
    {
      theta = 0;
    }
  }

  arctanptr = g_000000014157C130;

  /* Pseudorotations, with right shifts */
  for ( i = 1, b = 1; i < FT_TRIG_MAX_ITERS; b <<= 1, i++ )
  {
    if ( y > 0 )
    {
      xtemp  = x + ( ( y + b ) >> i );
      y      = y - ( ( x + b ) >> i );
      x      = xtemp;
      theta += *arctanptr++;
    }
    else
    {
      xtemp  = x - ( ( y + b ) >> i );
      y      = y + ( ( x + b ) >> i );
      x      = xtemp;
      theta -= *arctanptr++;
    }
  }

  /* round theta to acknowledge its error that mostly comes */
  /* from accumulated rounding errors in the arctan table   */
  if ( theta >= 0 )
    theta = FT_PAD_ROUND( theta, 16 );
  else
    theta = -FT_PAD_ROUND( -theta, 16 );

  vec->x = x;
  vec->y = theta;
}

static __forceinline FT_Fixed ft_trig_downscale(FT_Fixed val)
{
  FT_Int  s = 1;

  if ( val < 0 )
  {
     val = -val;
     s = -1;
  }

  /* 0x40000000 comes from regression analysis between true */
  /* and CORDIC hypotenuse, so it minimizes the error       */
  val = (FT_Fixed)(
          ( (FT_UInt64)val * FT_TRIG_SCALE + 0x40000000UL ) >> 32 );

  return s < 0 ? -val : val;
}

static __forceinline FT_Fixed FT_Vector_Length(FT_Vector* vec)
{
  FT_Int     shift;
  FT_Vector  v;

  if ( !vec )
    return 0;

  v = *vec;

  /* handle trivial cases */
  if ( v.x == 0 )
  {
    return FT_ABS( v.y );
  }
  else if ( v.y == 0 )
  {
    return FT_ABS( v.x );
  }

  /* general case */
  shift = ft_trig_prenorm( &v );
  sub_0000000140966F80( &v );

  v.x = ft_trig_downscale( v.x );

  if ( shift > 0 )
    return ( v.x + ( 1L << ( shift - 1 ) ) ) >> shift;

  return (FT_Fixed)( (FT_UInt32)v.x << -shift );
}

static __forceinline FT_Fixed FT_Hypot(FT_Fixed x, FT_Fixed y)
{
  FT_Vector  v;

  v.x = x;
  v.y = y;

  return FT_Vector_Length( &v );
}

static __forceinline FT_Long Current_Ratio(TT_ExecContext exc)
{
  if ( !exc->tt_metrics.ratio )
  {
    if ( exc->GS.projVector.y == 0 )
      exc->tt_metrics.ratio = exc->tt_metrics.x_ratio;

    else if ( exc->GS.projVector.x == 0 )
      exc->tt_metrics.ratio = exc->tt_metrics.y_ratio;

    else
    {
      FT_F26Dot6  x, y;

      x = TT_MulFix14( exc->tt_metrics.x_ratio,
                       exc->GS.projVector.x );
      y = TT_MulFix14( exc->tt_metrics.y_ratio,
                       exc->GS.projVector.y );
      exc->tt_metrics.ratio = FT_Hypot( x, y );
    }
  }
  return exc->tt_metrics.ratio;
}

// Current_Ppem_Stretched
FT_Long sub_000000014099A840(TT_ExecContext exc);   // 0x000000014099A840
// iblis: differs FreeType prototype; this unit spells the record types its own way


// Read_CVT_Stretched
FT_F26Dot6 sub_000000014099A890(TT_ExecContext exc, FT_ULong idx);   // 0x000000014099A890
// iblis: differs FreeType prototype; this unit spells the record types its own way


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

// Write_CVT_Stretched
void sub_000000014099A8F0(TT_ExecContext exc, FT_ULong idx, FT_F26Dot6 value);   // 0x000000014099A8F0
// iblis: differs FreeType prototype; this unit spells the record types its own way


// Move_CVT_Stretched
void sub_000000014099A980(TT_ExecContext exc, FT_ULong idx, FT_F26Dot6 value);   // 0x000000014099A980
// iblis: differs FreeType prototype; this unit spells the record types its own way


// Current_Ppem
// 0x000000014099A830
static __declspec(noinline) FT_Long sub_000000014099A830(TT_ExecContext exc)
{
  return exc->tt_metrics.ppem;
}

// Read_CVT
// 0x000000014099A880
static __declspec(noinline) FT_F26Dot6 sub_000000014099A880(TT_ExecContext exc, FT_ULong idx)
{
  return exc->cvt[idx];
}

// Write_CVT
// 0x000000014099A8E0
static __declspec(noinline) void sub_000000014099A8E0(TT_ExecContext exc, FT_ULong idx, FT_F26Dot6 value)
{
  exc->cvt[idx] = value;
}

// Move_CVT
// 0x000000014099A970
static __declspec(noinline) void sub_000000014099A970(TT_ExecContext exc, FT_ULong idx, FT_F26Dot6 value)
{
  exc->cvt[idx] += value;
}

static __forceinline FT_F26Dot6 Project_x(TT_ExecContext exc, FT_Pos dx, FT_Pos dy)
{
  FT_UNUSED( exc );
  FT_UNUSED( dy );

  return dx;
}

static __forceinline FT_F26Dot6 Project_y(TT_ExecContext exc, FT_Pos dx, FT_Pos dy)
{
  FT_UNUSED( exc );
  FT_UNUSED( dx );

  return dy;
}

static __forceinline FT_Int32 TT_DotFix14(FT_Int32 ax, FT_Int32 ay, FT_Int bx, FT_Int by)
{
  FT_Int32   m, s, hi1, hi2, hi;
  FT_UInt32  l, lo1, lo2, lo;

  /* compute ax*bx as 64-bit value */
  l = (FT_UInt32)( ( ax & 0xFFFFU ) * bx );
  m = ( ax >> 16 ) * bx;

  lo1 = l + ( (FT_UInt32)m << 16 );
  hi1 = ( m >> 16 ) + ( (FT_Int32)l >> 31 ) + ( lo1 < l );

  /* compute ay*by as 64-bit value */
  l = (FT_UInt32)( ( ay & 0xFFFFU ) * by );
  m = ( ay >> 16 ) * by;

  lo2 = l + ( (FT_UInt32)m << 16 );
  hi2 = ( m >> 16 ) + ( (FT_Int32)l >> 31 ) + ( lo2 < l );

  /* add them */
  lo = lo1 + lo2;
  hi = hi1 + hi2 + ( lo < lo1 );

  /* divide the result by 2^14 with rounding */
  s   = hi >> 31;
  l   = lo + (FT_UInt32)s;
  hi += s + ( l < lo );
  lo  = l;

  l   = lo + 0x2000U;
  hi += ( l < lo );

  return (FT_Int32)( ( (FT_UInt32)hi << 18 ) | ( l >> 14 ) );
}

static __forceinline FT_F26Dot6 Project(TT_ExecContext exc, FT_Pos dx, FT_Pos dy)
{
  return TT_DotFix14( dx, dy,
                      exc->GS.projVector.x,
                      exc->GS.projVector.y );
}

static __forceinline FT_F26Dot6 Dual_Project(TT_ExecContext exc, FT_Pos dx, FT_Pos dy)
{
  return TT_DotFix14( dx, dy,
                      exc->GS.dualVector.x,
                      exc->GS.dualVector.y );
}

// FT_MulDiv
// 0x0000000140962BD0
static __declspec(noinline) FT_Long sub_0000000140962BD0(FT_Long a_, FT_Long b_, FT_Long c_)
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

// the same, inlined in MUL, where the divisor is a constant
static __forceinline FT_Long FT_MulDiv(FT_Long a_, FT_Long b_, FT_Long c_)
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

static __forceinline void Direct_Move(TT_ExecContext exc, TT_GlyphZone zone, FT_UShort point, FT_F26Dot6 distance)
{
  FT_F26Dot6  v;

  v = exc->GS.freeVector.x;

  if ( v != 0 )
  {

    /* Exception to the post-IUP curfew: Allow the x component of */
    /* diagonal moves, but only post-IUP.  DejaVu tries to adjust */
    /* diagonal stems like on `Z' and `z' post-IUP.               */
    if ( SUBPIXEL_HINTING_MINIMAL && !exc->backward_compatibility )
      zone->cur[point].x = ADD_LONG( zone->cur[point].x,
                                     sub_0000000140962BD0( distance,
                                                v,
                                                exc->F_dot_P ) );
    else

    if ( NO_SUBPIXEL_HINTING )
      zone->cur[point].x = ADD_LONG( zone->cur[point].x,
                                     sub_0000000140962BD0( distance,
                                                v,
                                                exc->F_dot_P ) );

    zone->tags[point] |= FT_CURVE_TAG_TOUCH_X;
  }

  v = exc->GS.freeVector.y;

  if ( v != 0 )
  {
    if ( !( SUBPIXEL_HINTING_MINIMAL    &&
            exc->backward_compatibility &&
            exc->iupx_called            &&
            exc->iupy_called            ) )
      zone->cur[point].y = ADD_LONG( zone->cur[point].y,
                                     sub_0000000140962BD0( distance,
                                                v,
                                                exc->F_dot_P ) );

    zone->tags[point] |= FT_CURVE_TAG_TOUCH_Y;
  }
}

static __forceinline void Direct_Move_Orig(TT_ExecContext exc, TT_GlyphZone zone, FT_UShort point, FT_F26Dot6 distance)
{
  FT_F26Dot6  v;

  v = exc->GS.freeVector.x;

  if ( v != 0 )
    zone->org[point].x = ADD_LONG( zone->org[point].x,
                                   sub_0000000140962BD0( distance,
                                              v,
                                              exc->F_dot_P ) );

  v = exc->GS.freeVector.y;

  if ( v != 0 )
    zone->org[point].y = ADD_LONG( zone->org[point].y,
                                   sub_0000000140962BD0( distance,
                                              v,
                                              exc->F_dot_P ) );
}

static __forceinline void Direct_Move_X(TT_ExecContext exc, TT_GlyphZone zone, FT_UShort point, FT_F26Dot6 distance)
{

  if ( SUBPIXEL_HINTING_MINIMAL && !exc->backward_compatibility )
    zone->cur[point].x = ADD_LONG( zone->cur[point].x, distance );
  else

  if ( NO_SUBPIXEL_HINTING )
    zone->cur[point].x = ADD_LONG( zone->cur[point].x, distance );

  zone->tags[point]  |= FT_CURVE_TAG_TOUCH_X;
}

static __forceinline void Direct_Move_Orig_X(TT_ExecContext exc, TT_GlyphZone zone, FT_UShort point, FT_F26Dot6 distance)
{
  FT_UNUSED( exc );

  zone->org[point].x = ADD_LONG( zone->org[point].x, distance );
}

static __forceinline void Direct_Move_Y(TT_ExecContext exc, TT_GlyphZone zone, FT_UShort point, FT_F26Dot6 distance)
{
  FT_UNUSED( exc );

  if ( !( SUBPIXEL_HINTING_MINIMAL             &&
          exc->backward_compatibility          &&
          exc->iupx_called && exc->iupy_called ) )
    zone->cur[point].y = ADD_LONG( zone->cur[point].y, distance );

  zone->tags[point] |= FT_CURVE_TAG_TOUCH_Y;
}

static __forceinline void Direct_Move_Orig_Y(TT_ExecContext exc, TT_GlyphZone zone, FT_UShort point, FT_F26Dot6 distance)
{
  FT_UNUSED( exc );

  zone->org[point].y = ADD_LONG( zone->org[point].y, distance );
}

// Compute_Funcs
// 0x000000014099B090
static __declspec(noinline) void sub_000000014099B090(TT_ExecContext exc)
{
  if ( exc->GS.freeVector.x == 0x4000 )
    exc->F_dot_P = exc->GS.projVector.x;
  else if ( exc->GS.freeVector.y == 0x4000 )
    exc->F_dot_P = exc->GS.projVector.y;
  else
    exc->F_dot_P =
      ( (FT_Long)exc->GS.projVector.x * exc->GS.freeVector.x +
        (FT_Long)exc->GS.projVector.y * exc->GS.freeVector.y ) >> 14;

  if ( exc->GS.projVector.x == 0x4000 )
    exc->func_project = (TT_Project_Func)Project_x;
  else if ( exc->GS.projVector.y == 0x4000 )
    exc->func_project = (TT_Project_Func)Project_y;
  else
    exc->func_project = (TT_Project_Func)Project;

  if ( exc->GS.dualVector.x == 0x4000 )
    exc->func_dualproj = (TT_Project_Func)Project_x;
  else if ( exc->GS.dualVector.y == 0x4000 )
    exc->func_dualproj = (TT_Project_Func)Project_y;
  else
    exc->func_dualproj = (TT_Project_Func)Dual_Project;

  exc->func_move      = (TT_Move_Func)Direct_Move;
  exc->func_move_orig = (TT_Move_Func)Direct_Move_Orig;

  if ( exc->F_dot_P == 0x4000L )
  {
    if ( exc->GS.freeVector.x == 0x4000 )
    {
      exc->func_move      = (TT_Move_Func)Direct_Move_X;
      exc->func_move_orig = (TT_Move_Func)Direct_Move_Orig_X;
    }
    else if ( exc->GS.freeVector.y == 0x4000 )
    {
      exc->func_move      = (TT_Move_Func)Direct_Move_Y;
      exc->func_move_orig = (TT_Move_Func)Direct_Move_Orig_Y;
    }
  }

  /* at small sizes, F_dot_P can become too small, resulting   */
  /* in overflows and `spikes' in a number of glyphs like `w'. */

  if ( FT_ABS( exc->F_dot_P ) < 0x400L )
    exc->F_dot_P = 0x4000L;

  /* Disable cached aspect ratio */
  exc->tt_metrics.ratio = 0;
}

// Round_None
// 0x000000014099AC40
static __declspec(noinline) FT_F26Dot6 sub_000000014099AC40(TT_ExecContext exc, FT_F26Dot6 distance, FT_F26Dot6 compensation)
{
  FT_F26Dot6  val;

  FT_UNUSED( exc );

  if ( distance >= 0 )
  {
    val = ADD_LONG( distance, compensation );
    if ( val < 0 )
      val = 0;
  }
  else
  {
    val = SUB_LONG( distance, compensation );
    if ( val > 0 )
      val = 0;
  }
  return val;
}

// Round_To_Grid
// 0x000000014099AC60
static __declspec(noinline) FT_F26Dot6 sub_000000014099AC60(TT_ExecContext exc, FT_F26Dot6 distance, FT_F26Dot6 compensation)
{
  FT_F26Dot6  val;

  FT_UNUSED( exc );

  if ( distance >= 0 )
  {
    val = FT_PIX_ROUND_LONG( ADD_LONG( distance, compensation ) );
    if ( val < 0 )
      val = 0;
  }
  else
  {
    val = NEG_LONG( FT_PIX_ROUND_LONG( SUB_LONG( compensation,
                                                 distance ) ) );
    if ( val > 0 )
      val = 0;
  }

  return val;
}

// Round_Up_To_Grid
// 0x000000014099AD00
static __declspec(noinline) FT_F26Dot6 sub_000000014099AD00(TT_ExecContext exc, FT_F26Dot6 distance, FT_F26Dot6 compensation)
{
  FT_F26Dot6  val;

  FT_UNUSED( exc );

  if ( distance >= 0 )
  {
    val = FT_PIX_CEIL_LONG( ADD_LONG( distance, compensation ) );
    if ( val < 0 )
      val = 0;
  }
  else
  {
    val = NEG_LONG( FT_PIX_CEIL_LONG( SUB_LONG( compensation,
                                                distance ) ) );
    if ( val > 0 )
      val = 0;
  }

  return val;
}

// Round_Down_To_Grid
// 0x000000014099ACD0
static __declspec(noinline) FT_F26Dot6 sub_000000014099ACD0(TT_ExecContext exc, FT_F26Dot6 distance, FT_F26Dot6 compensation)
{
  FT_F26Dot6  val;

  FT_UNUSED( exc );

  if ( distance >= 0 )
  {
    val = FT_PIX_FLOOR( ADD_LONG( distance, compensation ) );
    if ( val < 0 )
      val = 0;
  }
  else
  {
    val = NEG_LONG( FT_PIX_FLOOR( SUB_LONG( compensation, distance ) ) );
    if ( val > 0 )
      val = 0;
  }

  return val;
}

// Round_To_Half_Grid
// 0x000000014099ACA0
static __declspec(noinline) FT_F26Dot6 sub_000000014099ACA0(TT_ExecContext exc, FT_F26Dot6 distance, FT_F26Dot6 compensation)
{
  FT_F26Dot6  val;

  FT_UNUSED( exc );

  if ( distance >= 0 )
  {
    val = ADD_LONG( FT_PIX_FLOOR( ADD_LONG( distance, compensation ) ),
                    32 );
    if ( val < 0 )
      val = 32;
  }
  else
  {
    val = NEG_LONG( ADD_LONG( FT_PIX_FLOOR( SUB_LONG( compensation,
                                                      distance ) ),
                              32 ) );
    if ( val > 0 )
      val = -32;
  }

  return val;
}

// Round_To_Double_Grid
// 0x000000014099AD40
static __declspec(noinline) FT_F26Dot6 sub_000000014099AD40(TT_ExecContext exc, FT_F26Dot6 distance, FT_F26Dot6 compensation)
{
  FT_F26Dot6  val;

  FT_UNUSED( exc );

  if ( distance >= 0 )
  {
    val = FT_PAD_ROUND_LONG( ADD_LONG( distance, compensation ), 32 );
    if ( val < 0 )
      val = 0;
  }
  else
  {
    val = NEG_LONG( FT_PAD_ROUND_LONG( SUB_LONG( compensation, distance ),
                                       32 ) );
    if ( val > 0 )
      val = 0;
  }

  return val;
}

// Round_Super
// 0x000000014099AD80
static __declspec(noinline) FT_F26Dot6 sub_000000014099AD80(TT_ExecContext exc, FT_F26Dot6 distance, FT_F26Dot6 compensation)
{
  FT_F26Dot6  val;

  if ( distance >= 0 )
  {
    val = ADD_LONG( distance,
                    exc->threshold - exc->phase + compensation ) &
            -exc->period;
    val = ADD_LONG( val, exc->phase );
    if ( val < 0 )
      val = exc->phase;
  }
  else
  {
    val = NEG_LONG( SUB_LONG( exc->threshold - exc->phase + compensation,
                              distance ) &
                      -exc->period );
    val = SUB_LONG( val, exc->phase );
    if ( val > 0 )
      val = -exc->phase;
  }

  return val;
}

// Round_Super_45
// 0x000000014099ADD0
static __declspec(noinline) FT_F26Dot6 sub_000000014099ADD0(TT_ExecContext exc, FT_F26Dot6 distance, FT_F26Dot6 compensation)
{
  FT_F26Dot6  val;

  if ( distance >= 0 )
  {
    val = ( ADD_LONG( distance,
                      exc->threshold - exc->phase + compensation ) /
              exc->period ) * exc->period;
    val = ADD_LONG( val, exc->phase );
    if ( val < 0 )
      val = exc->phase;
  }
  else
  {
    val = NEG_LONG( ( SUB_LONG( exc->threshold - exc->phase + compensation,
                                distance ) /
                        exc->period ) * exc->period );
    val = SUB_LONG( val, exc->phase );
    if ( val > 0 )
      val = -exc->phase;
  }

  return val;
}

static __forceinline void Compute_Round(TT_ExecContext exc, FT_Byte round_mode)
{
  switch ( round_mode )
  {
  case TT_Round_Off:
    exc->func_round = (TT_Round_Func)sub_000000014099AC40;
    break;

  case TT_Round_To_Grid:
    exc->func_round = (TT_Round_Func)sub_000000014099AC60;
    break;

  case TT_Round_Up_To_Grid:
    exc->func_round = (TT_Round_Func)sub_000000014099AD00;
    break;

  case TT_Round_Down_To_Grid:
    exc->func_round = (TT_Round_Func)sub_000000014099ACD0;
    break;

  case TT_Round_To_Half_Grid:
    exc->func_round = (TT_Round_Func)sub_000000014099ACA0;
    break;

  case TT_Round_To_Double_Grid:
    exc->func_round = (TT_Round_Func)sub_000000014099AD40;
    break;

  case TT_Round_Super:
    exc->func_round = (TT_Round_Func)sub_000000014099AD80;
    break;

  case TT_Round_Super_45:
    exc->func_round = (TT_Round_Func)sub_000000014099ADD0;
    break;
  }
}

static __forceinline void Ins_SxyTCA(TT_ExecContext exc)
{
  FT_Short  AA, BB;

  FT_Byte  opcode = exc->opcode;

  AA = (FT_Short)( ( opcode & 1 ) << 14 );
  BB = (FT_Short)( AA ^ 0x4000 );

  if ( opcode < 4 )
  {
    exc->GS.projVector.x = AA;
    exc->GS.projVector.y = BB;

    exc->GS.dualVector.x = AA;
    exc->GS.dualVector.y = BB;
  }

  if ( ( opcode & 2 ) == 0 )
  {
    exc->GS.freeVector.x = AA;
    exc->GS.freeVector.y = BB;
  }

  sub_000000014099B090( exc );
}

// FT_Vector_NormLen
// 0x0000000140962C70
static __declspec(noinline) FT_UInt32 sub_0000000140962C70(FT_Vector* vector)
{
  FT_Int32   x_ = vector->x;
  FT_Int32   y_ = vector->y;
  FT_Int32   b, z;
  FT_UInt32  x, y, u, v, l;
  FT_Int     sx = 1, sy = 1, shift;

  x = (FT_UInt32)x_;
  y = (FT_UInt32)y_;

  FT_MOVE_SIGN( x_, x, sx );
  FT_MOVE_SIGN( y_, y, sy );

  /* trivial cases */
  if ( x == 0 )
  {
    if ( y > 0 )
      vector->y = sy * 0x10000;
    return y;
  }
  else if ( y == 0 )
  {
    if ( x > 0 )
      vector->x = sx * 0x10000;
    return x;
  }

  /* Estimate length and prenormalize by shifting so that */
  /* the new approximate length is between 2/3 and 4/3.   */
  /* The magic constant 0xAAAAAAAAUL (2/3 of 2^32) helps  */
  /* achieve this in 16.16 fixed-point representation.    */
  l = x > y ? x + ( y >> 1 )
            : y + ( x >> 1 );

  shift  = 31 - FT_MSB( l );
  shift -= 15 + ( l >= ( 0xAAAAAAAAUL >> shift ) );

  if ( shift > 0 )
  {
    x <<= shift;
    y <<= shift;

    /* re-estimate length for tiny vectors */
    l = x > y ? x + ( y >> 1 )
              : y + ( x >> 1 );
  }
  else
  {
    x >>= -shift;
    y >>= -shift;
    l >>= -shift;
  }

  /* lower linear approximation for reciprocal length minus one */
  b = 0x10000 - (FT_Int32)l;

  x_ = (FT_Int32)x;
  y_ = (FT_Int32)y;

  /* Newton's iterations */
  do
  {
    u = (FT_UInt32)( x_ + ( x_ * b >> 16 ) );
    v = (FT_UInt32)( y_ + ( y_ * b >> 16 ) );

    /* Normalized squared length in the parentheses approaches 2^32. */
    /* On two's complement systems, converting to signed gives the   */
    /* difference with 2^32 even if the expression wraps around.     */
    z = -(FT_Int32)( u * u + v * v ) / 0x200;
    z = z * ( ( 0x10000 + b ) >> 8 ) / 0x10000;

    b += z;

  } while ( z > 0 );

  vector->x = sx < 0 ? -(FT_Pos)u : (FT_Pos)u;
  vector->y = sy < 0 ? -(FT_Pos)v : (FT_Pos)v;

  /* Conversion to signed helps to recover from likely wrap around */
  /* in calculating the prenormalized length, because it gives the */
  /* correct difference with 2^32 on two's complement systems.     */
  l = (FT_UInt32)( 0x10000 + (FT_Int32)( u * x + v * y ) / 0x10000 );
  if ( shift > 0 )
    l = ( l + ( 1 << ( shift - 1 ) ) ) >> shift;
  else
    l <<= -shift;

  return l;
}

static __forceinline FT_Bool Normalize(FT_F26Dot6 Vx, FT_F26Dot6 Vy, FT_UnitVector* R)
{
  FT_Vector V;

  if ( Vx == 0 && Vy == 0 )
  {
    /* XXX: UNDOCUMENTED! It seems that it is possible to try   */
    /*      to normalize the vector (0,0).  Return immediately. */
    return SUCCESS;
  }

  V.x = Vx;
  V.y = Vy;

  sub_0000000140962C70( &V );

  R->x = (FT_F2Dot14)( V.x / 4 );
  R->y = (FT_F2Dot14)( V.y / 4 );

  return SUCCESS;
}

// Ins_SxVTL
// 0x000000014099B2A0
static __declspec(noinline) FT_Bool sub_000000014099B2A0(TT_ExecContext exc, FT_UShort aIdx1, FT_UShort aIdx2, FT_UnitVector* Vec)
{
  FT_Long     A, B, C;
  FT_Vector*  p1;
  FT_Vector*  p2;

  FT_Byte  opcode = exc->opcode;

  if ( BOUNDS( aIdx1, exc->zp2.n_points ) ||
       BOUNDS( aIdx2, exc->zp1.n_points ) )
  {
    if ( exc->pedantic_hinting )
      exc->error = FT_Err_Invalid_Reference;
    return FAILURE;
  }

  p1 = exc->zp1.cur + aIdx2;
  p2 = exc->zp2.cur + aIdx1;

  A = SUB_LONG( p1->x, p2->x );
  B = SUB_LONG( p1->y, p2->y );

  /* If p1 == p2, SPvTL and SFvTL behave the same as */
  /* SPvTCA[X] and SFvTCA[X], respectively.          */
  /*                                                 */
  /* Confirmed by Greg Hitchcock.                    */

  if ( A == 0 && B == 0 )
  {
    A      = 0x4000;
    opcode = 0;
  }

  if ( ( opcode & 1 ) != 0 )
  {
    C = B;   /* counter clockwise rotation */
    B = A;
    A = NEG_LONG( C );
  }

  Normalize( A, B, Vec );

  return SUCCESS;
}

static __forceinline void Ins_SPVTL(TT_ExecContext exc, FT_Long* args)
{
  if ( sub_000000014099B2A0( exc,
                  (FT_UShort)args[1],
                  (FT_UShort)args[0],
                  &exc->GS.projVector ) == SUCCESS )
  {
    exc->GS.dualVector = exc->GS.projVector;
    sub_000000014099B090( exc );
  }
}

static __forceinline void Ins_SFVTL(TT_ExecContext exc, FT_Long* args)
{
  if ( sub_000000014099B2A0( exc,
                  (FT_UShort)args[1],
                  (FT_UShort)args[0],
                  &exc->GS.freeVector ) == SUCCESS )
  {
    sub_000000014099B090( exc );
  }
}

static __forceinline void Ins_SPVFS(TT_ExecContext exc, FT_Long* args)
{
  FT_Short  S;
  FT_Long   X, Y;

  /* Only use low 16bits, then sign extend */
  S = (FT_Short)args[1];
  Y = (FT_Long)S;
  S = (FT_Short)args[0];
  X = (FT_Long)S;

  Normalize( X, Y, &exc->GS.projVector );

  exc->GS.dualVector = exc->GS.projVector;
  sub_000000014099B090( exc );
}

static __forceinline void Ins_SFVFS(TT_ExecContext exc, FT_Long* args)
{
  FT_Short  S;
  FT_Long   X, Y;

  /* Only use low 16bits, then sign extend */
  S = (FT_Short)args[1];
  Y = (FT_Long)S;
  S = (FT_Short)args[0];
  X = S;

  Normalize( X, Y, &exc->GS.freeVector );
  sub_000000014099B090( exc );
}

static __forceinline void Ins_GPV(TT_ExecContext exc, FT_Long* args)
{
  args[0] = exc->GS.projVector.x;
  args[1] = exc->GS.projVector.y;
}

static __forceinline void Ins_GFV(TT_ExecContext exc, FT_Long* args)
{
  args[0] = exc->GS.freeVector.x;
  args[1] = exc->GS.freeVector.y;
}

static __forceinline void Ins_SFVTPV(TT_ExecContext exc)
{
  exc->GS.freeVector = exc->GS.projVector;
  sub_000000014099B090( exc );
}

// Ins_ISECT
void sub_000000014099C7C0(TT_ExecContext exc, FT_Long* args);   // 0x000000014099C7C0


static __forceinline void Ins_SRP0(TT_ExecContext exc, FT_Long* args)
{
  exc->GS.rp0 = (FT_UShort)args[0];
}

static __forceinline void Ins_SRP1(TT_ExecContext exc, FT_Long* args)
{
  exc->GS.rp1 = (FT_UShort)args[0];
}

static __forceinline void Ins_SRP2(TT_ExecContext exc, FT_Long* args)
{
  exc->GS.rp2 = (FT_UShort)args[0];
}

static __forceinline void Ins_SZP0(TT_ExecContext exc, FT_Long* args)
{
  switch ( (FT_Int)args[0] )
  {
  case 0:
    exc->zp0 = exc->twilight;
    break;

  case 1:
    exc->zp0 = exc->pts;
    break;

  default:
    if ( exc->pedantic_hinting )
      exc->error = FT_Err_Invalid_Reference;
    return;
  }

  exc->GS.gep0 = (FT_UShort)args[0];
}

static __forceinline void Ins_SZP1(TT_ExecContext exc, FT_Long* args)
{
  switch ( (FT_Int)args[0] )
  {
  case 0:
    exc->zp1 = exc->twilight;
    break;

  case 1:
    exc->zp1 = exc->pts;
    break;

  default:
    if ( exc->pedantic_hinting )
      exc->error = FT_Err_Invalid_Reference;
    return;
  }

  exc->GS.gep1 = (FT_UShort)args[0];
}

static __forceinline void Ins_SZP2(TT_ExecContext exc, FT_Long* args)
{
  switch ( (FT_Int)args[0] )
  {
  case 0:
    exc->zp2 = exc->twilight;
    break;

  case 1:
    exc->zp2 = exc->pts;
    break;

  default:
    if ( exc->pedantic_hinting )
      exc->error = FT_Err_Invalid_Reference;
    return;
  }

  exc->GS.gep2 = (FT_UShort)args[0];
}

static __forceinline void Ins_SZPS(TT_ExecContext exc, FT_Long* args)
{
  switch ( (FT_Int)args[0] )
  {
  case 0:
    exc->zp0 = exc->twilight;
    break;

  case 1:
    exc->zp0 = exc->pts;
    break;

  default:
    if ( exc->pedantic_hinting )
      exc->error = FT_Err_Invalid_Reference;
    return;
  }

  exc->zp1 = exc->zp0;
  exc->zp2 = exc->zp0;

  exc->GS.gep0 = (FT_UShort)args[0];
  exc->GS.gep1 = (FT_UShort)args[0];
  exc->GS.gep2 = (FT_UShort)args[0];
}

static __forceinline void Ins_SLOOP(TT_ExecContext exc, FT_Long* args)
{
  if ( args[0] < 0 )
    exc->error = FT_Err_Bad_Argument;
  else
  {
    /* we heuristically limit the number of loops to 16 bits */
    exc->GS.loop = args[0] > 0xFFFFL ? 0xFFFFL : args[0];
  }
}

static __forceinline void Ins_RTG(TT_ExecContext exc)
{
  exc->GS.round_state = TT_Round_To_Grid;
  exc->func_round     = (TT_Round_Func)sub_000000014099AC60;
}

static __forceinline void Ins_RTHG(TT_ExecContext exc)
{
  exc->GS.round_state = TT_Round_To_Half_Grid;
  exc->func_round     = (TT_Round_Func)sub_000000014099ACA0;
}

static __forceinline void Ins_SMD(TT_ExecContext exc, FT_Long* args)
{
  exc->GS.minimum_distance = args[0];
}

// SkipCode
// 0x000000014099B200
static __declspec(noinline) FT_Bool sub_000000014099B200(TT_ExecContext exc)
{
  exc->IP += exc->length;

  if ( exc->IP < exc->codeSize )
  {
    exc->opcode = exc->code[exc->IP];

    exc->length = g_000000014158E020[exc->opcode];
    if ( exc->length < 0 )
    {
      if ( exc->IP + 1 >= exc->codeSize )
        goto Fail_Overflow;
      exc->length = 2 - exc->length * exc->code[exc->IP + 1];
    }

    if ( exc->IP + exc->length <= exc->codeSize )
      return SUCCESS;
  }

Fail_Overflow:
  exc->error = FT_Err_Code_Overflow;
  return FAILURE;
}

static __forceinline void Ins_ELSE(TT_ExecContext exc)
{
  FT_Int  nIfs;

  nIfs = 1;

  do
  {
    if ( sub_000000014099B200( exc ) == FAILURE )
      return;

    switch ( exc->opcode )
    {
    case 0x58:    /* IF */
      nIfs++;
      break;

    case 0x59:    /* EIF */
      nIfs--;
      break;
    }
  } while ( nIfs != 0 );
}

static __forceinline void Ins_JMPR(TT_ExecContext exc, FT_Long* args)
{
  if ( args[0] == 0 && exc->args == 0 )
  {
    exc->error = FT_Err_Bad_Argument;
    return;
  }

  exc->IP += args[0];
  if ( exc->IP < 0                                             ||
       ( exc->callTop > 0                                    &&
         exc->IP > exc->callStack[exc->callTop - 1].Def->end ) )
  {
    exc->error = FT_Err_Bad_Argument;
    return;
  }

  exc->step_ins = FALSE;

  if ( args[0] < 0 )
  {
    if ( ++exc->neg_jump_counter > exc->neg_jump_counter_max )
      exc->error = FT_Err_Execution_Too_Long;
  }
}

static __forceinline void Ins_SCVTCI(TT_ExecContext exc, FT_Long* args)
{
  exc->GS.control_value_cutin = (FT_F26Dot6)args[0];
}

static __forceinline void Ins_SSWCI(TT_ExecContext exc, FT_Long* args)
{
  exc->GS.single_width_cutin = (FT_F26Dot6)args[0];
}

static __forceinline void Ins_SSW(TT_ExecContext exc, FT_Long* args)
{
  exc->GS.single_width_value = FT_MulFix( args[0],
                                          exc->tt_metrics.scale );
}

static __forceinline void Ins_DUP(FT_Long* args)
{
  args[1] = args[0];
}

static __forceinline void Ins_POP(void)
{
  /* nothing to do */
}

static __forceinline void Ins_CLEAR(TT_ExecContext exc)
{
  exc->new_top = 0;
}

static __forceinline void Ins_SWAP(FT_Long* args)
{
  FT_Long  L;

  L       = args[0];
  args[0] = args[1];
  args[1] = L;
}

static __forceinline void Ins_DEPTH(TT_ExecContext exc, FT_Long* args)
{
  args[0] = exc->top;
}

static __forceinline void Ins_CINDEX(TT_ExecContext exc, FT_Long* args)
{
  FT_Long  L;

  L = args[0];

  if ( L <= 0 || L > exc->args )
  {
    if ( exc->pedantic_hinting )
      exc->error = FT_Err_Invalid_Reference;
    args[0] = 0;
  }
  else
    args[0] = exc->stack[exc->args - L];
}

static __forceinline void Ins_MINDEX(TT_ExecContext exc, FT_Long* args)
{
  FT_Long  L, K;

  L = args[0];

  if ( L <= 0 || L > exc->args )
  {
    if ( exc->pedantic_hinting )
      exc->error = FT_Err_Invalid_Reference;
  }
  else
  {
    K = exc->stack[exc->args - L];

    FT_ARRAY_MOVE( &exc->stack[exc->args - L    ],
                   &exc->stack[exc->args - L + 1],
                   ( L - 1 ) );

    exc->stack[exc->args - 1] = K;
  }
}

static __forceinline void Ins_ALIGNPTS(TT_ExecContext exc, FT_Long* args)
{
  FT_UShort   p1, p2;
  FT_F26Dot6  distance;

  p1 = (FT_UShort)args[0];
  p2 = (FT_UShort)args[1];

  if ( BOUNDS( p1, exc->zp1.n_points ) ||
       BOUNDS( p2, exc->zp0.n_points ) )
  {
    if ( exc->pedantic_hinting )
      exc->error = FT_Err_Invalid_Reference;
    return;
  }

  distance = PROJECT( exc->zp0.cur + p2, exc->zp1.cur + p1 ) / 2;

  exc->func_move( exc, &exc->zp1, p1, distance );
  exc->func_move( exc, &exc->zp0, p2, NEG_LONG( distance ) );
}

static __forceinline FT_Bool Ins_Goto_CodeRange(TT_ExecContext exc, FT_Int aRange, FT_Long aIP)
{
  TT_CodeRange*  range;

  if ( aRange < 1 || aRange > 3 )
  {
    exc->error = FT_Err_Bad_Argument;
    return FAILURE;
  }

  range = &exc->codeRangeTable[aRange - 1];

  if ( !range->base )     /* invalid coderange */
  {
    exc->error = FT_Err_Invalid_CodeRange;
    return FAILURE;
  }

  /* NOTE: Because the last instruction of a program may be a CALL */
  /*       which will return to the first byte *after* the code    */
  /*       range, we test for aIP <= Size, instead of aIP < Size.  */

  if ( aIP > range->size )
  {
    exc->error = FT_Err_Code_Overflow;
    return FAILURE;
  }

  exc->code     = range->base;
  exc->codeSize = range->size;
  exc->IP       = aIP;
  exc->curRange = aRange;

  return SUCCESS;
}

// Ins_UNKNOWN
// 0x000000014099D510
static __declspec(noinline) void sub_000000014099D510(TT_ExecContext exc)
{
  TT_DefRecord*  def   = exc->IDefs;
  TT_DefRecord*  limit = def + exc->numIDefs;

  for ( ; def < limit; def++ )
  {
    if ( (FT_Byte)def->opc == exc->opcode && def->active )
    {
      TT_CallRec*  call;

      if ( exc->callTop >= exc->callSize )
      {
        exc->error = FT_Err_Stack_Overflow;
        return;
      }

      call = exc->callStack + exc->callTop++;

      call->Caller_Range = exc->curRange;
      call->Caller_IP    = exc->IP + 1;
      call->Cur_Count    = 1;
      call->Def          = def;

      Ins_Goto_CodeRange( exc, def->range, def->start );

      exc->step_ins = FALSE;
      return;
    }
  }

  exc->error = FT_Err_Invalid_Opcode;
}

static __forceinline void Ins_UTP(TT_ExecContext exc, FT_Long* args)
{
  FT_UShort  point;
  FT_Byte    mask;

  point = (FT_UShort)args[0];

  if ( BOUNDS( point, exc->zp0.n_points ) )
  {
    if ( exc->pedantic_hinting )
      exc->error = FT_Err_Invalid_Reference;
    return;
  }

  mask = 0xFF;

  if ( exc->GS.freeVector.x != 0 )
    mask &= ~FT_CURVE_TAG_TOUCH_X;

  if ( exc->GS.freeVector.y != 0 )
    mask &= ~FT_CURVE_TAG_TOUCH_Y;

  exc->zp0.tags[point] &= mask;
}

static __forceinline void Ins_LOOPCALL(TT_ExecContext exc, FT_Long* args)
{
  FT_ULong       F;
  TT_CallRec*    pCrec;
  TT_DefRecord*  def;

  /* first of all, check the index */
  F = (FT_ULong)args[1];
  if ( BOUNDSL( F, exc->maxFunc + 1 ) )
    goto Fail;

  /* Except for some old Apple fonts, all functions in a TrueType */
  /* font are defined in increasing order, starting from 0.  This */
  /* means that we normally have                                  */
  /*                                                              */
  /*    exc->maxFunc+1 == exc->numFDefs                           */
  /*    exc->FDefs[n].opc == n for n in 0..exc->maxFunc           */
  /*                                                              */
  /* If this isn't true, we need to look up the function table.   */

  def = exc->FDefs + F;
  if ( exc->maxFunc + 1 != exc->numFDefs || def->opc != F )
  {
    /* look up the FDefs table */
    TT_DefRecord*  limit;

    def   = exc->FDefs;
    limit = def + exc->numFDefs;

    while ( def < limit && def->opc != F )
      def++;

    if ( def == limit )
      goto Fail;
  }

  /* check that the function is active */
  if ( !def->active )
    goto Fail;

  /* check stack */
  if ( exc->callTop >= exc->callSize )
  {
    exc->error = FT_Err_Stack_Overflow;
    return;
  }

  if ( args[0] > 0 )
  {
    pCrec = exc->callStack + exc->callTop;

    pCrec->Caller_Range = exc->curRange;
    pCrec->Caller_IP    = exc->IP + 1;
    pCrec->Cur_Count    = (FT_Int)args[0];
    pCrec->Def          = def;

    exc->callTop++;

    Ins_Goto_CodeRange( exc, def->range, def->start );

    exc->step_ins = FALSE;

    exc->loopcall_counter += (FT_ULong)args[0];
    if ( exc->loopcall_counter > exc->loopcall_counter_max )
      exc->error = FT_Err_Execution_Too_Long;
  }

  return;

Fail:
  exc->error = FT_Err_Invalid_Reference;
}

static __forceinline void Ins_CALL(TT_ExecContext exc, FT_Long* args)
{
  FT_ULong       F;
  TT_CallRec*    pCrec;
  TT_DefRecord*  def;

  /* first of all, check the index */

  F = (FT_ULong)args[0];
  if ( BOUNDSL( F, exc->maxFunc + 1 ) )
    goto Fail;

  /* Except for some old Apple fonts, all functions in a TrueType */
  /* font are defined in increasing order, starting from 0.  This */
  /* means that we normally have                                  */
  /*                                                              */
  /*    exc->maxFunc+1 == exc->numFDefs                           */
  /*    exc->FDefs[n].opc == n for n in 0..exc->maxFunc           */
  /*                                                              */
  /* If this isn't true, we need to look up the function table.   */

  def = exc->FDefs + F;
  if ( exc->maxFunc + 1 != exc->numFDefs || def->opc != F )
  {
    /* look up the FDefs table */
    TT_DefRecord*  limit;

    def   = exc->FDefs;
    limit = def + exc->numFDefs;

    while ( def < limit && def->opc != F )
      def++;

    if ( def == limit )
      goto Fail;
  }

  /* check that the function is active */
  if ( !def->active )
    goto Fail;

  /* check the call stack */
  if ( exc->callTop >= exc->callSize )
  {
    exc->error = FT_Err_Stack_Overflow;
    return;
  }

  pCrec = exc->callStack + exc->callTop;

  pCrec->Caller_Range = exc->curRange;
  pCrec->Caller_IP    = exc->IP + 1;
  pCrec->Cur_Count    = 1;
  pCrec->Def          = def;

  exc->callTop++;

  Ins_Goto_CodeRange( exc, def->range, def->start );

  exc->step_ins = FALSE;

  return;

Fail:
  exc->error = FT_Err_Invalid_Reference;
}

static __forceinline void Ins_FDEF(TT_ExecContext exc, FT_Long* args)
{
  FT_ULong       n;
  TT_DefRecord*  rec;
  TT_DefRecord*  limit;

  /* FDEF is only allowed in `prep' or `fpgm' */
  if ( exc->curRange == tt_coderange_glyph )
  {
    exc->error = FT_Err_DEF_In_Glyf_Bytecode;
    return;
  }

  /* some font programs are broken enough to redefine functions! */
  /* We will then parse the current table.                       */

  rec   = exc->FDefs;
  limit = rec + exc->numFDefs;
  n     = (FT_ULong)args[0];

  for ( ; rec < limit; rec++ )
  {
    if ( rec->opc == n )
      break;
  }

  if ( rec == limit )
  {
    /* check that there is enough room for new functions */
    if ( exc->numFDefs >= exc->maxFDefs )
    {
      exc->error = FT_Err_Too_Many_Function_Defs;
      return;
    }
    exc->numFDefs++;
  }

  /* Although FDEF takes unsigned 32-bit integer,  */
  /* func # must be within unsigned 16-bit integer */
  if ( n > 0xFFFFU )
  {
    exc->error = FT_Err_Too_Many_Function_Defs;
    return;
  }

  rec->range          = exc->curRange;
  rec->opc            = (FT_UInt16)n;
  rec->start          = exc->IP + 1;
  rec->active         = TRUE;
  rec->inline_delta   = FALSE;
  rec->sph_fdef_flags = 0x0000;

  if ( n > exc->maxFunc )
    exc->maxFunc = (FT_UInt16)n;

  /* Now skip the whole function definition. */
  /* We don't allow nested IDEFS & FDEFs.    */

  while ( sub_000000014099B200( exc ) == SUCCESS )
  {

    switch ( exc->opcode )
    {
    case 0x89:    /* IDEF */
    case 0x2C:    /* FDEF */
      exc->error = FT_Err_Nested_DEFS;
      return;

    case 0x2D:   /* ENDF */
      rec->end = exc->IP;
      return;
    }
  }
}

static __forceinline void Ins_ENDF(TT_ExecContext exc)
{
  TT_CallRec*  pRec;

  if ( exc->callTop <= 0 )     /* We encountered an ENDF without a call */
  {
    exc->error = FT_Err_ENDF_In_Exec_Stream;
    return;
  }

  exc->callTop--;

  pRec = &exc->callStack[exc->callTop];

  pRec->Cur_Count--;

  exc->step_ins = FALSE;

  if ( pRec->Cur_Count > 0 )
  {
    exc->callTop++;
    exc->IP = pRec->Def->start;
  }
  else
    /* Loop through the current function */
    Ins_Goto_CodeRange( exc, pRec->Caller_Range, pRec->Caller_IP );

  /* Exit the current call frame.                      */

  /* NOTE: If the last instruction of a program is a   */
  /*       CALL or LOOPCALL, the return address is     */
  /*       always out of the code range.  This is a    */
  /*       valid address, and it is why we do not test */
  /*       the result of Ins_Goto_CodeRange() here!    */
}

static __forceinline void Ins_MDAP(TT_ExecContext exc, FT_Long* args)
{
  FT_UShort   point;
  FT_F26Dot6  cur_dist;
  FT_F26Dot6  distance;

  point = (FT_UShort)args[0];

  if ( BOUNDS( point, exc->zp0.n_points ) )
  {
    if ( exc->pedantic_hinting )
      exc->error = FT_Err_Invalid_Reference;
    return;
  }

  if ( ( exc->opcode & 1 ) != 0 )
  {
    cur_dist = FAST_PROJECT( &exc->zp0.cur[point] );
      distance = SUB_LONG(
                   exc->func_round( exc,
                                    cur_dist,
                                    exc->tt_metrics.compensations[0] ),
                   cur_dist );
  }
  else
    distance = 0;

  exc->func_move( exc, &exc->zp0, point, distance );

  exc->GS.rp0 = point;
  exc->GS.rp1 = point;
}

// _iup_worker_interpolate
void sub_000000014099CEF0(IUP_Worker worker, FT_UInt p1, FT_UInt p2, FT_UInt ref1, FT_UInt ref2);   // 0x000000014099CEF0


static __forceinline void _iup_worker_shift(IUP_Worker worker, FT_UInt p1, FT_UInt p2, FT_UInt p)
{
  FT_UInt     i;
  FT_F26Dot6  dx;

  dx = SUB_LONG( worker->curs[p].x, worker->orgs[p].x );
  if ( dx != 0 )
  {
    for ( i = p1; i < p; i++ )
      worker->curs[i].x = ADD_LONG( worker->curs[i].x, dx );

    for ( i = p + 1; i <= p2; i++ )
      worker->curs[i].x = ADD_LONG( worker->curs[i].x, dx );
  }
}

// Ins_IUP
__forceinline void call_14099D130(TT_ExecContext a0) { callee_14099D130::sub_000000014099D130((callee_14099D130::TT_ExecContext)a0); }


static __forceinline FT_Bool Compute_Point_Displacement(TT_ExecContext exc, FT_F26Dot6* x, FT_F26Dot6* y, TT_GlyphZone zone, FT_UShort* refp)
{
  TT_GlyphZoneRec  zp;
  FT_UShort        p;
  FT_F26Dot6       d;

  if ( exc->opcode & 1 )
  {
    zp = exc->zp0;
    p  = exc->GS.rp1;
  }
  else
  {
    zp = exc->zp1;
    p  = exc->GS.rp2;
  }

  if ( BOUNDS( p, zp.n_points ) )
  {
    if ( exc->pedantic_hinting )
      exc->error = FT_Err_Invalid_Reference;
    *refp = 0;
    return FAILURE;
  }

  *zone = zp;
  *refp = p;

  d = PROJECT( zp.cur + p, zp.org + p );

  *x = sub_0000000140962BD0( d, (FT_Long)exc->GS.freeVector.x, exc->F_dot_P );
  *y = sub_0000000140962BD0( d, (FT_Long)exc->GS.freeVector.y, exc->F_dot_P );

  return SUCCESS;
}

static __forceinline void Move_Zp2_Point(TT_ExecContext exc, FT_UShort point, FT_F26Dot6 dx, FT_F26Dot6 dy, FT_Bool touch)
{
  if ( exc->GS.freeVector.x != 0 )
  {
    if ( !( SUBPIXEL_HINTING_MINIMAL    &&
            exc->backward_compatibility ) )
      exc->zp2.cur[point].x = ADD_LONG( exc->zp2.cur[point].x, dx );

    if ( touch )
      exc->zp2.tags[point] |= FT_CURVE_TAG_TOUCH_X;
  }

  if ( exc->GS.freeVector.y != 0 )
  {
    if ( !( SUBPIXEL_HINTING_MINIMAL    &&
            exc->backward_compatibility &&
            exc->iupx_called            &&
            exc->iupy_called            ) )
      exc->zp2.cur[point].y = ADD_LONG( exc->zp2.cur[point].y, dy );

    if ( touch )
      exc->zp2.tags[point] |= FT_CURVE_TAG_TOUCH_Y;
  }
}

// Ins_SHP
// 0x000000014099B6E0
static __declspec(noinline) void sub_000000014099B6E0(TT_ExecContext exc)
{
  TT_GlyphZoneRec  zp;
  FT_UShort        refp;

  FT_F26Dot6       dx, dy;
  FT_UShort        point;

  if ( exc->top < exc->GS.loop )
  {
    if ( exc->pedantic_hinting )
      exc->error = FT_Err_Invalid_Reference;
    goto Fail;
  }

  if ( Compute_Point_Displacement( exc, &dx, &dy, &zp, &refp ) )
    return;

  while ( exc->GS.loop > 0 )
  {
    exc->args--;
    point = (FT_UShort)exc->stack[exc->args];

    if ( BOUNDS( point, exc->zp2.n_points ) )
    {
      if ( exc->pedantic_hinting )
      {
        exc->error = FT_Err_Invalid_Reference;
        return;
      }
    }
    else
      Move_Zp2_Point( exc, point, dx, dy, TRUE );

    exc->GS.loop--;
  }

Fail:
  exc->GS.loop = 1;
  exc->new_top = exc->args;
}

// Ins_SHC
// 0x000000014099B8E0
static __declspec(noinline) void sub_000000014099B8E0(TT_ExecContext exc, FT_Long* args)
{
  TT_GlyphZoneRec  zp;
  FT_UShort        refp;
  FT_F26Dot6       dx, dy;

  FT_Short         contour, bounds;
  FT_UShort        start, limit, i;

  contour = (FT_Short)args[0];
  bounds  = ( exc->GS.gep2 == 0 ) ? 1 : exc->zp2.n_contours;

  if ( BOUNDS( contour, bounds ) )
  {
    if ( exc->pedantic_hinting )
      exc->error = FT_Err_Invalid_Reference;
    return;
  }

  if ( Compute_Point_Displacement( exc, &dx, &dy, &zp, &refp ) )
    return;

  if ( contour == 0 )
    start = 0;
  else
    start = (FT_UShort)( exc->zp2.contours[contour - 1] + 1 -
                         exc->zp2.first_point );

  /* we use the number of points if in the twilight zone */
  if ( exc->GS.gep2 == 0 )
    limit = exc->zp2.n_points;
  else
    limit = (FT_UShort)( exc->zp2.contours[contour] -
                         exc->zp2.first_point + 1 );

  for ( i = start; i < limit; i++ )
  {
    if ( zp.cur != exc->zp2.cur || refp != i )
      Move_Zp2_Point( exc, i, dx, dy, TRUE );
  }
}

// Ins_SHZ
// 0x000000014099BB50
static __declspec(noinline) void sub_000000014099BB50(TT_ExecContext exc, FT_Long* args)
{
  TT_GlyphZoneRec  zp;
  FT_UShort        refp;
  FT_F26Dot6       dx,
                   dy;

  FT_UShort        limit, i;

  if ( BOUNDS( args[0], 2 ) )
  {
    if ( exc->pedantic_hinting )
      exc->error = FT_Err_Invalid_Reference;
    return;
  }

  if ( Compute_Point_Displacement( exc, &dx, &dy, &zp, &refp ) )
    return;

  /* XXX: UNDOCUMENTED! SHZ doesn't move the phantom points.     */
  /*      Twilight zone has no real contours, so use `n_points'. */
  /*      Normal zone's `n_points' includes phantoms, so must    */
  /*      use end of last contour.                               */
  if ( exc->GS.gep2 == 0 )
    limit = (FT_UShort)exc->zp2.n_points;
  else if ( exc->GS.gep2 == 1 && exc->zp2.n_contours > 0 )
    limit = (FT_UShort)( exc->zp2.contours[exc->zp2.n_contours - 1] + 1 );
  else
    limit = 0;

  /* XXX: UNDOCUMENTED! SHZ doesn't touch the points */
  for ( i = 0; i < limit; i++ )
  {
    if ( zp.cur != exc->zp2.cur || refp != i )
      Move_Zp2_Point( exc, i, dx, dy, FALSE );
  }
}

// Ins_SHPIX
// 0x000000014099BD60
static __declspec(noinline) void sub_000000014099BD60(TT_ExecContext exc, FT_Long* args)
{
  FT_F26Dot6  dx, dy;
  FT_UShort   point;
  FT_Bool     in_twilight = FT_BOOL( exc->GS.gep0 == 0 ||
                                     exc->GS.gep1 == 0 ||
                                     exc->GS.gep2 == 0 );

  if ( exc->top < exc->GS.loop + 1 )
  {
    if ( exc->pedantic_hinting )
      exc->error = FT_Err_Invalid_Reference;
    goto Fail;
  }

  dx = TT_MulFix14( args[0], exc->GS.freeVector.x );
  dy = TT_MulFix14( args[0], exc->GS.freeVector.y );

  while ( exc->GS.loop > 0 )
  {
    exc->args--;

    point = (FT_UShort)exc->stack[exc->args];

    if ( BOUNDS( point, exc->zp2.n_points ) )
    {
      if ( exc->pedantic_hinting )
      {
        exc->error = FT_Err_Invalid_Reference;
        return;
      }
    }
    else
    if ( SUBPIXEL_HINTING_MINIMAL    &&
         exc->backward_compatibility )
    {
      /* Special case: allow SHPIX to move points in the twilight zone.  */
      /* Otherwise, treat SHPIX the same as DELTAP.  Unbreaks various    */
      /* fonts such as older versions of Rokkitt and DTL Argo T Light    */
      /* that would glitch severely after calling ALIGNRP after a        */
      /* blocked SHPIX.                                                  */
      if ( in_twilight                                                ||
           ( !( exc->iupx_called && exc->iupy_called )              &&
             ( ( exc->is_composite && exc->GS.freeVector.y != 0 ) ||
               ( exc->zp2.tags[point] & FT_CURVE_TAG_TOUCH_Y )    ) ) )
        Move_Zp2_Point( exc, point, 0, dy, TRUE );
    }
    else
      Move_Zp2_Point( exc, point, dx, dy, TRUE );

    exc->GS.loop--;
  }

Fail:
  exc->GS.loop = 1;
  exc->new_top = exc->args;
}

// Ins_IP
// 0x000000014099CBE0
static __declspec(noinline) void sub_000000014099CBE0(TT_ExecContext exc)
{
  FT_F26Dot6  old_range, cur_range;
  FT_Vector*  orus_base;
  FT_Vector*  cur_base;
  FT_Int      twilight;

  if ( exc->top < exc->GS.loop )
  {
    if ( exc->pedantic_hinting )
      exc->error = FT_Err_Invalid_Reference;
    goto Fail;
  }

  /*
   * We need to deal in a special way with the twilight zone.
   * Otherwise, by definition, the value of exc->twilight.orus[n] is (0,0),
   * for every n.
   */
  twilight = ( exc->GS.gep0 == 0 ||
               exc->GS.gep1 == 0 ||
               exc->GS.gep2 == 0 );

  if ( BOUNDS( exc->GS.rp1, exc->zp0.n_points ) )
  {
    if ( exc->pedantic_hinting )
      exc->error = FT_Err_Invalid_Reference;
    goto Fail;
  }

  if ( twilight )
    orus_base = &exc->zp0.org[exc->GS.rp1];
  else
    orus_base = &exc->zp0.orus[exc->GS.rp1];

  cur_base = &exc->zp0.cur[exc->GS.rp1];

  /* XXX: There are some glyphs in some braindead but popular */
  /*      fonts out there (e.g. [aeu]grave in monotype.ttf)   */
  /*      calling IP[] with bad values of rp[12].             */
  /*      Do something sane when this odd thing happens.      */
  if ( BOUNDS( exc->GS.rp1, exc->zp0.n_points ) ||
       BOUNDS( exc->GS.rp2, exc->zp1.n_points ) )
  {
    old_range = 0;
    cur_range = 0;
  }
  else
  {
    if ( twilight )
      old_range = DUALPROJ( &exc->zp1.org[exc->GS.rp2], orus_base );
    else if ( exc->metrics.x_scale == exc->metrics.y_scale )
      old_range = DUALPROJ( &exc->zp1.orus[exc->GS.rp2], orus_base );
    else
    {
      FT_Vector  vec;

      vec.x = FT_MulFix( SUB_LONG( exc->zp1.orus[exc->GS.rp2].x,
                                   orus_base->x ),
                         exc->metrics.x_scale );
      vec.y = FT_MulFix( SUB_LONG( exc->zp1.orus[exc->GS.rp2].y,
                                   orus_base->y ),
                         exc->metrics.y_scale );

      old_range = FAST_DUALPROJ( &vec );
    }

    cur_range = PROJECT( &exc->zp1.cur[exc->GS.rp2], cur_base );
  }

  for ( ; exc->GS.loop > 0; exc->GS.loop-- )
  {
    FT_UInt     point = (FT_UInt)exc->stack[--exc->args];
    FT_F26Dot6  org_dist, cur_dist, new_dist;

    /* check point bounds */
    if ( BOUNDS( point, exc->zp2.n_points ) )
    {
      if ( exc->pedantic_hinting )
      {
        exc->error = FT_Err_Invalid_Reference;
        return;
      }
      continue;
    }

    if ( twilight )
      org_dist = DUALPROJ( &exc->zp2.org[point], orus_base );
    else if ( exc->metrics.x_scale == exc->metrics.y_scale )
      org_dist = DUALPROJ( &exc->zp2.orus[point], orus_base );
    else
    {
      FT_Vector  vec;

      vec.x = FT_MulFix( SUB_LONG( exc->zp2.orus[point].x,
                                   orus_base->x ),
                         exc->metrics.x_scale );
      vec.y = FT_MulFix( SUB_LONG( exc->zp2.orus[point].y,
                                   orus_base->y ),
                         exc->metrics.y_scale );

      org_dist = FAST_DUALPROJ( &vec );
    }

    cur_dist = PROJECT( &exc->zp2.cur[point], cur_base );

    if ( org_dist )
    {
      if ( old_range )
        new_dist = sub_0000000140962BD0( org_dist, cur_range, old_range );
      else
      {
        /* This is the same as what MS does for the invalid case:  */
        /*                                                         */
        /*   delta = (Original_Pt - Original_RP1) -                */
        /*           (Current_Pt - Current_RP1)         ;          */
        /*                                                         */
        /* In FreeType speak:                                      */
        /*                                                         */
        /*   delta = org_dist - cur_dist          .                */
        /*                                                         */
        /* We move `point' by `new_dist - cur_dist' after leaving  */
        /* this block, thus we have                                */
        /*                                                         */
        /*   new_dist - cur_dist = delta                   ,       */
        /*   new_dist - cur_dist = org_dist - cur_dist     ,       */
        /*              new_dist = org_dist                .       */

        new_dist = org_dist;
      }
    }
    else
      new_dist = 0;

    exc->func_move( exc,
                    &exc->zp2,
                    (FT_UShort)point,
                    SUB_LONG( new_dist, cur_dist ) );
  }

Fail:
  exc->GS.loop = 1;
  exc->new_top = exc->args;
}

static __forceinline void Ins_MSIRP(TT_ExecContext exc, FT_Long* args)
{
  FT_UShort   point = 0;
  FT_F26Dot6  distance;

  point = (FT_UShort)args[0];

  if ( BOUNDS( point,       exc->zp1.n_points ) ||
       BOUNDS( exc->GS.rp0, exc->zp0.n_points ) )
  {
    if ( exc->pedantic_hinting )
      exc->error = FT_Err_Invalid_Reference;
    return;
  }

  /* UNDOCUMENTED!  The MS rasterizer does that with */
  /* twilight points (confirmed by Greg Hitchcock)   */
  if ( exc->GS.gep1 == 0 )
  {
    exc->zp1.org[point] = exc->zp0.org[exc->GS.rp0];
    exc->func_move_orig( exc, &exc->zp1, point, args[1] );
    exc->zp1.cur[point] = exc->zp1.org[point];
  }

  distance = PROJECT( exc->zp1.cur + point, exc->zp0.cur + exc->GS.rp0 );

  exc->func_move( exc,
                  &exc->zp1,
                  point,
                  SUB_LONG( args[1], distance ) );

  exc->GS.rp1 = exc->GS.rp0;
  exc->GS.rp2 = point;

  if ( ( exc->opcode & 1 ) != 0 )
    exc->GS.rp0 = point;
}

static __forceinline void Ins_ALIGNRP(TT_ExecContext exc)
{
  FT_UShort   point;
  FT_F26Dot6  distance;

  if ( exc->top < exc->GS.loop                  ||
       BOUNDS( exc->GS.rp0, exc->zp0.n_points ) )
  {
    if ( exc->pedantic_hinting )
      exc->error = FT_Err_Invalid_Reference;
    goto Fail;
  }

  while ( exc->GS.loop > 0 )
  {
    exc->args--;

    point = (FT_UShort)exc->stack[exc->args];

    if ( BOUNDS( point, exc->zp1.n_points ) )
    {
      if ( exc->pedantic_hinting )
      {
        exc->error = FT_Err_Invalid_Reference;
        return;
      }
    }
    else
    {
      distance = PROJECT( exc->zp1.cur + point,
                          exc->zp0.cur + exc->GS.rp0 );

      exc->func_move( exc, &exc->zp1, point, NEG_LONG( distance ) );
    }

    exc->GS.loop--;
  }

Fail:
  exc->GS.loop = 1;
  exc->new_top = exc->args;
}

static __forceinline void Ins_RTDG(TT_ExecContext exc)
{
  exc->GS.round_state = TT_Round_To_Double_Grid;
  exc->func_round     = (TT_Round_Func)sub_000000014099AD40;
}

// Ins_MIAP
// 0x000000014099BFF0
static __declspec(noinline) void sub_000000014099BFF0(TT_ExecContext exc, FT_Long* args)
{
  FT_ULong    cvtEntry;
  FT_UShort   point;
  FT_F26Dot6  distance;
  FT_F26Dot6  org_dist;
  FT_F26Dot6  control_value_cutin;

  control_value_cutin = exc->GS.control_value_cutin;
  cvtEntry            = (FT_ULong)args[1];
  point               = (FT_UShort)args[0];

  if ( BOUNDS( point,     exc->zp0.n_points ) ||
       BOUNDSL( cvtEntry, exc->cvtSize )      )
  {
    if ( exc->pedantic_hinting )
      exc->error = FT_Err_Invalid_Reference;
    goto Fail;
  }

  /* UNDOCUMENTED!                                                      */
  /*                                                                    */
  /* The behaviour of an MIAP instruction is quite different when used  */
  /* in the twilight zone.                                              */
  /*                                                                    */
  /* First, no control value cut-in test is performed as it would fail  */
  /* anyway.  Second, the original point, i.e. (org_x,org_y) of         */
  /* zp0.point, is set to the absolute, unrounded distance found in the */
  /* CVT.                                                               */
  /*                                                                    */
  /* This is used in the CVT programs of the Microsoft fonts Arial,     */
  /* Times, etc., in order to re-adjust some key font heights.  It      */
  /* allows the use of the IP instruction in the twilight zone, which   */
  /* otherwise would be invalid according to the specification.         */
  /*                                                                    */
  /* We implement it with a special sequence for the twilight zone.     */
  /* This is a bad hack, but it seems to work.                          */
  /*                                                                    */
  /* Confirmed by Greg Hitchcock.                                       */

  distance = exc->func_read_cvt( exc, cvtEntry );

  if ( exc->GS.gep0 == 0 )   /* If in twilight zone */
  {
      exc->zp0.org[point].x = TT_MulFix14( distance,
                                           exc->GS.freeVector.x );
    exc->zp0.org[point].y = TT_MulFix14( distance,
                                         exc->GS.freeVector.y ),
    exc->zp0.cur[point]   = exc->zp0.org[point];
  }

  org_dist = FAST_PROJECT( &exc->zp0.cur[point] );

  if ( ( exc->opcode & 1 ) != 0 )   /* rounding and control cut-in flag */
  {
    FT_F26Dot6  delta;

    delta = SUB_LONG( distance, org_dist );
    if ( delta < 0 )
      delta = NEG_LONG( delta );

    if ( delta > control_value_cutin )
      distance = org_dist;

      distance = exc->func_round( exc,
                                  distance,
                                  exc->tt_metrics.compensations[0] );
  }

  exc->func_move( exc, &exc->zp0, point, SUB_LONG( distance, org_dist ) );

Fail:
  exc->GS.rp0 = point;
  exc->GS.rp1 = point;
}

static __forceinline void Ins_NPUSHB(TT_ExecContext exc, FT_Long* args)
{
  FT_UShort  L, K;

  L = (FT_UShort)exc->code[exc->IP + 1];

  if ( BOUNDS( L, exc->stackSize + 1 - exc->top ) )
  {
    exc->error = FT_Err_Stack_Overflow;
    return;
  }

  for ( K = 1; K <= L; K++ )
    args[K - 1] = exc->code[exc->IP + K + 1];

  exc->new_top += L;
}

static __forceinline FT_Short GetShortIns(TT_ExecContext exc)
{
  /* Reading a byte stream so there is no endianness (DaveP) */
  exc->IP += 2;
  return (FT_Short)( ( exc->code[exc->IP - 2] << 8 ) +
                       exc->code[exc->IP - 1]      );
}

static __forceinline void Ins_NPUSHW(TT_ExecContext exc, FT_Long* args)
{
  FT_UShort  L, K;

  L = (FT_UShort)exc->code[exc->IP + 1];

  if ( BOUNDS( L, exc->stackSize + 1 - exc->top ) )
  {
    exc->error = FT_Err_Stack_Overflow;
    return;
  }

  exc->IP += 2;

  for ( K = 0; K < L; K++ )
    args[K] = GetShortIns( exc );

  exc->step_ins = FALSE;
  exc->new_top += L;
}

static __forceinline void Ins_WS(TT_ExecContext exc, FT_Long* args)
{
  FT_ULong  I = (FT_ULong)args[0];

  if ( BOUNDSL( I, exc->storeSize ) )
  {
    if ( exc->pedantic_hinting )
      ARRAY_BOUND_ERROR;
  }
  else
    exc->storage[I] = args[1];
}

static __forceinline void Ins_RS(TT_ExecContext exc, FT_Long* args)
{
  FT_ULong  I = (FT_ULong)args[0];

  if ( BOUNDSL( I, exc->storeSize ) )
  {
    if ( exc->pedantic_hinting )
      ARRAY_BOUND_ERROR;
    else
      args[0] = 0;
  }
  else
  {
      args[0] = exc->storage[I];
  }
}

static __forceinline void Ins_WCVTP(TT_ExecContext exc, FT_Long* args)
{
  FT_ULong  I = (FT_ULong)args[0];

  if ( BOUNDSL( I, exc->cvtSize ) )
  {
    if ( exc->pedantic_hinting )
      ARRAY_BOUND_ERROR;
  }
  else
    exc->func_write_cvt( exc, I, args[1] );
}

static __forceinline void Ins_RCVT(TT_ExecContext exc, FT_Long* args)
{
  FT_ULong  I = (FT_ULong)args[0];

  if ( BOUNDSL( I, exc->cvtSize ) )
  {
    if ( exc->pedantic_hinting )
      ARRAY_BOUND_ERROR;
    else
      args[0] = 0;
  }
  else
    args[0] = exc->func_read_cvt( exc, I );
}

static __forceinline void Ins_GC(TT_ExecContext exc, FT_Long* args)
{
  FT_ULong    L;
  FT_F26Dot6  R;

  L = (FT_ULong)args[0];

  if ( BOUNDSL( L, exc->zp2.n_points ) )
  {
    if ( exc->pedantic_hinting )
      exc->error = FT_Err_Invalid_Reference;
    R = 0;
  }
  else
  {
    if ( exc->opcode & 1 )
      R = FAST_DUALPROJ( &exc->zp2.org[L] );
    else
      R = FAST_PROJECT( &exc->zp2.cur[L] );
  }

  args[0] = R;
}

static __forceinline void Ins_SCFS(TT_ExecContext exc, FT_Long* args)
{
  FT_Long    K;
  FT_UShort  L;

  L = (FT_UShort)args[0];

  if ( BOUNDS( L, exc->zp2.n_points ) )
  {
    if ( exc->pedantic_hinting )
      exc->error = FT_Err_Invalid_Reference;
    return;
  }

  K = FAST_PROJECT( &exc->zp2.cur[L] );

  exc->func_move( exc, &exc->zp2, L, SUB_LONG( args[1], K ) );

  /* UNDOCUMENTED!  The MS rasterizer does that with */
  /* twilight points (confirmed by Greg Hitchcock)   */
  if ( exc->GS.gep2 == 0 )
    exc->zp2.org[L] = exc->zp2.cur[L];
}

// Ins_MD
// 0x000000014099B380
static __declspec(noinline) void sub_000000014099B380(TT_ExecContext exc, FT_Long* args)
{
  FT_UShort   K, L;
  FT_F26Dot6  D;

  K = (FT_UShort)args[1];
  L = (FT_UShort)args[0];

  if ( BOUNDS( L, exc->zp0.n_points ) ||
       BOUNDS( K, exc->zp1.n_points ) )
  {
    if ( exc->pedantic_hinting )
      exc->error = FT_Err_Invalid_Reference;
    D = 0;
  }
  else
  {
    if ( exc->opcode & 1 )
      D = PROJECT( exc->zp0.cur + L, exc->zp1.cur + K );
    else
    {
      /* XXX: UNDOCUMENTED: twilight zone special case */

      if ( exc->GS.gep0 == 0 || exc->GS.gep1 == 0 )
      {
        FT_Vector*  vec1 = exc->zp0.org + L;
        FT_Vector*  vec2 = exc->zp1.org + K;

        D = DUALPROJ( vec1, vec2 );
      }
      else
      {
        FT_Vector*  vec1 = exc->zp0.orus + L;
        FT_Vector*  vec2 = exc->zp1.orus + K;

        if ( exc->metrics.x_scale == exc->metrics.y_scale )
        {
          /* this should be faster */
          D = DUALPROJ( vec1, vec2 );
          D = FT_MulFix( D, exc->metrics.x_scale );
        }
        else
        {
          FT_Vector  vec;

          vec.x = FT_MulFix( vec1->x - vec2->x, exc->metrics.x_scale );
          vec.y = FT_MulFix( vec1->y - vec2->y, exc->metrics.y_scale );

          D = FAST_DUALPROJ( &vec );
        }
      }
    }
  }

  args[0] = D;
}

static __forceinline void Ins_MPPEM(TT_ExecContext exc, FT_Long* args)
{
  args[0] = exc->func_cur_ppem( exc );
}

static __forceinline void Ins_MPS(TT_ExecContext exc, FT_Long* args)
{
  if ( NO_SUBPIXEL_HINTING )
  {
    /* Microsoft's GDI bytecode interpreter always returns value 12; */
    /* we return the current PPEM value instead.                     */
    args[0] = exc->func_cur_ppem( exc );
  }
  else
  {
    /* A possible practical application of the MPS instruction is to   */
    /* implement optical scaling and similar features, which should be */
    /* based on perceptual attributes, thus independent of the         */
    /* resolution.                                                     */
    args[0] = exc->pointSize;
  }
}

static __forceinline void Ins_FLIPON(TT_ExecContext exc)
{
  exc->GS.auto_flip = TRUE;
}

static __forceinline void Ins_FLIPOFF(TT_ExecContext exc)
{
  exc->GS.auto_flip = FALSE;
}

static __forceinline void Ins_DEBUG(TT_ExecContext exc)
{
  exc->error = FT_Err_Debug_OpCode;
}

static __forceinline void Ins_LT(FT_Long* args)
{
  args[0] = ( args[0] < args[1] );
}

static __forceinline void Ins_LTEQ(FT_Long* args)
{
  args[0] = ( args[0] <= args[1] );
}

static __forceinline void Ins_GT(FT_Long* args)
{
  args[0] = ( args[0] > args[1] );
}

static __forceinline void Ins_GTEQ(FT_Long* args)
{
  args[0] = ( args[0] >= args[1] );
}

static __forceinline void Ins_EQ(FT_Long* args)
{
  args[0] = ( args[0] == args[1] );
}

static __forceinline void Ins_NEQ(FT_Long* args)
{
  args[0] = ( args[0] != args[1] );
}

static __forceinline void Ins_ODD(TT_ExecContext exc, FT_Long* args)
{
  args[0] = ( ( exc->func_round( exc, args[0], 0 ) & 127 ) == 64 );
}

static __forceinline void Ins_EVEN(TT_ExecContext exc, FT_Long* args)
{
  args[0] = ( ( exc->func_round( exc, args[0], 0 ) & 127 ) == 0 );
}

static __forceinline void Ins_IF(TT_ExecContext exc, FT_Long* args)
{
  FT_Int   nIfs;
  FT_Bool  Out;

  if ( args[0] != 0 )
    return;

  nIfs = 1;
  Out = 0;

  do
  {
    if ( sub_000000014099B200( exc ) == FAILURE )
      return;

    switch ( exc->opcode )
    {
    case 0x58:      /* IF */
      nIfs++;
      break;

    case 0x1B:      /* ELSE */
      Out = FT_BOOL( nIfs == 1 );
      break;

    case 0x59:      /* EIF */
      nIfs--;
      Out = FT_BOOL( nIfs == 0 );
      break;
    }
  } while ( Out == 0 );
}

static __forceinline void Ins_EIF(void)
{
  /* nothing to do */
}

static __forceinline void Ins_AND(FT_Long* args)
{
  args[0] = ( args[0] && args[1] );
}

static __forceinline void Ins_OR(FT_Long* args)
{
  args[0] = ( args[0] || args[1] );
}

static __forceinline void Ins_NOT(FT_Long* args)
{
  args[0] = !args[0];
}

// Ins_DELTAP
// 0x000000014099D3B0
static __declspec(noinline) void sub_000000014099D3B0(TT_ExecContext exc, FT_Long* args)
{
  FT_ULong   nump, k;
  FT_UShort  A;
  FT_ULong   C, P;
  FT_Long    B;

  P    = (FT_ULong)exc->func_cur_ppem( exc );
  nump = (FT_ULong)args[0];   /* some points theoretically may occur more
                                 than once, thus UShort isn't enough */

  for ( k = 1; k <= nump; k++ )
  {
    if ( exc->args < 2 )
    {
      if ( exc->pedantic_hinting )
        exc->error = FT_Err_Too_Few_Arguments;
      exc->args = 0;
      goto Fail;
    }

    exc->args -= 2;

    A = (FT_UShort)exc->stack[exc->args + 1];
    B = exc->stack[exc->args];

    /* XXX: Because some popular fonts contain some invalid DeltaP */
    /*      instructions, we simply ignore them when the stacked   */
    /*      point reference is off limit, rather than returning an */
    /*      error.  As a delta instruction doesn't change a glyph  */
    /*      in great ways, this shouldn't be a problem.            */

    if ( !BOUNDS( A, exc->zp0.n_points ) )
    {
      C = ( (FT_ULong)B & 0xF0 ) >> 4;

      switch ( exc->opcode )
      {
      case 0x5D:
        break;

      case 0x71:
        C += 16;
        break;

      case 0x72:
        C += 32;
        break;
      }

      C += exc->GS.delta_base;

      if ( P == C )
      {
        B = ( (FT_ULong)B & 0xF ) - 8;
        if ( B >= 0 )
          B++;
        B *= 1L << ( 6 - exc->GS.delta_shift );

        {

          /* See `ttinterp.h' for details on backward compatibility */
          /* mode.                                                  */
          if ( SUBPIXEL_HINTING_MINIMAL    &&
               exc->backward_compatibility )
          {
            if ( !( exc->iupx_called && exc->iupy_called )              &&
                 ( ( exc->is_composite && exc->GS.freeVector.y != 0 ) ||
                   ( exc->zp0.tags[A] & FT_CURVE_TAG_TOUCH_Y )        ) )
              exc->func_move( exc, &exc->zp0, A, B );
          }
          else
            exc->func_move( exc, &exc->zp0, A, B );
        }
      }
    }
    else
      if ( exc->pedantic_hinting )
        exc->error = FT_Err_Invalid_Reference;
  }

Fail:
  exc->new_top = exc->args;
}

static __forceinline void Ins_SDB(TT_ExecContext exc, FT_Long* args)
{
  exc->GS.delta_base = (FT_UShort)args[0];
}

static __forceinline void Ins_SDS(TT_ExecContext exc, FT_Long* args)
{
  if ( (FT_ULong)args[0] > 6UL )
    exc->error = FT_Err_Bad_Argument;
  else
    exc->GS.delta_shift = (FT_UShort)args[0];
}

static __forceinline void Ins_ADD(FT_Long* args)
{
  args[0] = ADD_LONG( args[0], args[1] );
}

static __forceinline void Ins_SUB(FT_Long* args)
{
  args[0] = SUB_LONG( args[0], args[1] );
}

static __forceinline FT_Long FT_MulDiv_No_Round(FT_Long a_, FT_Long b_, FT_Long c_)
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

  d = c > 0 ? a * b / c
            : 0x7FFFFFFFUL;

  d_ = (FT_Long)d;

  return s < 0 ? NEG_LONG( d_ ) : d_;
}

static __forceinline void Ins_DIV(TT_ExecContext exc, FT_Long* args)
{
  if ( args[1] == 0 )
    exc->error = FT_Err_Divide_By_Zero;
  else
    args[0] = FT_MulDiv_No_Round( args[0], 64L, args[1] );
}

static __forceinline void Ins_MUL(FT_Long* args)
{
  args[0] = FT_MulDiv( args[0], args[1], 64L );
}

static __forceinline void Ins_ABS(FT_Long* args)
{
  if ( args[0] < 0 )
    args[0] = NEG_LONG( args[0] );
}

static __forceinline void Ins_NEG(FT_Long* args)
{
  args[0] = NEG_LONG( args[0] );
}

static __forceinline void Ins_FLOOR(FT_Long* args)
{
  args[0] = FT_PIX_FLOOR( args[0] );
}

static __forceinline void Ins_CEILING(FT_Long* args)
{
  args[0] = FT_PIX_CEIL_LONG( args[0] );
}

static __forceinline void Ins_ROUND(TT_ExecContext exc, FT_Long* args)
{
  args[0] = exc->func_round(
              exc,
              args[0],
              exc->tt_metrics.compensations[exc->opcode - 0x68] );
}

// Round_None, inlined in NROUND; everywhere else it is reached through a pointer (0x14099AC40)
static __forceinline FT_F26Dot6 Round_None(TT_ExecContext exc, FT_F26Dot6 distance, FT_F26Dot6 compensation)
{
  FT_F26Dot6  val;

  if ( distance >= 0 )
  {
    val = ADD_LONG( distance, compensation );
    if ( val < 0 )
      val = 0;
  }
  else
  {
    val = SUB_LONG( distance, compensation );
    if ( val > 0 )
      val = 0;
  }
  return val;
}

static __forceinline void Ins_NROUND(TT_ExecContext exc, FT_Long* args)
{
  args[0] = Round_None(
              exc,
              args[0],
              exc->tt_metrics.compensations[exc->opcode - 0x6C] );
}

static __forceinline void Ins_WCVTF(TT_ExecContext exc, FT_Long* args)
{
  FT_ULong  I = (FT_ULong)args[0];

  if ( BOUNDSL( I, exc->cvtSize ) )
  {
    if ( exc->pedantic_hinting )
      ARRAY_BOUND_ERROR;
  }
  else
    exc->cvt[I] = FT_MulFix( args[1], exc->tt_metrics.scale );
}

static __forceinline void Ins_DELTAC(TT_ExecContext exc, FT_Long* args)
{
  FT_ULong  nump, k;
  FT_ULong  A, C, P;
  FT_Long   B;

  P    = (FT_ULong)exc->func_cur_ppem( exc );
  nump = (FT_ULong)args[0];

  for ( k = 1; k <= nump; k++ )
  {
    if ( exc->args < 2 )
    {
      if ( exc->pedantic_hinting )
        exc->error = FT_Err_Too_Few_Arguments;
      exc->args = 0;
      goto Fail;
    }

    exc->args -= 2;

    A = (FT_ULong)exc->stack[exc->args + 1];
    B = exc->stack[exc->args];

    if ( BOUNDSL( A, exc->cvtSize ) )
    {
      if ( exc->pedantic_hinting )
      {
        exc->error = FT_Err_Invalid_Reference;
        return;
      }
    }
    else
    {
      C = ( (FT_ULong)B & 0xF0 ) >> 4;

      switch ( exc->opcode )
      {
      case 0x73:
        break;

      case 0x74:
        C += 16;
        break;

      case 0x75:
        C += 32;
        break;
      }

      C += exc->GS.delta_base;

      if ( P == C )
      {
        B = ( (FT_ULong)B & 0xF ) - 8;
        if ( B >= 0 )
          B++;
        B *= 1L << ( 6 - exc->GS.delta_shift );

        exc->func_move_cvt( exc, A, B );
      }
    }
  }

Fail:
  exc->new_top = exc->args;
}

// SetSuperRound
// 0x000000014099AE30
static __declspec(noinline) void sub_000000014099AE30(TT_ExecContext exc, FT_F2Dot14 GridPeriod, FT_Long selector)
{
  switch ( (FT_Int)( selector & 0xC0 ) )
  {
    case 0:
      exc->period = GridPeriod / 2;
      break;

    case 0x40:
      exc->period = GridPeriod;
      break;

    case 0x80:
      exc->period = GridPeriod * 2;
      break;

    /* This opcode is reserved, but... */
    case 0xC0:
      exc->period = GridPeriod;
      break;
  }

  switch ( (FT_Int)( selector & 0x30 ) )
  {
  case 0:
    exc->phase = 0;
    break;

  case 0x10:
    exc->phase = exc->period / 4;
    break;

  case 0x20:
    exc->phase = exc->period / 2;
    break;

  case 0x30:
    exc->phase = exc->period * 3 / 4;
    break;
  }

  if ( ( selector & 0x0F ) == 0 )
    exc->threshold = exc->period - 1;
  else
    exc->threshold = ( (FT_Int)( selector & 0x0F ) - 4 ) * exc->period / 8;

  /* convert to F26Dot6 format */
  exc->period    >>= 8;
  exc->phase     >>= 8;
  exc->threshold >>= 8;
}

static __forceinline void Ins_SROUND(TT_ExecContext exc, FT_Long* args)
{
  sub_000000014099AE30( exc, 0x4000, args[0] );

  exc->GS.round_state = TT_Round_Super;
  exc->func_round     = (TT_Round_Func)sub_000000014099AD80;
}

static __forceinline void Ins_S45ROUND(TT_ExecContext exc, FT_Long* args)
{
  sub_000000014099AE30( exc, 0x2D41, args[0] );

  exc->GS.round_state = TT_Round_Super_45;
  exc->func_round     = (TT_Round_Func)sub_000000014099ADD0;
}

static __forceinline void Ins_JROT(TT_ExecContext exc, FT_Long* args)
{
  if ( args[1] != 0 )
    Ins_JMPR( exc, args );
}

static __forceinline void Ins_JROF(TT_ExecContext exc, FT_Long* args)
{
  if ( args[1] == 0 )
    Ins_JMPR( exc, args );
}

static __forceinline void Ins_ROFF(TT_ExecContext exc)
{
  exc->GS.round_state = TT_Round_Off;
  exc->func_round     = (TT_Round_Func)sub_000000014099AC40;
}

static __forceinline void Ins_RUTG(TT_ExecContext exc)
{
  exc->GS.round_state = TT_Round_Up_To_Grid;
  exc->func_round     = (TT_Round_Func)sub_000000014099AD00;
}

static __forceinline void Ins_RDTG(TT_ExecContext exc)
{
  exc->GS.round_state = TT_Round_Down_To_Grid;
  exc->func_round     = (TT_Round_Func)sub_000000014099ACD0;
}

static __forceinline void Ins_SANGW(void)
{
  /* instruction not supported anymore */
}

static __forceinline void Ins_AA(void)
{
  /* intentionally no longer supported */
}

static __forceinline void Ins_FLIPPT(TT_ExecContext exc)
{
  FT_UShort  point;

  /* See `ttinterp.h' for details on backward compatibility mode. */
  if ( SUBPIXEL_HINTING_MINIMAL    &&
       exc->backward_compatibility &&
       exc->iupx_called            &&
       exc->iupy_called            )
    goto Fail;

  if ( exc->top < exc->GS.loop )
  {
    if ( exc->pedantic_hinting )
      exc->error = FT_Err_Too_Few_Arguments;
    goto Fail;
  }

  while ( exc->GS.loop > 0 )
  {
    exc->args--;

    point = (FT_UShort)exc->stack[exc->args];

    if ( BOUNDS( point, exc->pts.n_points ) )
    {
      if ( exc->pedantic_hinting )
      {
        exc->error = FT_Err_Invalid_Reference;
        return;
      }
    }
    else
      exc->pts.tags[point] ^= FT_CURVE_TAG_ON;

    exc->GS.loop--;
  }

Fail:
  exc->GS.loop = 1;
  exc->new_top = exc->args;
}

static __forceinline void Ins_FLIPRGON(TT_ExecContext exc, FT_Long* args)
{
  FT_UShort  I, K, L;

  /* See `ttinterp.h' for details on backward compatibility mode. */
  if ( SUBPIXEL_HINTING_MINIMAL    &&
       exc->backward_compatibility &&
       exc->iupx_called            &&
       exc->iupy_called            )
    return;

  K = (FT_UShort)args[1];
  L = (FT_UShort)args[0];

  if ( BOUNDS( K, exc->pts.n_points ) ||
       BOUNDS( L, exc->pts.n_points ) )
  {
    if ( exc->pedantic_hinting )
      exc->error = FT_Err_Invalid_Reference;
    return;
  }

  for ( I = L; I <= K; I++ )
    exc->pts.tags[I] |= FT_CURVE_TAG_ON;
}

static __forceinline void Ins_FLIPRGOFF(TT_ExecContext exc, FT_Long* args)
{
  FT_UShort  I, K, L;

  /* See `ttinterp.h' for details on backward compatibility mode. */
  if ( SUBPIXEL_HINTING_MINIMAL    &&
       exc->backward_compatibility &&
       exc->iupx_called            &&
       exc->iupy_called            )
    return;

  K = (FT_UShort)args[1];
  L = (FT_UShort)args[0];

  if ( BOUNDS( K, exc->pts.n_points ) ||
       BOUNDS( L, exc->pts.n_points ) )
  {
    if ( exc->pedantic_hinting )
      exc->error = FT_Err_Invalid_Reference;
    return;
  }

  for ( I = L; I <= K; I++ )
    exc->pts.tags[I] &= ~FT_CURVE_TAG_ON;
}

static __forceinline void Ins_SCANCTRL(TT_ExecContext exc, FT_Long* args)
{
  FT_Int  A;

  /* Get Threshold */
  A = (FT_Int)( args[0] & 0xFF );

  if ( A == 0xFF )
  {
    exc->GS.scan_control = TRUE;
    return;
  }
  else if ( A == 0 )
  {
    exc->GS.scan_control = FALSE;
    return;
  }

  if ( ( args[0] & 0x100 ) != 0 && exc->tt_metrics.ppem <= A )
    exc->GS.scan_control = TRUE;

  if ( ( args[0] & 0x200 ) != 0 && exc->tt_metrics.rotated )
    exc->GS.scan_control = TRUE;

  if ( ( args[0] & 0x400 ) != 0 && exc->tt_metrics.stretched )
    exc->GS.scan_control = TRUE;

  if ( ( args[0] & 0x800 ) != 0 && exc->tt_metrics.ppem > A )
    exc->GS.scan_control = FALSE;

  if ( ( args[0] & 0x1000 ) != 0 && exc->tt_metrics.rotated )
    exc->GS.scan_control = FALSE;

  if ( ( args[0] & 0x2000 ) != 0 && exc->tt_metrics.stretched )
    exc->GS.scan_control = FALSE;
}

// Ins_SDPVTL
// 0x000000014099B530
static __declspec(noinline) void sub_000000014099B530(TT_ExecContext exc, FT_Long* args)
{
  FT_Long    A, B, C;
  FT_UShort  p1, p2;            /* was FT_Int in pas type ERROR */

  FT_Byte  opcode = exc->opcode;

  p1 = (FT_UShort)args[1];
  p2 = (FT_UShort)args[0];

  if ( BOUNDS( p2, exc->zp1.n_points ) ||
       BOUNDS( p1, exc->zp2.n_points ) )
  {
    if ( exc->pedantic_hinting )
      exc->error = FT_Err_Invalid_Reference;
    return;
  }

  {
    FT_Vector*  v1 = exc->zp1.org + p2;
    FT_Vector*  v2 = exc->zp2.org + p1;

    A = SUB_LONG( v1->x, v2->x );
    B = SUB_LONG( v1->y, v2->y );

    /* If v1 == v2, SDPvTL behaves the same as */
    /* SVTCA[X], respectively.                 */
    /*                                         */
    /* Confirmed by Greg Hitchcock.            */

    if ( A == 0 && B == 0 )
    {
      A      = 0x4000;
      opcode = 0;
    }
  }

  if ( ( opcode & 1 ) != 0 )
  {
    C = B;   /* counter clockwise rotation */
    B = A;
    A = NEG_LONG( C );
  }

  Normalize( A, B, &exc->GS.dualVector );

  {
    FT_Vector*  v1 = exc->zp1.cur + p2;
    FT_Vector*  v2 = exc->zp2.cur + p1;

    A = SUB_LONG( v1->x, v2->x );
    B = SUB_LONG( v1->y, v2->y );

    if ( A == 0 && B == 0 )
    {
      A      = 0x4000;
      opcode = 0;
    }
  }

  if ( ( opcode & 1 ) != 0 )
  {
    C = B;   /* counter clockwise rotation */
    B = A;
    A = NEG_LONG( C );
  }

  Normalize( A, B, &exc->GS.projVector );
  sub_000000014099B090( exc );
}

static __forceinline void Ins_GETINFO(TT_ExecContext exc, FT_Long* args)
{
  FT_Long    K;
  TT_Driver  driver = (TT_Driver)FT_FACE_DRIVER( exc->face );

  K = 0;

    if ( ( args[0] & 1 ) != 0 )
      K = driver->interpreter_version;

  /********************************/
  /* GLYPH ROTATED                */
  /* Selector Bit:  1             */
  /* Return Bit(s): 8             */
  /*                              */
  if ( ( args[0] & 2 ) != 0 && exc->tt_metrics.rotated )
    K |= 1 << 8;

  /********************************/
  /* GLYPH STRETCHED              */
  /* Selector Bit:  2             */
  /* Return Bit(s): 9             */
  /*                              */
  if ( ( args[0] & 4 ) != 0 && exc->tt_metrics.stretched )
    K |= 1 << 9;

  /********************************/
  /* VARIATION GLYPH              */
  /* Selector Bit:  3             */
  /* Return Bit(s): 10            */
  /*                              */
  /* XXX: UNDOCUMENTED!           */
  if ( (args[0] & 8 ) != 0 && exc->face->blend )
    K |= 1 << 10;

  /********************************/
  /* BI-LEVEL HINTING AND         */
  /* GRAYSCALE RENDERING          */
  /* Selector Bit:  5             */
  /* Return Bit(s): 12            */
  /*                              */
  if ( ( args[0] & 32 ) != 0 && exc->grayscale )
    K |= 1 << 12;

  /* Toggle the following flags only outside of monochrome mode.      */
  /* Otherwise, instructions may behave weirdly and rendering results */
  /* may differ between v35 and v40 mode, e.g., in `Times New Roman   */
  /* Bold Italic'. */
  if ( SUBPIXEL_HINTING_MINIMAL && exc->subpixel_hinting_lean )
  {
    /********************************/
    /* HINTING FOR SUBPIXEL         */
    /* Selector Bit:  6             */
    /* Return Bit(s): 13            */
    /*                              */
    /* v40 does subpixel hinting by default. */
    if ( ( args[0] & 64 ) != 0 )
      K |= 1 << 13;

    /********************************/
    /* VERTICAL LCD SUBPIXELS?      */
    /* Selector Bit:  8             */
    /* Return Bit(s): 15            */
    /*                              */
    if ( ( args[0] & 256 ) != 0 && exc->vertical_lcd_lean )
      K |= 1 << 15;

    /********************************/
    /* SUBPIXEL POSITIONED?         */
    /* Selector Bit:  10            */
    /* Return Bit(s): 17            */
    /*                              */
    /* XXX: FreeType supports it, dependent on what client does? */
    if ( ( args[0] & 1024 ) != 0 )
      K |= 1 << 17;

    /********************************/
    /* SYMMETRICAL SMOOTHING        */
    /* Selector Bit:  11            */
    /* Return Bit(s): 18            */
    /*                              */
    /* The only smoothing method FreeType supports unless someone sets */
    /* FT_LOAD_TARGET_MONO.                                            */
    if ( ( args[0] & 2048 ) != 0 && exc->subpixel_hinting_lean )
      K |= 1 << 18;

    /********************************/
    /* CLEARTYPE HINTING AND        */
    /* GRAYSCALE RENDERING          */
    /* Selector Bit:  12            */
    /* Return Bit(s): 19            */
    /*                              */
    /* Grayscale rendering is what FreeType does anyway unless someone */
    /* sets FT_LOAD_TARGET_MONO or FT_LOAD_TARGET_LCD(_V)              */
    if ( ( args[0] & 4096 ) != 0 && exc->grayscale_cleartype )
      K |= 1 << 19;
  }

  args[0] = K;
}

static __forceinline void Ins_IDEF(TT_ExecContext exc, FT_Long* args)
{
  TT_DefRecord*  def;
  TT_DefRecord*  limit;

  /* we enable IDEF only in `prep' or `fpgm' */
  if ( exc->curRange == tt_coderange_glyph )
  {
    exc->error = FT_Err_DEF_In_Glyf_Bytecode;
    return;
  }

  /*  First of all, look for the same function in our table */

  def   = exc->IDefs;
  limit = def + exc->numIDefs;

  for ( ; def < limit; def++ )
    if ( def->opc == (FT_ULong)args[0] )
      break;

  if ( def == limit )
  {
    /* check that there is enough room for a new instruction */
    if ( exc->numIDefs >= exc->maxIDefs )
    {
      exc->error = FT_Err_Too_Many_Instruction_Defs;
      return;
    }
    exc->numIDefs++;
  }

  /* opcode must be unsigned 8-bit integer */
  if ( 0 > args[0] || args[0] > 0x00FF )
  {
    exc->error = FT_Err_Too_Many_Instruction_Defs;
    return;
  }

  def->opc    = (FT_Byte)args[0];
  def->start  = exc->IP + 1;
  def->range  = exc->curRange;
  def->active = TRUE;

  if ( (FT_ULong)args[0] > exc->maxIns )
    exc->maxIns = (FT_Byte)args[0];

  /* Now skip the whole function definition. */
  /* We don't allow nested IDEFs & FDEFs.    */

  while ( sub_000000014099B200( exc ) == SUCCESS )
  {
    switch ( exc->opcode )
    {
    case 0x89:   /* IDEF */
    case 0x2C:   /* FDEF */
      exc->error = FT_Err_Nested_DEFS;
      return;
    case 0x2D:   /* ENDF */
      def->end = exc->IP;
      return;
    }
  }
}

static __forceinline void Ins_ROLL(FT_Long* args)
{
  FT_Long  A, B, C;

  A = args[2];
  B = args[1];
  C = args[0];

  args[2] = C;
  args[1] = A;
  args[0] = B;
}

static __forceinline void Ins_MAX(FT_Long* args)
{
  if ( args[1] > args[0] )
    args[0] = args[1];
}

static __forceinline void Ins_MIN(FT_Long* args)
{
  if ( args[1] < args[0] )
    args[0] = args[1];
}

static __forceinline void Ins_SCANTYPE(TT_ExecContext exc, FT_Long* args)
{
  if ( args[0] >= 0 )
    exc->GS.scan_type = (FT_Int)args[0] & 0xFFFF;
}

static __forceinline void Ins_INSTCTRL(TT_ExecContext exc, FT_Long* args)
{
  FT_ULong  K, L, Kf;

  K = (FT_ULong)args[1];
  L = (FT_ULong)args[0];

  /* selector values cannot be `OR'ed;                 */
  /* they are indices starting with index 1, not flags */
  if ( K < 1 || K > 3 )
  {
    if ( exc->pedantic_hinting )
      exc->error = FT_Err_Invalid_Reference;
    return;
  }

  /* convert index to flag value */
  Kf = 1 << ( K - 1 );

  if ( L != 0 )
  {
    /* arguments to selectors look like flag values */
    if ( L != Kf )
    {
      if ( exc->pedantic_hinting )
        exc->error = FT_Err_Invalid_Reference;
      return;
    }
  }

  exc->GS.instruct_control &= ~(FT_Byte)Kf;
  exc->GS.instruct_control |= (FT_Byte)L;

  if ( K == 3 )
  {

    /* Native ClearType fonts sign a waiver that turns off all backward  */
    /* compatibility hacks and lets them program points to the grid like */
    /* it's 1996.  They might sign a waiver for just one glyph, though.  */
    if ( SUBPIXEL_HINTING_MINIMAL )
      exc->backward_compatibility = !FT_BOOL( L == 4 );
  }
}

static __forceinline void Ins_GETVARIATION(TT_ExecContext exc, FT_Long* args)
{
  FT_UInt    num_axes = exc->face->blend->num_axis;
  FT_Fixed*  coords   = exc->face->blend->normalizedcoords;

  FT_UInt  i;

  if ( BOUNDS( num_axes, exc->stackSize + 1 - exc->top ) )
  {
    exc->error = FT_Err_Stack_Overflow;
    return;
  }

  if ( coords )
  {
    for ( i = 0; i < num_axes; i++ )
      args[i] = coords[i] >> 2; /* convert 16.16 to 2.14 format */
  }
  else
  {
    for ( i = 0; i < num_axes; i++ )
      args[i] = 0;
  }
}

static __forceinline void Ins_GETDATA(FT_Long* args)
{
  args[0] = 17;
}

// Ins_MIRP
__forceinline void call_14099C480(TT_ExecContext a0, FT_Long* a1) { callee_14099C480::sub_000000014099C480((callee_14099C480::TT_ExecContext)a0, (callee_14099C480::FT_Long*)a1); }


// Ins_MDRP
__forceinline void call_14099C200(TT_ExecContext a0, FT_Long* a1) { callee_14099C200::sub_000000014099C200((callee_14099C200::TT_ExecContext)a0, (callee_14099C200::FT_Long*)a1); }


static __forceinline void Ins_PUSHW(TT_ExecContext exc, FT_Long* args)
{
  FT_UShort  L, K;

  L = (FT_UShort)( exc->opcode - 0xB8 + 1 );

  if ( BOUNDS( L, exc->stackSize + 1 - exc->top ) )
  {
    exc->error = FT_Err_Stack_Overflow;
    return;
  }

  exc->IP++;

  for ( K = 0; K < L; K++ )
    args[K] = GetShortIns( exc );

  exc->step_ins = FALSE;
}

static __forceinline void Ins_PUSHB(TT_ExecContext exc, FT_Long* args)
{
  FT_UShort  L, K;

  L = (FT_UShort)( exc->opcode - 0xB0 + 1 );

  if ( BOUNDS( L, exc->stackSize + 1 - exc->top ) )
  {
    exc->error = FT_Err_Stack_Overflow;
    return;
  }

  for ( K = 1; K <= L; K++ )
    args[K - 1] = exc->code[exc->IP + K];
}

// 0x000000014099D630
FT_Error sub_000000014099D630(TT_ExecContext exc)
{
  FT_ULong   ins_counter = 0;  /* executed instructions counter */
  FT_ULong   num_twilight_points;
  FT_UShort  i;

  /*
   *  Toggle backward compatibility according to what font wants, except
   *  when
   *
   *  1) we have a `tricky' font that heavily relies on the interpreter to
   *     render glyphs correctly, for example DFKai-SB, or
   *  2) FT_RENDER_MODE_MONO (i.e, monochome rendering) is requested.
   *
   *  In those cases, backward compatibility needs to be turned off to get
   *  correct rendering.  The rendering is then completely up to the
   *  font's programming.
   *
   */
  if ( SUBPIXEL_HINTING_MINIMAL          &&
       exc->subpixel_hinting_lean        &&
       !FT_IS_TRICKY( &exc->face->root ) )
    exc->backward_compatibility = !( exc->GS.instruct_control & 4 );
  else
    exc->backward_compatibility = FALSE;

  exc->iupx_called = FALSE;
  exc->iupy_called = FALSE;

  /* We restrict the number of twilight points to a reasonable,     */
  /* heuristic value to avoid slow execution of malformed bytecode. */
  num_twilight_points = FT_MAX( 30,
                                2 * ( exc->pts.n_points + exc->cvtSize ) );
  if ( exc->twilight.n_points > num_twilight_points )
  {
    if ( num_twilight_points > 0xFFFFU )
      num_twilight_points = 0xFFFFU;

    FT_TRACE5(( "sub_000000014099D630: Resetting number of twilight points\n"
                "           from %d to the more reasonable value %d\n",
                exc->twilight.n_points,
                num_twilight_points ));
    exc->twilight.n_points = (FT_UShort)num_twilight_points;
  }

  /* Set up loop detectors.  We restrict the number of LOOPCALL loops */
  /* and the number of JMPR, JROT, and JROF calls with a negative     */
  /* argument to values that depend on various parameters like the    */
  /* size of the CVT table or the number of points in the current     */
  /* glyph (if applicable).                                           */
  /*                                                                  */
  /* The idea is that in real-world bytecode you either iterate over  */
  /* all CVT entries (in the `prep' table), or over all points (or    */
  /* contours, in the `glyf' table) of a glyph, and such iterations   */
  /* don't happen very often.                                         */
  exc->loopcall_counter = 0;
  exc->neg_jump_counter = 0;

  /* The maximum values are heuristic. */
  if ( exc->pts.n_points )
    exc->loopcall_counter_max = FT_MAX( 50,
                                        10 * exc->pts.n_points ) +
                                FT_MAX( 50,
                                        exc->cvtSize / 10 );
  else
    exc->loopcall_counter_max = 300 + 8 * exc->cvtSize;

  /* as a protection against an unreasonable number of CVT entries  */
  /* we assume at most 100 control values per glyph for the counter */
  if ( exc->loopcall_counter_max >
       100 * (FT_ULong)exc->face->root.num_glyphs )
    exc->loopcall_counter_max = 100 * (FT_ULong)exc->face->root.num_glyphs;

  FT_TRACE5(( "sub_000000014099D630: Limiting total number of loops in LOOPCALL"
              " to %d\n", exc->loopcall_counter_max ));

  exc->neg_jump_counter_max = exc->loopcall_counter_max;
  FT_TRACE5(( "sub_000000014099D630: Limiting total number of backward jumps"
              " to %d\n", exc->neg_jump_counter_max ));

  /* set PPEM and CVT functions */
  exc->tt_metrics.ratio = 0;
  if ( exc->metrics.x_ppem != exc->metrics.y_ppem )
  {
    /* non-square pixels, use the stretched routines */
    exc->func_cur_ppem  = sub_000000014099A840;
    exc->func_read_cvt  = sub_000000014099A890;
    exc->func_write_cvt = sub_000000014099A8F0;
    exc->func_move_cvt  = sub_000000014099A980;
  }
  else
  {
    /* square pixels, use normal routines */
    exc->func_cur_ppem  = sub_000000014099A830;
    exc->func_read_cvt  = sub_000000014099A880;
    exc->func_write_cvt = sub_000000014099A8E0;
    exc->func_move_cvt  = sub_000000014099A970;
  }

  sub_000000014099B090( exc );
  Compute_Round( exc, (FT_Byte)exc->GS.round_state );

  do
  {
    exc->opcode = exc->code[exc->IP];

    if ( ( exc->length = g_000000014158E020[exc->opcode] ) < 0 )
    {
      if ( exc->IP + 1 >= exc->codeSize )
        goto LErrorCodeOverflow_;

      exc->length = 2 - exc->length * exc->code[exc->IP + 1];
    }

    if ( exc->IP + exc->length > exc->codeSize )
      goto LErrorCodeOverflow_;

    /* First, let's check for empty stack and overflow */
    exc->args = exc->top - ( Pop_Push_Count[exc->opcode] >> 4 );

    /* `args' is the top of the stack once arguments have been popped. */
    /* One can also interpret it as the index of the last argument.    */
    if ( exc->args < 0 )
    {
      if ( exc->pedantic_hinting )
      {
        exc->error = FT_Err_Too_Few_Arguments;
        goto LErrorLabel_;
      }

      /* push zeroes onto the stack */
      for ( i = 0; i < Pop_Push_Count[exc->opcode] >> 4; i++ )
        exc->stack[i] = 0;
      exc->args = 0;
    }

    if ( exc->opcode == 0x91 )
    {
      /* this is very special: GETVARIATION returns */
      /* a variable number of arguments             */

      /* it is the job of the application to `activate' GX handling, */
      /* this is, calling any of the GX API functions on the current */
      /* font to select a variation instance                         */
      if ( exc->face->blend )
        exc->new_top = exc->args + exc->face->blend->num_axis;
    }
    else
      exc->new_top = exc->args + ( Pop_Push_Count[exc->opcode] & 15 );

    /* `new_top' is the new top of the stack, after the instruction's */
    /* execution.  `top' will be set to `new_top' after the `switch'  */
    /* statement.                                                     */
    if ( exc->new_top > exc->stackSize )
    {
      exc->error = FT_Err_Stack_Overflow;
      goto LErrorLabel_;
    }

    exc->step_ins = TRUE;
    exc->error    = FT_Err_Ok;

    {
      FT_Long*  args   = exc->stack + exc->args;
      FT_Byte   opcode = exc->opcode;

      switch ( opcode )
      {
      case 0x00:  /* SVTCA y  */
      case 0x01:  /* SVTCA x  */
      case 0x02:  /* SPvTCA y */
      case 0x03:  /* SPvTCA x */
      case 0x04:  /* SFvTCA y */
      case 0x05:  /* SFvTCA x */
        Ins_SxyTCA( exc );
        break;

      case 0x06:  /* SPvTL // */
      case 0x07:  /* SPvTL +  */
        Ins_SPVTL( exc, args );
        break;

      case 0x08:  /* SFvTL // */
      case 0x09:  /* SFvTL +  */
        Ins_SFVTL( exc, args );
        break;

      case 0x0A:  /* SPvFS */
        Ins_SPVFS( exc, args );
        break;

      case 0x0B:  /* SFvFS */
        Ins_SFVFS( exc, args );
        break;

      case 0x0C:  /* GPv */
        Ins_GPV( exc, args );
        break;

      case 0x0D:  /* GFv */
        Ins_GFV( exc, args );
        break;

      case 0x0E:  /* SFvTPv */
        Ins_SFVTPV( exc );
        break;

      case 0x0F:  /* ISECT  */
        sub_000000014099C7C0( exc, args );
        break;

      case 0x10:  /* SRP0 */
        Ins_SRP0( exc, args );
        break;

      case 0x11:  /* SRP1 */
        Ins_SRP1( exc, args );
        break;

      case 0x12:  /* SRP2 */
        Ins_SRP2( exc, args );
        break;

      case 0x13:  /* SZP0 */
        Ins_SZP0( exc, args );
        break;

      case 0x14:  /* SZP1 */
        Ins_SZP1( exc, args );
        break;

      case 0x15:  /* SZP2 */
        Ins_SZP2( exc, args );
        break;

      case 0x16:  /* SZPS */
        Ins_SZPS( exc, args );
        break;

      case 0x17:  /* SLOOP */
        Ins_SLOOP( exc, args );
        break;

      case 0x18:  /* RTG */
        Ins_RTG( exc );
        break;

      case 0x19:  /* RTHG */
        Ins_RTHG( exc );
        break;

      case 0x1A:  /* SMD */
        Ins_SMD( exc, args );
        break;

      case 0x1B:  /* ELSE */
        Ins_ELSE( exc );
        break;

      case 0x1C:  /* JMPR */
        Ins_JMPR( exc, args );
        break;

      case 0x1D:  /* SCVTCI */
        Ins_SCVTCI( exc, args );
        break;

      case 0x1E:  /* SSWCI */
        Ins_SSWCI( exc, args );
        break;

      case 0x1F:  /* SSW */
        Ins_SSW( exc, args );
        break;

      case 0x20:  /* DUP */
        Ins_DUP( args );
        break;

      case 0x21:  /* POP */
        Ins_POP();
        break;

      case 0x22:  /* CLEAR */
        Ins_CLEAR( exc );
        break;

      case 0x23:  /* SWAP */
        Ins_SWAP( args );
        break;

      case 0x24:  /* DEPTH */
        Ins_DEPTH( exc, args );
        break;

      case 0x25:  /* CINDEX */
        Ins_CINDEX( exc, args );
        break;

      case 0x26:  /* MINDEX */
        Ins_MINDEX( exc, args );
        break;

      case 0x27:  /* ALIGNPTS */
        Ins_ALIGNPTS( exc, args );
        break;

      case 0x28:  /* RAW */
        sub_000000014099D510( exc );
        break;

      case 0x29:  /* UTP */
        Ins_UTP( exc, args );
        break;

      case 0x2A:  /* LOOPCALL */
        Ins_LOOPCALL( exc, args );
        break;

      case 0x2B:  /* CALL */
        Ins_CALL( exc, args );
        break;

      case 0x2C:  /* FDEF */
        Ins_FDEF( exc, args );
        break;

      case 0x2D:  /* ENDF */
        Ins_ENDF( exc );
        break;

      case 0x2E:  /* MDAP */
      case 0x2F:  /* MDAP */
        Ins_MDAP( exc, args );
        break;

      case 0x30:  /* IUP */
      case 0x31:  /* IUP */
        call_14099D130( exc );
        break;

      case 0x32:  /* SHP */
      case 0x33:  /* SHP */
        sub_000000014099B6E0( exc );
        break;

      case 0x34:  /* SHC */
      case 0x35:  /* SHC */
        sub_000000014099B8E0( exc, args );
        break;

      case 0x36:  /* SHZ */
      case 0x37:  /* SHZ */
        sub_000000014099BB50( exc, args );
        break;

      case 0x38:  /* SHPIX */
        sub_000000014099BD60( exc, args );
        break;

      case 0x39:  /* IP    */
        sub_000000014099CBE0( exc );
        break;

      case 0x3A:  /* MSIRP */
      case 0x3B:  /* MSIRP */
        Ins_MSIRP( exc, args );
        break;

      case 0x3C:  /* AlignRP */
        Ins_ALIGNRP( exc );
        break;

      case 0x3D:  /* RTDG */
        Ins_RTDG( exc );
        break;

      case 0x3E:  /* MIAP */
      case 0x3F:  /* MIAP */
        sub_000000014099BFF0( exc, args );
        break;

      case 0x40:  /* NPUSHB */
        Ins_NPUSHB( exc, args );
        break;

      case 0x41:  /* NPUSHW */
        Ins_NPUSHW( exc, args );
        break;

      case 0x42:  /* WS */
        Ins_WS( exc, args );
        break;

      case 0x43:  /* RS */
        Ins_RS( exc, args );
        break;

      case 0x44:  /* WCVTP */
        Ins_WCVTP( exc, args );
        break;

      case 0x45:  /* RCVT */
        Ins_RCVT( exc, args );
        break;

      case 0x46:  /* GC */
      case 0x47:  /* GC */
        Ins_GC( exc, args );
        break;

      case 0x48:  /* SCFS */
        Ins_SCFS( exc, args );
        break;

      case 0x49:  /* MD */
      case 0x4A:  /* MD */
        sub_000000014099B380( exc, args );
        break;

      case 0x4B:  /* MPPEM */
        Ins_MPPEM( exc, args );
        break;

      case 0x4C:  /* MPS */
        Ins_MPS( exc, args );
        break;

      case 0x4D:  /* FLIPON */
        Ins_FLIPON( exc );
        break;

      case 0x4E:  /* FLIPOFF */
        Ins_FLIPOFF( exc );
        break;

      case 0x4F:  /* DEBUG */
        Ins_DEBUG( exc );
        break;

      case 0x50:  /* LT */
        Ins_LT( args );
        break;

      case 0x51:  /* LTEQ */
        Ins_LTEQ( args );
        break;

      case 0x52:  /* GT */
        Ins_GT( args );
        break;

      case 0x53:  /* GTEQ */
        Ins_GTEQ( args );
        break;

      case 0x54:  /* EQ */
        Ins_EQ( args );
        break;

      case 0x55:  /* NEQ */
        Ins_NEQ( args );
        break;

      case 0x56:  /* ODD */
        Ins_ODD( exc, args );
        break;

      case 0x57:  /* EVEN */
        Ins_EVEN( exc, args );
        break;

      case 0x58:  /* IF */
        Ins_IF( exc, args );
        break;

      case 0x59:  /* EIF */
        Ins_EIF();
        break;

      case 0x5A:  /* AND */
        Ins_AND( args );
        break;

      case 0x5B:  /* OR */
        Ins_OR( args );
        break;

      case 0x5C:  /* NOT */
        Ins_NOT( args );
        break;

      case 0x5D:  /* DELTAP1 */
        sub_000000014099D3B0( exc, args );
        break;

      case 0x5E:  /* SDB */
        Ins_SDB( exc, args );
        break;

      case 0x5F:  /* SDS */
        Ins_SDS( exc, args );
        break;

      case 0x60:  /* ADD */
        Ins_ADD( args );
        break;

      case 0x61:  /* SUB */
        Ins_SUB( args );
        break;

      case 0x62:  /* DIV */
        Ins_DIV( exc, args );
        break;

      case 0x63:  /* MUL */
        Ins_MUL( args );
        break;

      case 0x64:  /* ABS */
        Ins_ABS( args );
        break;

      case 0x65:  /* NEG */
        Ins_NEG( args );
        break;

      case 0x66:  /* FLOOR */
        Ins_FLOOR( args );
        break;

      case 0x67:  /* CEILING */
        Ins_CEILING( args );
        break;

      case 0x68:  /* ROUND */
      case 0x69:  /* ROUND */
      case 0x6A:  /* ROUND */
      case 0x6B:  /* ROUND */
        Ins_ROUND( exc, args );
        break;

      case 0x6C:  /* NROUND */
      case 0x6D:  /* NROUND */
      case 0x6E:  /* NRRUND */
      case 0x6F:  /* NROUND */
        Ins_NROUND( exc, args );
        break;

      case 0x70:  /* WCVTF */
        Ins_WCVTF( exc, args );
        break;

      case 0x71:  /* DELTAP2 */
      case 0x72:  /* DELTAP3 */
        sub_000000014099D3B0( exc, args );
        break;

      case 0x73:  /* DELTAC0 */
      case 0x74:  /* DELTAC1 */
      case 0x75:  /* DELTAC2 */
        Ins_DELTAC( exc, args );
        break;

      case 0x76:  /* SROUND */
        Ins_SROUND( exc, args );
        break;

      case 0x77:  /* S45Round */
        Ins_S45ROUND( exc, args );
        break;

      case 0x78:  /* JROT */
        Ins_JROT( exc, args );
        break;

      case 0x79:  /* JROF */
        Ins_JROF( exc, args );
        break;

      case 0x7A:  /* ROFF */
        Ins_ROFF( exc );
        break;

      case 0x7B:  /* ???? */
        sub_000000014099D510( exc );
        break;

      case 0x7C:  /* RUTG */
        Ins_RUTG( exc );
        break;

      case 0x7D:  /* RDTG */
        Ins_RDTG( exc );
        break;

      case 0x7E:  /* SANGW */
        Ins_SANGW();
        break;

      case 0x7F:  /* AA */
        Ins_AA();
        break;

      case 0x80:  /* FLIPPT */
        Ins_FLIPPT( exc );
        break;

      case 0x81:  /* FLIPRGON */
        Ins_FLIPRGON( exc, args );
        break;

      case 0x82:  /* FLIPRGOFF */
        Ins_FLIPRGOFF( exc, args );
        break;

      case 0x83:  /* UNKNOWN */
      case 0x84:  /* UNKNOWN */
        sub_000000014099D510( exc );
        break;

      case 0x85:  /* SCANCTRL */
        Ins_SCANCTRL( exc, args );
        break;

      case 0x86:  /* SDPvTL */
      case 0x87:  /* SDPvTL */
        sub_000000014099B530( exc, args );
        break;

      case 0x88:  /* GETINFO */
        Ins_GETINFO( exc, args );
        break;

      case 0x89:  /* IDEF */
        Ins_IDEF( exc, args );
        break;

      case 0x8A:  /* ROLL */
        Ins_ROLL( args );
        break;

      case 0x8B:  /* MAX */
        Ins_MAX( args );
        break;

      case 0x8C:  /* MIN */
        Ins_MIN( args );
        break;

      case 0x8D:  /* SCANTYPE */
        Ins_SCANTYPE( exc, args );
        break;

      case 0x8E:  /* INSTCTRL */
        Ins_INSTCTRL( exc, args );
        break;

      case 0x8F:  /* ADJUST */
      case 0x90:  /* ADJUST */
        sub_000000014099D510( exc );
        break;

      case 0x91:
        /* it is the job of the application to `activate' GX handling, */
        /* this is, calling any of the GX API functions on the current */
        /* font to select a variation instance                         */
        if ( exc->face->blend )
          Ins_GETVARIATION( exc, args );
        else
          sub_000000014099D510( exc );
        break;

      case 0x92:
        /* there is at least one MS font (LaoUI.ttf version 5.01) that */
        /* uses IDEFs for 0x91 and 0x92; for this reason we activate   */
        /* GETDATA for GX fonts only, similar to GETVARIATION          */
        if ( exc->face->blend )
          Ins_GETDATA( args );
        else
          sub_000000014099D510( exc );
        break;

      default:
        if ( opcode >= 0xE0 )
          call_14099C480( exc, args );
        else if ( opcode >= 0xC0 )
          call_14099C200( exc, args );
        else if ( opcode >= 0xB8 )
          Ins_PUSHW( exc, args );
        else if ( opcode >= 0xB0 )
          Ins_PUSHB( exc, args );
        else
          sub_000000014099D510( exc );
      }
    }

    if ( exc->error )
    {
      switch ( exc->error )
      {
        /* looking for redefined instructions */
      case FT_Err_Invalid_Opcode:
        {
          TT_DefRecord*  def   = exc->IDefs;
          TT_DefRecord*  limit = def + exc->numIDefs;

          for ( ; def < limit; def++ )
          {
            if ( def->active && exc->opcode == (FT_Byte)def->opc )
            {
              TT_CallRec*  callrec;

              if ( exc->callTop >= exc->callSize )
              {
                exc->error = FT_Err_Invalid_Reference;
                goto LErrorLabel_;
              }

              callrec = &exc->callStack[exc->callTop];

              callrec->Caller_Range = exc->curRange;
              callrec->Caller_IP    = exc->IP + 1;
              callrec->Cur_Count    = 1;
              callrec->Def          = def;

              if ( Ins_Goto_CodeRange( exc,
                                       def->range,
                                       def->start ) == FAILURE )
                goto LErrorLabel_;

              goto LSuiteLabel_;
            }
          }
        }

        exc->error = FT_Err_Invalid_Opcode;
        goto LErrorLabel_;

      default:
        goto LErrorLabel_;

      }
    }

    exc->top = exc->new_top;

    if ( exc->step_ins )
      exc->IP += exc->length;

    /* increment instruction counter and check if we didn't */
    /* run this program for too long (e.g. infinite loops). */
    if ( ++ins_counter > TT_CONFIG_OPTION_MAX_RUNNABLE_OPCODES )
      return FT_Err_Execution_Too_Long;

  LSuiteLabel_:
    if ( exc->IP >= exc->codeSize )
    {
      if ( exc->callTop > 0 )
      {
        exc->error = FT_Err_Code_Overflow;
        goto LErrorLabel_;
      }
      else
        goto LNo_Error_;
    }
  } while ( !exc->instruction_trap );

LNo_Error_:
  FT_TRACE4(( "  %d instruction%s executed\n",
              ins_counter,
              ins_counter == 1 ? "" : "s" ));
  return FT_Err_Ok;

LErrorCodeOverflow_:
  exc->error = FT_Err_Code_Overflow;

LErrorLabel_:
  if ( exc->error && !exc->instruction_trap )
    FT_TRACE1(( "  The interpreter returned error 0x%x\n", exc->error ));

  return exc->error;
}
