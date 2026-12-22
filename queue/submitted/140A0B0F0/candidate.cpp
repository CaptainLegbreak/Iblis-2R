// TT_Set_Named_Instance from the published source of FreeType 2.9.1 (src/truetype/ttgxvar.c, src/base/ftutil.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 2004-2018 by David Turner, Robert Wilhelm, Werner Lemberg, and George Williams.
// Copyright 2002-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

#define FT_SET_ERROR( expression ) \
          ( ( error = (expression) ) != 0 )
#define NULL  0
#define FT_BEGIN_STMNT  do {
#define FT_END_STMNT    } while ( 0 )
#define FT_MEM_FREE( ptr )                \
          FT_BEGIN_STMNT                  \
            ft_mem_free( memory, (ptr) ); \
            (ptr) = NULL;                 \
          FT_END_STMNT
#define FT_FREE( ptr )  FT_MEM_FREE( ptr )
#define FT_FACE_FLAG_VARIATION         ( 1L << 15 )

typedef struct FT_MemoryRec_* FT_Memory;
typedef void (*FT_Free_Func)( FT_Memory memory, void* block );
struct FT_MemoryRec_
{
  unsigned char  unk0x000[0x10]; /* 0x000 */
  FT_Free_Func free;             /* 0x010 */
  unsigned char  unk0x018[0x8];  /* 0x018 */
};
typedef char FT_String;
typedef unsigned short FT_UShort;
typedef unsigned int FT_UInt;
typedef signed long FT_Long;
typedef signed long FT_Fixed;
typedef int FT_Error;
typedef struct FT_FaceRec_
{
  unsigned char  unk0x000[0x4];  /* 0x000 */
  FT_Long face_index;            /* 0x004 */
  FT_Long face_flags;            /* 0x008 */
  FT_Long style_flags;           /* 0x00C */
  unsigned char  unk0x010[0x10]; /* 0x010 */
  FT_String* style_name;         /* 0x020 */
  unsigned char  unk0x028[0x70]; /* 0x028 */
  FT_Memory memory;              /* 0x098 */
  unsigned char  unk0x0A0[0x38]; /* 0x0A0 */
} FT_FaceRec;
typedef struct FT_Var_Named_Style_
{
  FT_Fixed* coords;             /* 0x000 */
  FT_UInt strid;                /* 0x008 */
  unsigned char  unk0x00C[0x4]; /* 0x00C */
} FT_Var_Named_Style;
typedef struct FT_MM_Var_
{
  FT_UInt num_axis;               /* 0x000 */
  unsigned char  unk0x004[0x14];  /* 0x004 */
  FT_Var_Named_Style* namedstyle; /* 0x018 */
} FT_MM_Var;
typedef struct GX_BlendRec_ *GX_Blend;
typedef struct TT_FaceRec_* TT_Face;
typedef struct TT_FaceRec_
{
  FT_FaceRec root;                /* 0x000 */
  unsigned char  unk0x0D8[0x1F8]; /* 0x0D8 */
  void* sfnt;                     /* 0x2D0 */
  unsigned char  unk0x2D8[0xF8];  /* 0x2D8 */
  GX_Blend blend;                 /* 0x3D0 */
  unsigned char  unk0x3D8[0xB8];  /* 0x3D8 */
} TT_FaceRec;
typedef FT_Error (*TT_Get_Name_Func)( TT_Face face, FT_UShort nameid, FT_String** name );
typedef struct SFNT_Interface_
{
  unsigned char  unk0x000[0xE8]; /* 0x000 */
  TT_Get_Name_Func get_name;     /* 0x0E8 */
  unsigned char  unk0x0F0[0x8];  /* 0x0F0 */
} SFNT_Interface;
typedef SFNT_Interface* SFNT_Service;
typedef struct GX_BlendRec_
{
  FT_UInt num_axis;              /* 0x000 */
  unsigned char  unk0x004[0x4];  /* 0x004 */
  FT_Fixed* coords;              /* 0x008 */
  unsigned char  unk0x010[0x8];  /* 0x010 */
  FT_MM_Var* mmvar;              /* 0x018 */
  unsigned char  unk0x020[0x70]; /* 0x020 */
} GX_BlendRec;

enum
{
  FT_Err_Invalid_Argument = 6
};

// TT_Get_MM_Var
FT_Error sub_0000000140A09FA0(TT_Face face, FT_MM_Var* *master);   // 0x0000000140A09FA0
// TT_Set_Var_Design
FT_Error sub_0000000140A0AD80(TT_Face face, FT_UInt num_coords, FT_Fixed* coords);   // 0x0000000140A0AD80

static __forceinline void ft_mem_free(FT_Memory memory, const void *P)
{
    if ( P )
      memory->free( memory, (void*)P );
  }

// 0x0000000140A0B0F0
FT_Error sub_0000000140A0B0F0(TT_Face face, FT_UInt instance_index)
{
  FT_Error    error = FT_Err_Invalid_Argument;
  GX_Blend    blend;
  FT_MM_Var*  mmvar;

  FT_UInt  num_instances;

  if ( !face->blend )
  {
    if ( FT_SET_ERROR( sub_0000000140A09FA0( face, NULL ) ) )
      goto Exit;
  }

  blend = face->blend;
  mmvar = blend->mmvar;

  num_instances = (FT_UInt)face->root.style_flags >> 16;

  /* `instance_index' starts with value 1, thus `>' */
  if ( instance_index > num_instances )
    goto Exit;

  if ( instance_index > 0 && mmvar->namedstyle )
  {
    FT_Memory     memory = face->root.memory;
    SFNT_Service  sfnt   = (SFNT_Service)face->sfnt;

    FT_Var_Named_Style*  named_style;
    FT_String*           style_name;

    named_style = mmvar->namedstyle + instance_index - 1;

    error = sfnt->get_name( face,
                            (FT_UShort)named_style->strid,
                            &style_name );
    if ( error )
      goto Exit;

    /* set (or replace) style name */
    FT_FREE( face->root.style_name );
    face->root.style_name = style_name;

    /* finally, select the named instance */
    error = sub_0000000140A0AD80( face,
                               mmvar->num_axis,
                               named_style->coords );
    if ( error )
      goto Exit;
  }
  else
    error = sub_0000000140A0AD80( face, 0, NULL );

  face->root.face_index  = ( instance_index << 16 )             |
                           ( face->root.face_index & 0xFFFFL );
  face->root.face_flags &= ~FT_FACE_FLAG_VARIATION;

Exit:
  return error;
}
