// Ins_IP from the published source of FreeType 2.9.1 (src/truetype/ttinterp.c, src/base/ftcalc.c),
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
typedef unsigned short FT_UShort;
typedef signed int FT_Int;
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
  unsigned char  unk0x000[0x2];  /* 0x000 */
  FT_UShort rp1;                 /* 0x002 */
  FT_UShort rp2;                 /* 0x004 */
  unsigned char  unk0x006[0xE];  /* 0x006 */
  FT_Long loop;                  /* 0x014 */
  unsigned char  unk0x018[0x24]; /* 0x018 */
  FT_UShort gep0;                /* 0x03C */
  FT_UShort gep1;                /* 0x03E */
  FT_UShort gep2;                /* 0x040 */
  unsigned char  unk0x042[0x2];  /* 0x042 */
} TT_GraphicsState;
typedef void (*TT_Move_Func)( TT_ExecContext exc, TT_GlyphZone zone, FT_UShort point, FT_F26Dot6 distance );
typedef FT_F26Dot6 (*TT_Project_Func)( TT_ExecContext exc, FT_Pos dx, FT_Pos dy );
typedef struct TT_ExecContextRec_
{
  unsigned char  unk0x000[0x18];                   /* 0x000 */
  FT_Error error;                                  /* 0x018 */
  FT_Long top;                                     /* 0x01C */
  unsigned char  unk0x020[0x8];                    /* 0x020 */
  FT_Long* stack;                                  /* 0x028 */
  FT_Long args;                                    /* 0x030 */
  FT_Long new_top;                                 /* 0x034 */
  TT_GlyphZoneRec zp0, zp1, zp2, pts, twilight;    /* 0x038 */
  unsigned char  unk0x178[0x4];                    /* 0x178 */
  FT_Size_Metrics metrics;                         /* 0x17C */
  unsigned char  unk0x198[0x28];                   /* 0x198 */
  TT_GraphicsState GS;                             /* 0x1C0 */
  unsigned char  unk0x204[0x111];                  /* 0x204 */
  FT_Bool pedantic_hinting;                        /* 0x315 */
  unsigned char  unk0x316[0x12];                   /* 0x316 */
  TT_Project_Func func_project, func_dualproj, func_freeProj; /* 0x328 */
  TT_Move_Func func_move;                          /* 0x340 */
  unsigned char  unk0x348[0x40];                   /* 0x348 */
} TT_ExecContextRec;

// FT_MulDiv
FT_Long sub_00000001409D57E0(FT_Long a_, FT_Long b_, FT_Long c_);   // 0x00000001409D57E0
// iblis: differs FreeType 2.9 declares it with these types; the ABI is the same

static __forceinline FT_Long FT_MulFix(FT_Long a_, FT_Long b_)
{

  FT_Int64  ab = (FT_Int64)a_ * (FT_Int64)b_;

  /* this requires arithmetic right shift of signed numbers */
  return (FT_Long)( ( ab + 0x8000L - ( ab < 0 ) ) >> 16 );

}

// 0x0000000140A0F7F0
void sub_0000000140A0F7F0(TT_ExecContext exc)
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
        new_dist = sub_00000001409D57E0( org_dist, cur_range, old_range );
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
