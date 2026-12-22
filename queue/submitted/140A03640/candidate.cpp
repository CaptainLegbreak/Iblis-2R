// FreeType 2.9.1 (src/psnames/psmodule.c): compare_uni_maps.

#define VARIANT_BIT         0x80000000UL
#define BASE_GLYPH( code )  ( (FT_UInt32)( (code) & ~VARIANT_BIT ) )

typedef unsigned int FT_UInt32;
typedef struct PS_UniMap_
{
  FT_UInt32 unicode;            /* 0x000 */
  unsigned char  unk0x004[0x4]; /* 0x004 */
} PS_UniMap;

// 0x0000000140A03640
int sub_0000000140A03640(const void* a, const void* b)
{
  PS_UniMap*  map1 = (PS_UniMap*)a;
  PS_UniMap*  map2 = (PS_UniMap*)b;
  FT_UInt32   unicode1 = BASE_GLYPH( map1->unicode );
  FT_UInt32   unicode2 = BASE_GLYPH( map2->unicode );

  /* sort base glyphs before glyph variants */
  if ( unicode1 == unicode2 )
  {
    if ( map1->unicode > map2->unicode )
      return 1;
    else if ( map1->unicode < map2->unicode )
      return -1;
    else
      return 0;
  }
  else
  {
    if ( unicode1 > unicode2 )
      return 1;
    else if ( unicode1 < unicode2 )
      return -1;
    else
      return 0;
  }
}
