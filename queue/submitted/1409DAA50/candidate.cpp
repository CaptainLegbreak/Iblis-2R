// gray_convert_glyph from the published source of FreeType 2.9.1 (src/smooth/ftgrays.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 2000-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

#define RAS_ARG   gray_PWorker  worker
#define ras  (*worker)
#define FT_RENDER_POOL_SIZE  16384L
#define FT_MAX_GRAY_POOL  ( FT_RENDER_POOL_SIZE / sizeof ( TCell ) )
#define FT_MIN( a, b )  ( (a) < (b) ? (a) : (b) )
#define ft_memset   memset
#define FT_MEM_SET( dest, byte, count )               \
          ft_memset( dest, byte, (FT_Offset)(count) )
#define FT_MEM_ZERO( dest, count )  FT_MEM_SET( dest, 0, count )
#define RAS_VAR   worker
#define ErrRaster_Memory_Overflow   Smooth_Err_Out_Of_Memory

typedef unsigned __int64 size_t;
typedef __int64 ptrdiff_t;
typedef size_t FT_Offset;
typedef ptrdiff_t FT_PtrDist;
typedef int TCoord;
typedef struct TCell_* PCell;
typedef struct TCell_
{
  unsigned char  unk0x000[0x18]; /* 0x000 */
} TCell;
typedef struct gray_TWorker_
{
  unsigned char  unk0x000[0x108]; /* 0x000 */
  TCoord min_ex, max_ex;          /* 0x108 */
  TCoord min_ey, max_ey;          /* 0x110 */
  unsigned char  unk0x118[0x8];   /* 0x118 */
  int invalid;                    /* 0x120 */
  unsigned char  unk0x124[0x4];   /* 0x124 */
  PCell* ycells;                  /* 0x128 */
  PCell cells;                    /* 0x130 */
  FT_PtrDist max_cells;           /* 0x138 */
  FT_PtrDist num_cells;           /* 0x140 */
  unsigned char  unk0x148[0x50];  /* 0x148 */
} gray_TWorker, *gray_PWorker;

enum
{
  Smooth_Err_Out_Of_Memory = 0x40
};

// gray_sweep
void sub_00000001409DA860(gray_PWorker worker);   // 0x00000001409DA860
// iblis: differs FreeType 2.9 declares it with these types; the ABI is the same
// gray_convert_glyph_inner
int sub_00000001409DA9E0(gray_PWorker worker);   // 0x00000001409DA9E0
// iblis: differs FreeType prototype; this unit spells the record types its own way

// 0x00000001409DAA50
int sub_00000001409DAA50(RAS_ARG)
{
  const TCoord  yMin = ras.min_ey;
  const TCoord  yMax = ras.max_ey;
  const TCoord  xMin = ras.min_ex;
  const TCoord  xMax = ras.max_ex;

  TCell    buffer[FT_MAX_GRAY_POOL];
  size_t   height = (size_t)( yMax - yMin );
  size_t   n = FT_MAX_GRAY_POOL / 8;
  TCoord   y;
  TCoord   bands[32];  /* enough to accommodate bisections */
  TCoord*  band;

  /* set up vertical bands */
  if ( height > n )
  {
    /* two divisions rounded up */
    n       = ( height + n - 1 ) / n;
    height  = ( height + n - 1 ) / n;
  }

  /* memory management */
  n = ( height * sizeof ( PCell ) + sizeof ( TCell ) - 1 ) / sizeof ( TCell );

  ras.cells     = buffer + n;
  ras.max_cells = (FT_PtrDist)( FT_MAX_GRAY_POOL - n );
  ras.ycells    = (PCell*)buffer;

  for ( y = yMin; y < yMax; )
  {
    ras.min_ey = y;
    y         += height;
    ras.max_ey = FT_MIN( y, yMax );

    band    = bands;
    band[1] = xMin;
    band[0] = xMax;

    do
    {
      TCoord  width = band[0] - band[1];
      int     error;

      FT_MEM_ZERO( ras.ycells, height * sizeof ( PCell ) );

      ras.num_cells = 0;
      ras.invalid   = 1;
      ras.min_ex    = band[1];
      ras.max_ex    = band[0];

      error = sub_00000001409DA9E0( RAS_VAR );

      if ( !error )
      {
        sub_00000001409DA860( RAS_VAR );
        band--;
        continue;
      }
      else if ( error != ErrRaster_Memory_Overflow )
        return 1;

      /* render pool overflow; we will reduce the render band by half */
      width >>= 1;

      /* this should never happen even with tiny rendering pool */
      if ( width == 0 )
      {
        return 1;
      }

      band++;
      band[1]  = band[0];
      band[0] += width;
    } while ( band >= bands );
  }

  return 0;
}
