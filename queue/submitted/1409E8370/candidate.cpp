// tt_face_find_bdf_prop from the published source of FreeType 2.9.1 (src/sfnt/ttbdf.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 2005-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

extern "C" void* memchr(const void* p, int c, unsigned long long nSize);
extern "C" unsigned long long strlen(const char* sz);
extern "C" int strncmp(const char* szLeft, const char* szRight, unsigned long long nSize);

#define FT_FACE( x )          ( (FT_Face)(x) )
#define ft_strlen   strlen
#define FT_UINT16( x )  ( (FT_UInt16)(x) )
#define FT_BYTE_( p, i )  ( ((const FT_Byte*)(p))[(i)] )
#define FT_BYTE_U16( p, i, s )  ( FT_UINT16( FT_BYTE_( p, i ) ) << (s) )
#define FT_PEEK_USHORT( p )  FT_UINT16( FT_BYTE_U16( p, 0, 8 ) | \
                                        FT_BYTE_U16( p, 1, 0 ) )
#define FT_NEXT_USHORT( buffer )                                            \
          ( (unsigned short)( buffer += 2, FT_PEEK_USHORT( buffer - 2 ) ) )
#define FT_UINT32( x )  ( (FT_UInt32)(x) )
#define FT_BYTE_U32( p, i, s )  ( FT_UINT32( FT_BYTE_( p, i ) ) << (s) )
#define FT_PEEK_ULONG( p )  FT_UINT32( FT_BYTE_U32( p, 0, 24 ) | \
                                       FT_BYTE_U32( p, 1, 16 ) | \
                                       FT_BYTE_U32( p, 2,  8 ) | \
                                       FT_BYTE_U32( p, 3,  0 ) )
#define ft_strncmp  strncmp
#define ft_memchr   memchr

typedef unsigned __int64 size_t;
typedef unsigned short FT_UInt16;
typedef signed int FT_Int32;
typedef unsigned int FT_UInt32;
typedef struct FT_StreamRec_* FT_Stream;
typedef struct FT_StreamRec_
{
  unsigned char  unk0x000[0x8];  /* 0x000 */
  unsigned long size;            /* 0x008 */
  unsigned char  unk0x00C[0x3C]; /* 0x00C */
} FT_StreamRec;
typedef unsigned char FT_Bool;
typedef unsigned char FT_Byte;
typedef unsigned short FT_UShort;
typedef unsigned int FT_UInt;
typedef unsigned long FT_ULong;
typedef int FT_Error;
typedef size_t FT_Offset;
typedef struct FT_FaceRec_* FT_Face;
typedef struct FT_SizeRec_* FT_Size;
typedef struct FT_FaceRec_
{
  unsigned char  unk0x000[0x80]; /* 0x000 */
  FT_Size size;                  /* 0x080 */
  unsigned char  unk0x088[0x18]; /* 0x088 */
  FT_Stream stream;              /* 0x0A0 */
  unsigned char  unk0x0A8[0x30]; /* 0x0A8 */
} FT_FaceRec;
typedef struct FT_Size_Metrics_
{
  unsigned char  unk0x000[0x2];  /* 0x000 */
  FT_UShort y_ppem;              /* 0x002 */
  unsigned char  unk0x004[0x18]; /* 0x004 */
} FT_Size_Metrics;
typedef struct FT_SizeRec_
{
  unsigned char  unk0x000[0x18]; /* 0x000 */
  FT_Size_Metrics metrics;       /* 0x018 */
  unsigned char  unk0x034[0xC];  /* 0x034 */
} FT_SizeRec;
typedef struct TT_BDFRec_
{
  FT_Byte* table;               /* 0x000 */
  unsigned char  unk0x008[0x8]; /* 0x008 */
  FT_Byte* strings;             /* 0x010 */
  FT_ULong strings_size;        /* 0x018 */
  FT_UInt num_strikes;          /* 0x01C */
  FT_Bool loaded;               /* 0x020 */
  unsigned char  unk0x021[0x7]; /* 0x021 */
} TT_BDFRec, *TT_BDF;
typedef struct TT_FaceRec_* TT_Face;
typedef struct TT_FaceRec_
{
  unsigned char  unk0x000[0x458]; /* 0x000 */
  TT_BDFRec bdf;                  /* 0x458 */
  unsigned char  unk0x480[0x10];  /* 0x480 */
} TT_FaceRec;
typedef enum BDF_PropertyType_
  {
    BDF_PROPERTY_TYPE_NONE = 0,
    BDF_PROPERTY_TYPE_ATOM = 1,
    BDF_PROPERTY_TYPE_INTEGER = 2,
    BDF_PROPERTY_TYPE_CARDINAL = 3
  } BDF_PropertyType;
typedef struct BDF_PropertyRec_
{
  BDF_PropertyType type;                           /* 0x000 */
  unsigned char  unk0x004[0x4];                    /* 0x004 */
  union { const char* atom; FT_Int32 integer; FT_UInt32 cardinal; } u; /* 0x008 */
} BDF_PropertyRec;

enum
{
  FT_Err_Ok = 0,
  FT_Err_Invalid_Argument = 6
};

// tt_face_load_bdf_props
FT_Error sub_00000001409E8110(TT_Face face, FT_Stream stream);   // 0x00000001409E8110

// 0x00000001409E8370
FT_Error sub_00000001409E8370(TT_Face face, const char* property_name, BDF_PropertyRec *aprop)
{
  TT_BDF     bdf   = &face->bdf;
  FT_Size    size  = FT_FACE(face)->size;
  FT_Error   error = FT_Err_Ok;
  FT_Byte*   p;
  FT_UInt    count;
  FT_Byte*   strike;
  FT_Offset  property_len;

  aprop->type = BDF_PROPERTY_TYPE_NONE;

  if ( bdf->loaded == 0 )
  {
    error = sub_00000001409E8110( face, FT_FACE( face )->stream );
    if ( error )
      goto Exit;
  }

  count  = bdf->num_strikes;
  p      = bdf->table + 8;
  strike = p + 4 * count;

  error = FT_Err_Invalid_Argument;

  if ( !size || !property_name )
    goto Exit;

  property_len = ft_strlen( property_name );
  if ( property_len == 0 )
    goto Exit;

  for ( ; count > 0; count-- )
  {
    FT_UInt  _ppem  = FT_NEXT_USHORT( p );
    FT_UInt  _count = FT_NEXT_USHORT( p );

    if ( _ppem == size->metrics.y_ppem )
    {
      count = _count;
      goto FoundStrike;
    }

    strike += 10 * _count;
  }
  goto Exit;

FoundStrike:
  p = strike;
  for ( ; count > 0; count-- )
  {
    FT_UInt  type = FT_PEEK_USHORT( p + 4 );

    if ( ( type & 0x10 ) != 0 )
    {
      FT_UInt32  name_offset = FT_PEEK_ULONG( p     );
      FT_UInt32  value       = FT_PEEK_ULONG( p + 6 );

      /* be a bit paranoid for invalid entries here */
      if ( name_offset < bdf->strings_size                    &&
           property_len < bdf->strings_size - name_offset     &&
           ft_strncmp( property_name,
                       (const char*)bdf->strings + name_offset,
                       bdf->strings_size - name_offset ) == 0 )
      {
        switch ( type & 0x0F )
        {
        case 0x00:  /* string */
        case 0x01:  /* atoms */
          /* check that the content is really 0-terminated */
          if ( value < bdf->strings_size &&
               ft_memchr( bdf->strings + value, 0, bdf->strings_size ) )
          {
            aprop->type   = BDF_PROPERTY_TYPE_ATOM;
            aprop->u.atom = (const char*)bdf->strings + value;
            error         = FT_Err_Ok;
            goto Exit;
          }
          break;

        case 0x02:
          aprop->type      = BDF_PROPERTY_TYPE_INTEGER;
          aprop->u.integer = (FT_Int32)value;
          error            = FT_Err_Ok;
          goto Exit;

        case 0x03:
          aprop->type       = BDF_PROPERTY_TYPE_CARDINAL;
          aprop->u.cardinal = value;
          error             = FT_Err_Ok;
          goto Exit;

        default:
          ;
        }
      }
    }
    p += 10;
  }

Exit:
  return error;
}
