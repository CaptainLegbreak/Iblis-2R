// TT_Load_Context from the published source of FreeType 2.9.1 (src/truetype/ttinterp.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 1996-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

#define TT_MAX_CODE_RANGES  3
#define ft_memset   memset
#define FT_MEM_SET( dest, byte, count )               \
          ft_memset( dest, byte, (FT_Offset)(count) )
#define FT_MEM_ZERO( dest, count )  FT_MEM_SET( dest, 0, count )
#define FT_ZERO( p )  FT_MEM_ZERO( p, sizeof ( *(p) ) )
#define FALSE  0

typedef unsigned __int64 size_t;
typedef struct FT_MemoryRec_* FT_Memory;
struct FT_MemoryRec_;
typedef unsigned char FT_Bool;
typedef unsigned char FT_Byte;
typedef signed short FT_Short;
typedef unsigned short FT_UShort;
typedef signed int FT_Int;
typedef unsigned int FT_UInt;
typedef signed long FT_Long;
typedef unsigned long FT_ULong;
typedef signed long FT_F26Dot6;
typedef int FT_Error;
typedef size_t FT_Offset;
typedef struct FT_Size_Metrics_
{
  unsigned char  unk0x000[0x1C]; /* 0x000 */
} FT_Size_Metrics;
typedef struct TT_MaxProfile_
{
  unsigned char  unk0x000[0x18];   /* 0x000 */
  FT_UShort maxStackElements;      /* 0x018 */
  FT_UShort maxSizeOfInstructions; /* 0x01A */
  unsigned char  unk0x01C[0x4];    /* 0x01C */
} TT_MaxProfile;
typedef struct TT_FaceRec_* TT_Face;
typedef struct TT_FaceRec_
{
  unsigned char  unk0x000[0x170]; /* 0x000 */
  TT_MaxProfile max_profile;      /* 0x170 */
  unsigned char  unk0x190[0x200]; /* 0x190 */
  FT_ULong cvt_size;              /* 0x390 */
  unsigned char  unk0x394[0x4];   /* 0x394 */
  FT_Short* cvt;                  /* 0x398 */
  unsigned char  unk0x3A0[0xF0];  /* 0x3A0 */
} TT_FaceRec;
typedef struct TT_GlyphZoneRec_
{
  FT_Memory memory;              /* 0x000 */
  unsigned char  unk0x008[0x4];  /* 0x008 */
  FT_UShort n_points;            /* 0x00C */
  FT_Short n_contours;           /* 0x00E */
  unsigned char  unk0x010[0x30]; /* 0x010 */
} TT_GlyphZoneRec, *TT_GlyphZone;
typedef struct TT_ExecContextRec_* TT_ExecContext;
typedef struct TT_SizeRec_* TT_Size;
typedef struct TT_GraphicsState_
{
  unsigned char  unk0x000[0x44]; /* 0x000 */
} TT_GraphicsState;
typedef struct TT_CodeRange_
{
  unsigned char  unk0x000[0x8]; /* 0x000 */
  FT_Long size;                 /* 0x008 */
  unsigned char  unk0x00C[0x4]; /* 0x00C */
} TT_CodeRange;
typedef TT_CodeRange TT_CodeRangeTable[3];
typedef struct TT_DefRecord_
{
  unsigned char  unk0x000[0x18]; /* 0x000 */
} TT_DefRecord, *TT_DefArray;
typedef struct TT_Size_Metrics_
{
  unsigned char  unk0x000[0x28]; /* 0x000 */
} TT_Size_Metrics;
typedef struct TT_SizeRec_
{
  unsigned char  unk0x000[0x40];    /* 0x000 */
  FT_Size_Metrics* metrics;         /* 0x040 */
  unsigned char  unk0x048[0x1C];    /* 0x048 */
  TT_Size_Metrics ttmetrics;        /* 0x064 */
  unsigned char  unk0x08C[0x4];     /* 0x08C */
  FT_Long point_size;               /* 0x090 */
  FT_UInt num_function_defs;        /* 0x094 */
  FT_UInt max_function_defs;        /* 0x098 */
  unsigned char  unk0x09C[0x4];     /* 0x09C */
  TT_DefArray function_defs;        /* 0x0A0 */
  FT_UInt num_instruction_defs;     /* 0x0A8 */
  FT_UInt max_instruction_defs;     /* 0x0AC */
  TT_DefArray instruction_defs;     /* 0x0B0 */
  FT_UInt max_func;                 /* 0x0B8 */
  FT_UInt max_ins;                  /* 0x0BC */
  TT_CodeRangeTable codeRangeTable; /* 0x0C0 */
  TT_GraphicsState GS;              /* 0x0F0 */
  FT_ULong cvt_size;                /* 0x134 */
  FT_Long* cvt;                     /* 0x138 */
  FT_UShort storage_size;           /* 0x140 */
  unsigned char  unk0x142[0x6];     /* 0x142 */
  FT_Long* storage;                 /* 0x148 */
  TT_GlyphZoneRec twilight;         /* 0x150 */
  unsigned char  unk0x190[0x10];    /* 0x190 */
} TT_SizeRec;
typedef struct TT_ExecContextRec_
{
  TT_Face face;                                 /* 0x000 */
  TT_Size size;                                 /* 0x008 */
  FT_Memory memory;                             /* 0x010 */
  unsigned char  unk0x018[0x8];                 /* 0x018 */
  FT_Long stackSize;                            /* 0x020 */
  unsigned char  unk0x024[0x4];                 /* 0x024 */
  FT_Long* stack;                               /* 0x028 */
  unsigned char  unk0x030[0x8];                 /* 0x030 */
  TT_GlyphZoneRec zp0, zp1, zp2, pts, twilight; /* 0x038 */
  FT_Long pointSize;                            /* 0x178 */
  FT_Size_Metrics metrics;                      /* 0x17C */
  TT_Size_Metrics tt_metrics;                   /* 0x198 */
  TT_GraphicsState GS;                          /* 0x1C0 */
  unsigned char  unk0x204[0x20];                /* 0x204 */
  FT_ULong cvtSize;                             /* 0x224 */
  FT_Long* cvt;                                 /* 0x228 */
  FT_UInt glyphSize;                            /* 0x230 */
  unsigned char  unk0x234[0x4];                 /* 0x234 */
  FT_Byte* glyphIns;                            /* 0x238 */
  FT_UInt numFDefs;                             /* 0x240 */
  FT_UInt maxFDefs;                             /* 0x244 */
  TT_DefArray FDefs;                            /* 0x248 */
  FT_UInt numIDefs;                             /* 0x250 */
  FT_UInt maxIDefs;                             /* 0x254 */
  TT_DefArray IDefs;                            /* 0x258 */
  FT_UInt maxFunc;                              /* 0x260 */
  FT_UInt maxIns;                               /* 0x264 */
  unsigned char  unk0x268[0x18];                /* 0x268 */
  TT_CodeRangeTable codeRangeTable;             /* 0x280 */
  FT_UShort storeSize;                          /* 0x2B0 */
  unsigned char  unk0x2B2[0x6];                 /* 0x2B2 */
  FT_Long* storage;                             /* 0x2B8 */
  unsigned char  unk0x2C0[0xC];                 /* 0x2C0 */
  FT_Bool instruction_trap;                     /* 0x2CC */
  unsigned char  unk0x2CD[0xBB];                /* 0x2CD */
} TT_ExecContextRec;

enum
{
  FT_Err_Ok = 0
};

// Update_Max
FT_Error sub_0000000140A0CEA0(FT_Memory memory, FT_ULong* size, FT_ULong multiplier, void* _pbuff, FT_ULong new_max);   // 0x0000000140A0CEA0

// 0x0000000140A0CF90
FT_Error sub_0000000140A0CF90(TT_ExecContext exec, TT_Face face, TT_Size size)
{
  FT_Int          i;
  FT_ULong        tmp;
  TT_MaxProfile*  maxp;
  FT_Error        error;

  exec->face = face;
  maxp       = &face->max_profile;
  exec->size = size;

  if ( size )
  {
    exec->numFDefs   = size->num_function_defs;
    exec->maxFDefs   = size->max_function_defs;
    exec->numIDefs   = size->num_instruction_defs;
    exec->maxIDefs   = size->max_instruction_defs;
    exec->FDefs      = size->function_defs;
    exec->IDefs      = size->instruction_defs;
    exec->pointSize  = size->point_size;
    exec->tt_metrics = size->ttmetrics;
    exec->metrics    = *size->metrics;

    exec->maxFunc    = size->max_func;
    exec->maxIns     = size->max_ins;

    for ( i = 0; i < TT_MAX_CODE_RANGES; i++ )
      exec->codeRangeTable[i] = size->codeRangeTable[i];

    /* set graphics state */
    exec->GS = size->GS;

    exec->cvtSize = size->cvt_size;
    exec->cvt     = size->cvt;

    exec->storeSize = size->storage_size;
    exec->storage   = size->storage;

    exec->twilight  = size->twilight;

    /* In case of multi-threading it can happen that the old size object */
    /* no longer exists, thus we must clear all glyph zone references.   */
    FT_ZERO( &exec->zp0 );
    exec->zp1 = exec->zp0;
    exec->zp2 = exec->zp0;
  }

  /* XXX: We reserve a little more elements on the stack to deal safely */
  /*      with broken fonts like arialbs, courbs, timesbs, etc.         */
  tmp = (FT_ULong)exec->stackSize;
  error = sub_0000000140A0CEA0( exec->memory,
                      &tmp,
                      sizeof ( FT_F26Dot6 ),
                      (void*)&exec->stack,
                      maxp->maxStackElements + 32 );
  exec->stackSize = (FT_Long)tmp;
  if ( error )
    return error;

  tmp = exec->glyphSize;
  error = sub_0000000140A0CEA0( exec->memory,
                      &tmp,
                      sizeof ( FT_Byte ),
                      (void*)&exec->glyphIns,
                      maxp->maxSizeOfInstructions );
  exec->glyphSize = (FT_UShort)tmp;
  if ( error )
    return error;

  exec->pts.n_points   = 0;
  exec->pts.n_contours = 0;

  exec->zp1 = exec->pts;
  exec->zp2 = exec->pts;
  exec->zp0 = exec->pts;

  exec->instruction_trap = FALSE;

  return FT_Err_Ok;
}
