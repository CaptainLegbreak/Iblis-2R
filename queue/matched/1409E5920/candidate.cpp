// sfnt_get_ps_name from the published source of FreeType 2.9.1 (src/sfnt/sfdriver.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 1996-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

#define NULL  0
#define FT_IS_NAMED_INSTANCE( face ) \
          ( (face)->face_index & 0x7FFF0000L )
#define FT_FACE( x )          ( (FT_Face)(x) )
#define FT_FACE_FLAG_VARIATION         ( 1L << 15 )
#define FT_IS_VARIATION( face ) \
          ( (face)->face_flags & FT_FACE_FLAG_VARIATION )
#define IS_WIN( n )  ( (n)->platformID == 3                             && \
                       ( (n)->encodingID == 1 || (n)->encodingID == 0 ) && \
                       (n)->languageID == 0x409                         )
#define IS_APPLE( n )  ( (n)->platformID == 1 && \
                         (n)->encodingID == 0 && \
                         (n)->languageID == 0 )
#define TT_NAME_ID_PS_NAME                6

typedef struct FT_MemoryRec_* FT_Memory;
struct FT_MemoryRec_;
typedef struct FT_StreamRec_* FT_Stream;
typedef struct FT_StreamRec_
{
  unsigned char  unk0x000[0x30]; /* 0x000 */
  FT_Memory memory;              /* 0x030 */
  unsigned char  unk0x038[0x10]; /* 0x038 */
} FT_StreamRec;
typedef unsigned char FT_Bool;
typedef unsigned short FT_UShort;
typedef signed int FT_Int;
typedef signed long FT_Long;
typedef struct FT_FaceRec_* FT_Face;
typedef struct FT_FaceRec_
{
  unsigned char  unk0x000[0x4];  /* 0x000 */
  FT_Long face_index;            /* 0x004 */
  FT_Long face_flags;            /* 0x008 */
  unsigned char  unk0x00C[0x8C]; /* 0x00C */
  FT_Memory memory;              /* 0x098 */
  FT_Stream stream;              /* 0x0A0 */
  unsigned char  unk0x0A8[0x30]; /* 0x0A8 */
} FT_FaceRec;
typedef struct TT_NameRec_
{
  FT_UShort platformID;         /* 0x000 */
  FT_UShort encodingID;         /* 0x002 */
  FT_UShort languageID;         /* 0x004 */
  FT_UShort nameID;             /* 0x006 */
  FT_UShort stringLength;       /* 0x008 */
  unsigned char  unk0x00A[0xE]; /* 0x00A */
} TT_NameRec, *TT_Name;
typedef struct TT_NameTableRec_
{
  unsigned char  unk0x000[0x10]; /* 0x000 */
  TT_NameRec* names;             /* 0x010 */
  unsigned char  unk0x018[0x10]; /* 0x018 */
  FT_Stream stream;              /* 0x028 */
} TT_NameTableRec, *TT_NameTable;
typedef struct GX_BlendRec_ *GX_Blend;
typedef struct TT_FaceRec_* TT_Face;
typedef struct TT_FaceRec_
{
  FT_FaceRec root;                /* 0x000 */
  unsigned char  unk0x0D8[0xF8];  /* 0x0D8 */
  FT_UShort num_names;            /* 0x1D0 */
  unsigned char  unk0x1D2[0x6];   /* 0x1D2 */
  TT_NameTableRec name_table;     /* 0x1D8 */
  unsigned char  unk0x208[0x1B0]; /* 0x208 */
  const char* postscript_name;    /* 0x3B8 */
  unsigned char  unk0x3C0[0x10];  /* 0x3C0 */
  GX_Blend blend;                 /* 0x3D0 */
  unsigned char  unk0x3D8[0xB8];  /* 0x3D8 */
} TT_FaceRec;
typedef int (*char_type_func)( int c );

// sfnt_is_postscript
int sub_00000001409E4A70(int c);   // 0x00000001409E4A70
// iblis: differs FreeType 2.9 declares it with these types; the ABI is the same
// get_win_string
char* sub_00000001409E4DD0(FT_Memory memory, FT_Stream stream, TT_Name entry, char_type_func char_type, FT_Bool report_invalid_characters);   // 0x00000001409E4DD0
// iblis: differs FreeType 2.9 declares it with these types; the ABI is the same
// get_apple_string
char* sub_00000001409E4F10(FT_Memory memory, FT_Stream stream, TT_Name entry, char_type_func char_type, FT_Bool report_invalid_characters);   // 0x00000001409E4F10
// iblis: differs FreeType 2.9 declares it with these types; the ABI is the same
// sfnt_get_var_ps_name
const char* sub_00000001409E52B0(TT_Face face);   // 0x00000001409E52B0

static FT_Bool sfnt_get_name_id(TT_Face face, FT_UShort id, FT_Int *win, FT_Int *apple)
{
  FT_Int  n;

  *win   = -1;
  *apple = -1;

  for ( n = 0; n < face->num_names; n++ )
  {
    TT_Name  name = face->name_table.names + n;

    if ( name->nameID == id && name->stringLength > 0 )
    {
      if ( IS_WIN( name ) )
        *win = n;

      if ( IS_APPLE( name ) )
        *apple = n;
    }
  }

  return ( *win >= 0 ) || ( *apple >= 0 );
}

// 0x00000001409E5920
const char* sub_00000001409E5920(TT_Face face)
{
  FT_Int       found, win, apple;
  const char*  result = NULL;

  if ( face->postscript_name )
    return face->postscript_name;

  if ( face->blend                                 &&
       ( FT_IS_NAMED_INSTANCE( FT_FACE( face ) ) ||
         FT_IS_VARIATION( FT_FACE( face ) )      ) )
  {
    face->postscript_name = sub_00000001409E52B0( face );
    return face->postscript_name;
  }

  /* scan the name table to see whether we have a Postscript name here, */
  /* either in Macintosh or Windows platform encodings                  */
  found = sfnt_get_name_id( face, TT_NAME_ID_PS_NAME, &win, &apple );
  if ( !found )
    return NULL;

  /* prefer Windows entries over Apple */
  if ( win != -1 )
    result = sub_00000001409E4DD0( face->root.memory,
                             face->name_table.stream,
                             face->name_table.names + win,
                             sub_00000001409E4A70,
                             1 );
  else
    result = sub_00000001409E4F10( face->root.memory,
                               face->name_table.stream,
                               face->name_table.names + apple,
                               sub_00000001409E4A70,
                               1 );

  face->postscript_name = result;

  return result;
}
