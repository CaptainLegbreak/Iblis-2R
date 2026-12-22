// gray_render_conic from the published source of FreeType 2.9.1 (src/smooth/ftgrays.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 2000-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

#define RAS_ARG_  gray_PWorker  worker,
#define PIXEL_BITS  8
#define ONE_PIXEL       ( 1 << PIXEL_BITS )
#define UPSCALE( x )    ( (x) * ( ONE_PIXEL >> 6 ) )
#define ras  (*worker)
#define TRUNC( x )      ( (TCoord)( (x) >> PIXEL_BITS ) )
#define FT_ABS( a )     ( (a) < 0 ? -(a) : (a) )
#define RAS_VAR_  worker,

typedef signed long FT_Pos;
typedef struct FT_Vector_
{
  FT_Pos x; /* 0x000 */
  FT_Pos y; /* 0x004 */
} FT_Vector;
typedef long TPos;
typedef int TCoord;
typedef struct gray_TWorker_
{
  unsigned char  unk0x000[0x110]; /* 0x000 */
  TCoord min_ey, max_ey;          /* 0x110 */
  unsigned char  unk0x118[0x30];  /* 0x118 */
  TPos x, y;                      /* 0x148 */
  unsigned char  unk0x150[0x48];  /* 0x150 */
} gray_TWorker, *gray_PWorker;

// gray_render_line
void sub_00000001409D9E00(gray_PWorker worker, TPos to_x, TPos to_y);   // 0x00000001409D9E00
// iblis: differs FreeType prototype; this unit spells the record types its own way

static void gray_split_conic(FT_Vector* base)
{
  TPos  a, b;

  base[4].x = base[2].x;
  b = base[1].x;
  a = base[3].x = ( base[2].x + b ) / 2;
  b = base[1].x = ( base[0].x + b ) / 2;
  base[2].x = ( a + b ) / 2;

  base[4].y = base[2].y;
  b = base[1].y;
  a = base[3].y = ( base[2].y + b ) / 2;
  b = base[1].y = ( base[0].y + b ) / 2;
  base[2].y = ( a + b ) / 2;
}

// 0x00000001409DA180
void sub_00000001409DA180(RAS_ARG_ const FT_Vector* control, const FT_Vector* to)
{
  FT_Vector   bez_stack[16 * 2 + 1];  /* enough to accommodate bisections */
  FT_Vector*  arc = bez_stack;
  TPos        dx, dy;
  int         draw, split;

  arc[0].x = UPSCALE( to->x );
  arc[0].y = UPSCALE( to->y );
  arc[1].x = UPSCALE( control->x );
  arc[1].y = UPSCALE( control->y );
  arc[2].x = ras.x;
  arc[2].y = ras.y;

  /* short-cut the arc that crosses the current band */
  if ( ( TRUNC( arc[0].y ) >= ras.max_ey &&
         TRUNC( arc[1].y ) >= ras.max_ey &&
         TRUNC( arc[2].y ) >= ras.max_ey ) ||
       ( TRUNC( arc[0].y ) <  ras.min_ey &&
         TRUNC( arc[1].y ) <  ras.min_ey &&
         TRUNC( arc[2].y ) <  ras.min_ey ) )
  {
    ras.x = arc[0].x;
    ras.y = arc[0].y;
    return;
  }

  dx = FT_ABS( arc[2].x + arc[0].x - 2 * arc[1].x );
  dy = FT_ABS( arc[2].y + arc[0].y - 2 * arc[1].y );
  if ( dx < dy )
    dx = dy;

  /* We can calculate the number of necessary bisections because  */
  /* each bisection predictably reduces deviation exactly 4-fold. */
  /* Even 32-bit deviation would vanish after 16 bisections.      */
  draw = 1;
  while ( dx > ONE_PIXEL / 4 )
  {
    dx   >>= 2;
    draw <<= 1;
  }

  /* We use decrement counter to count the total number of segments */
  /* to draw starting from 2^level. Before each draw we split as    */
  /* many times as there are trailing zeros in the counter.         */
  do
  {
    split = 1;
    while ( ( draw & split ) == 0 )
    {
      gray_split_conic( arc );
      arc += 2;
      split <<= 1;
    }

    sub_00000001409D9E00( RAS_VAR_ arc[0].x, arc[0].y );
    arc -= 2;

  } while ( --draw );
}
