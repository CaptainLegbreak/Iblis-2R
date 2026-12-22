// tt_size_run_prep from the published source of FreeType 2.9.1 (src/truetype/ttobjs.c, src/truetype/ttinterp.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 1996-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

#define FALSE  0
#define NULL  0
#define TT_MAX_CODE_RANGES  3

typedef unsigned char FT_Bool;
typedef unsigned char FT_Byte;
typedef unsigned short FT_UShort;
typedef signed int FT_Int;
typedef unsigned int FT_UInt;
typedef signed long FT_Long;
typedef unsigned long FT_ULong;
typedef signed short FT_F2Dot14;
typedef int FT_Error;
typedef struct FT_UnitVector_
{
  FT_F2Dot14 x; /* 0x000 */
  FT_F2Dot14 y; /* 0x002 */
} FT_UnitVector;
typedef struct FT_FaceRec_* FT_Face;
typedef struct FT_SizeRec_* FT_Size;
typedef struct FT_FaceRec_
{
  unsigned char  unk0x000[0x80]; /* 0x000 */
  FT_Size size;                  /* 0x080 */
  unsigned char  unk0x088[0x50]; /* 0x088 */
} FT_FaceRec;
typedef struct FT_SizeRec_
{
  FT_Face face;                  /* 0x000 */
  unsigned char  unk0x008[0x38]; /* 0x008 */
} FT_SizeRec;
typedef struct TT_FaceRec_* TT_Face;
typedef FT_Error (*TT_Interpreter)( void* exec_context );
typedef struct TT_FaceRec_
{
  FT_FaceRec root;                /* 0x000 */
  unsigned char  unk0x0D8[0x2A8]; /* 0x0D8 */
  FT_ULong cvt_program_size;      /* 0x380 */
  unsigned char  unk0x384[0x4];   /* 0x384 */
  FT_Byte* cvt_program;           /* 0x388 */
  unsigned char  unk0x390[0x10];  /* 0x390 */
  TT_Interpreter interpreter;     /* 0x3A0 */
  unsigned char  unk0x3A8[0xE8];  /* 0x3A8 */
} TT_FaceRec;
typedef struct TT_ExecContextRec_* TT_ExecContext;
typedef struct TT_SizeRec_* TT_Size;
typedef struct TT_GraphicsState_
{
  FT_UShort rp0;                 /* 0x000 */
  FT_UShort rp1;                 /* 0x002 */
  FT_UShort rp2;                 /* 0x004 */
  FT_UnitVector dualVector;      /* 0x006 */
  FT_UnitVector projVector;      /* 0x00A */
  FT_UnitVector freeVector;      /* 0x00E */
  unsigned char  unk0x012[0x2];  /* 0x012 */
  FT_Long loop;                  /* 0x014 */
  unsigned char  unk0x018[0x24]; /* 0x018 */
  FT_UShort gep0;                /* 0x03C */
  FT_UShort gep1;                /* 0x03E */
  FT_UShort gep2;                /* 0x040 */
  unsigned char  unk0x042[0x2];  /* 0x042 */
} TT_GraphicsState;
typedef struct TT_CodeRange_
{
  FT_Byte* base;                /* 0x000 */
  FT_Long size;                 /* 0x008 */
  unsigned char  unk0x00C[0x4]; /* 0x00C */
} TT_CodeRange;
typedef TT_CodeRange TT_CodeRangeTable[3];
typedef struct TT_SizeRec_
{
  FT_SizeRec root;                  /* 0x000 */
  unsigned char  unk0x040[0x54];    /* 0x040 */
  FT_UInt num_function_defs;        /* 0x094 */
  unsigned char  unk0x098[0x10];    /* 0x098 */
  FT_UInt num_instruction_defs;     /* 0x0A8 */
  unsigned char  unk0x0AC[0xC];     /* 0x0AC */
  FT_UInt max_func;                 /* 0x0B8 */
  FT_UInt max_ins;                  /* 0x0BC */
  TT_CodeRangeTable codeRangeTable; /* 0x0C0 */
  TT_GraphicsState GS;              /* 0x0F0 */
  unsigned char  unk0x134[0x5C];    /* 0x134 */
  TT_ExecContext context;           /* 0x190 */
  unsigned char  unk0x198[0x4];     /* 0x198 */
  FT_Error cvt_ready;               /* 0x19C */
} TT_SizeRec;
typedef struct TT_ExecContextRec_
{
  TT_Face face;                     /* 0x000 */
  TT_Size size;                     /* 0x008 */
  unsigned char  unk0x010[0xC];     /* 0x010 */
  FT_Long top;                      /* 0x01C */
  unsigned char  unk0x020[0x1A0];   /* 0x020 */
  TT_GraphicsState GS;              /* 0x1C0 */
  FT_Int curRange;                  /* 0x204 */
  FT_Byte* code;                    /* 0x208 */
  FT_Long IP;                       /* 0x210 */
  FT_Long codeSize;                 /* 0x214 */
  unsigned char  unk0x218[0x28];    /* 0x218 */
  FT_UInt numFDefs;                 /* 0x240 */
  unsigned char  unk0x244[0xC];     /* 0x244 */
  FT_UInt numIDefs;                 /* 0x250 */
  unsigned char  unk0x254[0xC];     /* 0x254 */
  FT_UInt maxFunc;                  /* 0x260 */
  FT_UInt maxIns;                   /* 0x264 */
  FT_Int callTop, callSize;         /* 0x268 */
  unsigned char  unk0x270[0x10];    /* 0x270 */
  TT_CodeRangeTable codeRangeTable; /* 0x280 */
  unsigned char  unk0x2B0[0x1C];    /* 0x2B0 */
  FT_Bool instruction_trap;         /* 0x2CC */
  unsigned char  unk0x2CD[0x48];    /* 0x2CD */
  FT_Bool pedantic_hinting;         /* 0x315 */
  unsigned char  unk0x316[0x72];    /* 0x316 */
} TT_ExecContextRec;

enum
{
  FT_Err_Ok = 0,
  tt_coderange_cvt = 2,
  tt_coderange_glyph = 3
};

// TT_Load_Context
FT_Error sub_0000000140A0CF90(TT_ExecContext exec, TT_Face face, TT_Size size);   // 0x0000000140A0CF90

static void TT_Set_CodeRange(TT_ExecContext exec, FT_Int range, void* base, FT_Long length)
{

  exec->codeRangeTable[range - 1].base = (FT_Byte*)base;
  exec->codeRangeTable[range - 1].size = length;
}

static void TT_Clear_CodeRange(TT_ExecContext exec, FT_Int range)
{

  exec->codeRangeTable[range - 1].base = NULL;
  exec->codeRangeTable[range - 1].size = 0;
}

static void TT_Goto_CodeRange(TT_ExecContext exec, FT_Int range, FT_Long IP)
{
  TT_CodeRange*  coderange;

  coderange = &exec->codeRangeTable[range - 1];

  /* NOTE: Because the last instruction of a program may be a CALL */
  /*       which will return to the first byte *after* the code    */
  /*       range, we test for IP <= Size instead of IP < Size.     */
  /*                                                               */

  exec->code     = coderange->base;
  exec->codeSize = coderange->size;
  exec->IP       = IP;
  exec->curRange = range;
}

static void TT_Save_Context(TT_ExecContext exec, TT_Size size)
{
  FT_Int  i;

  /* XXX: Will probably disappear soon with all the code range */
  /*      management, which is now rather obsolete.            */
  /*                                                           */
  size->num_function_defs    = exec->numFDefs;
  size->num_instruction_defs = exec->numIDefs;

  size->max_func = exec->maxFunc;
  size->max_ins  = exec->maxIns;

  for ( i = 0; i < TT_MAX_CODE_RANGES; i++ )
    size->codeRangeTable[i] = exec->codeRangeTable[i];
}

// 0x0000000140A134A0
FT_Error sub_0000000140A134A0(TT_Size size, FT_Bool pedantic)
{
  TT_Face         face = (TT_Face)size->root.face;
  TT_ExecContext  exec;
  FT_Error        error;

  exec = size->context;

  error = sub_0000000140A0CF90( exec, face, size );
  if ( error )
    return error;

  exec->callTop = 0;
  exec->top     = 0;

  exec->instruction_trap = FALSE;

  exec->pedantic_hinting = pedantic;

  TT_Set_CodeRange( exec,
                    tt_coderange_cvt,
                    face->cvt_program,
                    (FT_Long)face->cvt_program_size );

  TT_Clear_CodeRange( exec, tt_coderange_glyph );

  if ( face->cvt_program_size > 0 )
  {
    TT_Goto_CodeRange( exec, tt_coderange_cvt, 0 );

    error = face->interpreter( exec );
  }
  else
    error = FT_Err_Ok;

  size->cvt_ready = error;

  /* UNDOCUMENTED!  The MS rasterizer doesn't allow the following */
  /* graphics state variables to be modified by the CVT program.  */

  exec->GS.dualVector.x = 0x4000;
  exec->GS.dualVector.y = 0;
  exec->GS.projVector.x = 0x4000;
  exec->GS.projVector.y = 0x0;
  exec->GS.freeVector.x = 0x4000;
  exec->GS.freeVector.y = 0x0;

  exec->GS.rp0 = 0;
  exec->GS.rp1 = 0;
  exec->GS.rp2 = 0;

  exec->GS.gep0 = 1;
  exec->GS.gep1 = 1;
  exec->GS.gep2 = 1;

  exec->GS.loop = 1;

  /* save as default graphics state */
  size->GS = exec->GS;

  TT_Save_Context( exec, size );

  return error;
}
