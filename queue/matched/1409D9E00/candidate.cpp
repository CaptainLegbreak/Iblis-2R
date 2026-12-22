// gray_render_line from the published source of FreeType 2.9.1 (src/smooth/ftgrays.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 2000-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

#define RAS_ARG_  gray_PWorker  worker,
#define PIXEL_BITS  8
#define TRUNC( x )      ( (TCoord)( (x) >> PIXEL_BITS ) )
#define ras  (*worker)
#define ONE_PIXEL       ( 1 << PIXEL_BITS )
#define SUBPIXELS( x )  ( (TPos)(x) * ONE_PIXEL )
#define RAS_VAR_  worker,
#define ULONG_MAX 0xffffffffUL
#define FT_ULONG_MAX  ULONG_MAX
#define FT_UDIVPREP( c, b )                                        \
  long  b ## _r = c ? (long)( FT_ULONG_MAX >> PIXEL_BITS ) / ( b ) \
                    : 0
#define CHAR_BIT 8
#define FT_CHAR_BIT   CHAR_BIT
#define FT_UDIV( a, b )                                        \
  ( ( (unsigned long)( a ) * (unsigned long)( b ## _r ) ) >>   \
    ( sizeof( long ) * FT_CHAR_BIT - PIXEL_BITS ) )

typedef long TPos;
typedef int TCoord;
typedef int TArea;
typedef struct gray_TWorker_
{
  unsigned char  unk0x000[0x110]; /* 0x000 */
  TCoord min_ey, max_ey;          /* 0x110 */
  TArea area;                     /* 0x118 */
  TCoord cover;                   /* 0x11C */
  unsigned char  unk0x120[0x28];  /* 0x120 */
  TPos x, y;                      /* 0x148 */
  unsigned char  unk0x150[0x48];  /* 0x150 */
} gray_TWorker, *gray_PWorker;

// gray_set_cell
void sub_00000001409D9D50(gray_PWorker worker, TCoord ex, TCoord ey);   // 0x00000001409D9D50
// iblis: differs FreeType prototype; this unit spells the record types its own way

// 0x00000001409D9E00
void sub_00000001409D9E00(RAS_ARG_ TPos to_x, TPos to_y)
{
  TPos    dx, dy, fx1, fy1, fx2, fy2;
  TCoord  ex1, ex2, ey1, ey2;

  ey1 = TRUNC( ras.y );
  ey2 = TRUNC( to_y );

  /* perform vertical clipping */
  if ( ( ey1 >= ras.max_ey && ey2 >= ras.max_ey ) ||
       ( ey1 <  ras.min_ey && ey2 <  ras.min_ey ) )
    goto End;

  ex1 = TRUNC( ras.x );
  ex2 = TRUNC( to_x );

  fx1 = ras.x - SUBPIXELS( ex1 );
  fy1 = ras.y - SUBPIXELS( ey1 );

  dx = to_x - ras.x;
  dy = to_y - ras.y;

  if ( ex1 == ex2 && ey1 == ey2 )       /* inside one cell */
    ;
  else if ( dy == 0 ) /* ex1 != ex2 */  /* any horizontal line */
  {
    ex1 = ex2;
    sub_00000001409D9D50( RAS_VAR_ ex1, ey1 );
  }
  else if ( dx == 0 )
  {
    if ( dy > 0 )                       /* vertical line up */
      do
      {
        fy2 = ONE_PIXEL;
        ras.cover += ( fy2 - fy1 );
        ras.area  += ( fy2 - fy1 ) * fx1 * 2;
        fy1 = 0;
        ey1++;
        sub_00000001409D9D50( RAS_VAR_ ex1, ey1 );
      } while ( ey1 != ey2 );
    else                                /* vertical line down */
      do
      {
        fy2 = 0;
        ras.cover += ( fy2 - fy1 );
        ras.area  += ( fy2 - fy1 ) * fx1 * 2;
        fy1 = ONE_PIXEL;
        ey1--;
        sub_00000001409D9D50( RAS_VAR_ ex1, ey1 );
      } while ( ey1 != ey2 );
  }
  else                                  /* any other line */
  {
    TPos  prod = dx * fy1 - dy * fx1;
    FT_UDIVPREP( ex1 != ex2, dx );
    FT_UDIVPREP( ey1 != ey2, dy );

    /* The fundamental value `prod' determines which side and the  */
    /* exact coordinate where the line exits current cell.  It is  */
    /* also easily updated when moving from one cell to the next.  */
    do
    {
      if      ( prod                                   <= 0 &&
                prod - dx * ONE_PIXEL                  >  0 ) /* left */
      {
        fx2 = 0;
        fy2 = (TPos)FT_UDIV( -prod, -dx );
        prod -= dy * ONE_PIXEL;
        ras.cover += ( fy2 - fy1 );
        ras.area  += ( fy2 - fy1 ) * ( fx1 + fx2 );
        fx1 = ONE_PIXEL;
        fy1 = fy2;
        ex1--;
      }
      else if ( prod - dx * ONE_PIXEL                  <= 0 &&
                prod - dx * ONE_PIXEL + dy * ONE_PIXEL >  0 ) /* up */
      {
        prod -= dx * ONE_PIXEL;
        fx2 = (TPos)FT_UDIV( -prod, dy );
        fy2 = ONE_PIXEL;
        ras.cover += ( fy2 - fy1 );
        ras.area  += ( fy2 - fy1 ) * ( fx1 + fx2 );
        fx1 = fx2;
        fy1 = 0;
        ey1++;
      }
      else if ( prod - dx * ONE_PIXEL + dy * ONE_PIXEL <= 0 &&
                prod                  + dy * ONE_PIXEL >= 0 ) /* right */
      {
        prod += dy * ONE_PIXEL;
        fx2 = ONE_PIXEL;
        fy2 = (TPos)FT_UDIV( prod, dx );
        ras.cover += ( fy2 - fy1 );
        ras.area  += ( fy2 - fy1 ) * ( fx1 + fx2 );
        fx1 = 0;
        fy1 = fy2;
        ex1++;
      }
      else /* ( prod                  + dy * ONE_PIXEL <  0 &&
                prod                                   >  0 )    down */
      {
        fx2 = (TPos)FT_UDIV( prod, -dy );
        fy2 = 0;
        prod += dx * ONE_PIXEL;
        ras.cover += ( fy2 - fy1 );
        ras.area  += ( fy2 - fy1 ) * ( fx1 + fx2 );
        fx1 = fx2;
        fy1 = ONE_PIXEL;
        ey1--;
      }

      sub_00000001409D9D50( RAS_VAR_ ex1, ey1 );
    } while ( ex1 != ex2 || ey1 != ey2 );
  }

  fx2 = to_x - SUBPIXELS( ex2 );
  fy2 = to_y - SUBPIXELS( ey2 );

  ras.cover += ( fy2 - fy1 );
  ras.area  += ( fy2 - fy1 ) * ( fx1 + fx2 );

End:
  ras.x       = to_x;
  ras.y       = to_y;
}
