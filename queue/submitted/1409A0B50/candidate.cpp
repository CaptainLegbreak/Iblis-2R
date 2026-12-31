// tt_size_init_bytecode from the published source of FreeType 2.9.1 (src/truetype/ttobjs.c, src/base/ftutil.c, src/truetype/ttinterp.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 1996-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// Copyright 2002-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

template <typename T>
inline T* cplusplus_typeof( T*, void* v ) { return static_cast<T*>( v ); }

#define FT_BEGIN_STMNT  do {
#define NULL  0
#define FT_END_STMNT    } while ( 0 )
#define FT_MEM_FREE( ptr )                \
          FT_BEGIN_STMNT                  \
            ft_mem_free( memory, (ptr) ); \
            (ptr) = NULL;                 \
          FT_END_STMNT
#define FT_FREE( ptr )  FT_MEM_FREE( ptr )
#define FT_MEM_SET_ERROR( cond )  ( (cond), error != 0 )
#define FT_ASSIGNP( p, val )  (p) = cplusplus_typeof( (p), (val) )
#define FT_ASSIGNP_INNER( p, exp )  FT_ASSIGNP( p, exp )
#define ft_memset   memset
#define FT_MEM_SET( dest, byte, count )               \
          ft_memset( dest, byte, (FT_Offset)(count) )
#define FT_MEM_ZERO( dest, count )  FT_MEM_SET( dest, 0, count )
#define FT_MEM_ALLOC( ptr, size )                               \
          FT_ASSIGNP_INNER( ptr, ft_mem_alloc( memory,          \
                                               (FT_Long)(size), \
                                               &error ) )
#define FT_MEM_NEW( ptr )                        \
          FT_MEM_ALLOC( ptr, sizeof ( *(ptr) ) )
#define FT_NEW( ptr )  FT_MEM_SET_ERROR( FT_MEM_NEW( ptr ) )
#define FT_TRACE( level, varformat )  do { } while ( 0 )
#define FT_TRACE1( varformat )  FT_TRACE( 1, varformat )
#define INT_MAX 2147483647
#define FT_INT_MAX    INT_MAX
#define FT_ASSERT( condition )  do { } while ( 0 )
#define FT_MEM_NEW_ARRAY( ptr, count )                              \
          FT_ASSIGNP_INNER( ptr, ft_mem_realloc( memory,            \
                                                 sizeof ( *(ptr) ), \
                                                 0,                 \
                                                 (FT_Long)(count),  \
                                                 NULL,              \
                                                 &error ) )
#define FT_NEW_ARRAY( ptr, count )                           \
          FT_MEM_SET_ERROR( FT_MEM_NEW_ARRAY( ptr, count ) )
#define FT_ERROR( varformat )  do { } while ( 0 )
#define FALSE  0
#define FT_DEBUG_HOOK_TRUETYPE  0
#define FT_TRACE4( varformat )  FT_TRACE( 4, varformat )
#define TT_MAX_CODE_RANGES  3

enum
{
  FT_Err_Ok = 0,
  tt_coderange_font = 1,
  tt_coderange_cvt = 2,
  tt_coderange_glyph = 3,
  FT_Err_Array_Too_Large = 0xa,
  FT_Err_Invalid_Argument = 6,
  FT_Err_Out_Of_Memory = 0x40
};

typedef struct FT_MemoryRec_* FT_Memory;
typedef void* (*FT_Alloc_Func)( FT_Memory memory, long size );
typedef void (*FT_Free_Func)( FT_Memory memory, void* block );
typedef void* (*FT_Realloc_Func)( FT_Memory memory, long cur_size, long new_size, void* block );
struct FT_MemoryRec_
{
  unsigned char  unk0x000[0x8]; /* 0x000 */
  FT_Alloc_Func alloc;          /* 0x008 */
  FT_Free_Func free;            /* 0x010 */
  FT_Realloc_Func realloc;      /* 0x018 */
};
typedef unsigned __int64 size_t;
typedef unsigned char FT_Bool;
typedef unsigned char FT_Byte;
typedef signed short FT_Short;
typedef unsigned short FT_UShort;
typedef signed int FT_Int;
typedef unsigned int FT_UInt;
typedef signed long FT_Long;
typedef unsigned long FT_ULong;
typedef signed long FT_F26Dot6;
typedef signed long FT_Fixed;
typedef int FT_Error;
typedef void* FT_Pointer;
typedef size_t FT_Offset;
typedef signed short FT_F2Dot14;
typedef struct FT_UnitVector_
{
  FT_F2Dot14  x;  /* 0x000 */
  FT_F2Dot14  y;  /* 0x002 */
} FT_UnitVector;
typedef struct FT_LibraryRec_ *FT_Library;
typedef struct FT_DriverRec_* FT_Driver;
typedef struct FT_FaceRec_* FT_Face;
typedef struct FT_SizeRec_* FT_Size;
typedef struct FT_FaceRec_
{
  unsigned char  unk0x000[0x80]; /* 0x000 */
  FT_Size size;                  /* 0x080 */
  unsigned char  unk0x088[0x8];  /* 0x088 */
  FT_Driver driver;              /* 0x090 */
  FT_Memory memory;              /* 0x098 */
  unsigned char  unk0x0A0[0x38]; /* 0x0A0 */
} FT_FaceRec;
typedef struct FT_Size_Metrics_
{
  FT_UShort x_ppem;              /* 0x000 */
  FT_UShort y_ppem;              /* 0x002 */
  FT_Fixed x_scale;              /* 0x004 */
  FT_Fixed y_scale;              /* 0x008 */
  unsigned char  unk0x00C[0x10]; /* 0x00C */
} FT_Size_Metrics;
typedef struct FT_SizeRec_
{
  FT_Face face;                  /* 0x000 */
  unsigned char  unk0x008[0x10]; /* 0x008 */
  FT_Size_Metrics metrics;       /* 0x018 */
  unsigned char  unk0x034[0xC];  /* 0x034 */
} FT_SizeRec;
typedef void (*FT_DebugHook_Func)( void* arg );
typedef struct FT_ModuleRec_
{
  unsigned char  unk0x000[0x8]; /* 0x000 */
  FT_Library library;           /* 0x008 */
  FT_Memory memory;             /* 0x010 */
} FT_ModuleRec;
typedef struct FT_DriverRec_
{
  FT_ModuleRec root;             /* 0x000 */
  unsigned char  unk0x018[0x20]; /* 0x018 */
} FT_DriverRec;
typedef struct FT_LibraryRec_
{
  FT_Memory memory;                 /* 0x000 */
  unsigned char  unk0x008[0x130];   /* 0x008 */
  FT_DebugHook_Func debug_hooks[4]; /* 0x138 */
  unsigned char  unk0x158[0x8];     /* 0x158 */
} FT_LibraryRec;
typedef struct TT_MaxProfile_
{
  unsigned char  unk0x000[0x6]; /* 0x000 */
  FT_UShort maxPoints;          /* 0x006 */
  FT_UShort maxContours;        /* 0x008 */
  unsigned char  unk0x00A[0x6]; /* 0x00A */
  FT_UShort maxTwilightPoints;  /* 0x010 */
  FT_UShort maxStorage;         /* 0x012 */
  FT_UShort maxFunctionDefs;    /* 0x014 */
  FT_UShort maxInstructionDefs; /* 0x016 */
  unsigned char  unk0x018[0x8]; /* 0x018 */
} TT_MaxProfile;
typedef struct TT_FaceRec_* TT_Face;
typedef FT_Error (*TT_Interpreter)( void* exec_context );
typedef struct TT_FaceRec_
{
  FT_FaceRec root;                /* 0x000 */
  unsigned char  unk0x0D8[0x98];  /* 0x0D8 */
  TT_MaxProfile max_profile;      /* 0x170 */
  unsigned char  unk0x190[0x1E0]; /* 0x190 */
  FT_ULong font_program_size;     /* 0x370 */
  unsigned char  unk0x374[0x4];   /* 0x374 */
  FT_Byte* font_program;          /* 0x378 */
  unsigned char  unk0x380[0x10];  /* 0x380 */
  FT_ULong cvt_size;              /* 0x390 */
  unsigned char  unk0x394[0x4];   /* 0x394 */
  FT_Short* cvt;                  /* 0x398 */
  TT_Interpreter interpreter;     /* 0x3A0 */
  unsigned char  unk0x3A8[0xE8];  /* 0x3A8 */
} TT_FaceRec;
typedef struct TT_GlyphZoneRec_
{
  FT_Memory memory;              /* 0x000 */
  unsigned char  unk0x008[0x4];  /* 0x008 */
  FT_UShort n_points;            /* 0x00C */
  unsigned char  unk0x00E[0x32]; /* 0x00E */
} TT_GlyphZoneRec, *TT_GlyphZone;
typedef struct TT_ExecContextRec_* TT_ExecContext;
typedef struct TT_SizeRec_* TT_Size;
typedef struct TT_DriverRec_* TT_Driver;
typedef struct TT_GraphicsState_
{
  FT_UShort rp0;                  /* 0x000 */
  FT_UShort rp1;                  /* 0x002 */
  FT_UShort rp2;                  /* 0x004 */
  FT_UnitVector dualVector;       /* 0x006 */
  FT_UnitVector projVector;       /* 0x00A */
  FT_UnitVector freeVector;       /* 0x00E */
  FT_Long loop;                   /* 0x014 */
  FT_F26Dot6 minimum_distance;    /* 0x018 */
  FT_Int round_state;             /* 0x01C */
  FT_Bool auto_flip;              /* 0x020 */
  FT_F26Dot6 control_value_cutin; /* 0x024 */
  FT_F26Dot6 single_width_cutin;  /* 0x028 */
  FT_F26Dot6 single_width_value;  /* 0x02C */
  FT_UShort delta_base;           /* 0x030 */
  FT_UShort delta_shift;          /* 0x032 */
  FT_Byte instruct_control;       /* 0x034 */
  FT_Bool scan_control;           /* 0x035 */
  FT_Int scan_type;               /* 0x038 */
  FT_UShort gep0;                 /* 0x03C */
  FT_UShort gep1;                 /* 0x03E */
  FT_UShort gep2;                 /* 0x040 */
} TT_GraphicsState;
typedef struct TT_CodeRange_
{
  FT_Byte* base;                /* 0x000 */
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
  unsigned char  unk0x000[0x8]; /* 0x000 */
  FT_UShort ppem;               /* 0x008 */
  unsigned char  unk0x00A[0x2]; /* 0x00A */
  FT_Long ratio;                /* 0x00C */
  FT_Fixed scale;               /* 0x010 */
  FT_F26Dot6 compensations[4];  /* 0x014 */
  unsigned char  unk0x024[0x1]; /* 0x024 */
  FT_Bool rotated;              /* 0x025 */
  FT_Bool stretched;            /* 0x026 */
  unsigned char  unk0x027[0x1]; /* 0x027 */
} TT_Size_Metrics;
typedef struct TT_SizeRec_
{
  FT_SizeRec root;                  /* 0x000 */
  FT_Size_Metrics* metrics;         /* 0x040 */
  unsigned char  unk0x048[0x1C];    /* 0x048 */
  TT_Size_Metrics ttmetrics;        /* 0x064 */
  unsigned char  unk0x08C[0x8];     /* 0x08C */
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
  TT_ExecContext context;           /* 0x190 */
  FT_Error bytecode_ready;          /* 0x198 */
  FT_Error cvt_ready;               /* 0x19C */
} TT_SizeRec;
typedef struct TT_DriverRec_
{
  FT_DriverRec root;             /* 0x000 */
  unsigned char  unk0x038[0x48]; /* 0x038 */
} TT_DriverRec;
typedef struct TT_CallRec_
{
  unsigned char  unk0x000[0x18]; /* 0x000 */
} TT_CallRec, *TT_CallStack;
typedef struct TT_ExecContextRec_
{
  TT_Face face;                                 /* 0x000 */
  TT_Size size;                                 /* 0x008 */
  FT_Memory memory;                             /* 0x010 */
  unsigned char  unk0x018[0x4];                 /* 0x018 */
  FT_Long top;                                  /* 0x01C */
  FT_Long stackSize;                            /* 0x020 */
  unsigned char  unk0x024[0x4];                 /* 0x024 */
  FT_Long* stack;                               /* 0x028 */
  unsigned char  unk0x030[0x8];                 /* 0x030 */
  TT_GlyphZoneRec zp0, zp1, zp2, pts, twilight; /* 0x038 */
  unsigned char  unk0x178[0x4];                 /* 0x178 */
  FT_Size_Metrics metrics;                      /* 0x17C */
  TT_Size_Metrics tt_metrics;                   /* 0x198 */
  TT_GraphicsState GS;                          /* 0x1C0 */
  FT_Int curRange;                              /* 0x204 */
  FT_Byte* code;                                /* 0x208 */
  FT_Long IP;                                   /* 0x210 */
  FT_Long codeSize;                             /* 0x214 */
  unsigned char  unk0x218[0x10];                /* 0x218 */
  FT_Long* cvt;                                 /* 0x228 */
  FT_UInt glyphSize;                            /* 0x230 */
  unsigned char  unk0x234[0x4];                 /* 0x234 */
  FT_Byte* glyphIns;                            /* 0x238 */
  FT_UInt numFDefs;                             /* 0x240 */
  unsigned char  unk0x244[0xC];                 /* 0x244 */
  FT_UInt numIDefs;                             /* 0x250 */
  unsigned char  unk0x254[0xC];                 /* 0x254 */
  FT_UInt maxFunc;                              /* 0x260 */
  FT_UInt maxIns;                               /* 0x264 */
  FT_Int callTop, callSize;                     /* 0x268 */
  TT_CallStack callStack;                       /* 0x270 */
  FT_UShort maxPoints;                          /* 0x278 */
  FT_Short maxContours;                         /* 0x27A */
  unsigned char  unk0x27C[0x4];                 /* 0x27C */
  TT_CodeRangeTable codeRangeTable;             /* 0x280 */
  unsigned char  unk0x2B0[0x8];                 /* 0x2B0 */
  FT_Long* storage;                             /* 0x2B8 */
  FT_F26Dot6 period;                            /* 0x2C0 */
  FT_F26Dot6 phase;                             /* 0x2C4 */
  FT_F26Dot6 threshold;                         /* 0x2C8 */
  FT_Bool instruction_trap;                     /* 0x2CC */
  unsigned char  unk0x2CD[0x48];                /* 0x2CD */
  FT_Bool pedantic_hinting;                     /* 0x315 */
  unsigned char  unk0x316[0x2];                 /* 0x316 */
  FT_Long F_dot_P;                              /* 0x318 */
  unsigned char  unk0x31C[0x6C];                /* 0x31C */
} TT_ExecContextRec;

// TT_Done_Context
void sub_000000014099A1F0(TT_ExecContext exec);   // 0x000000014099A1F0
// iblis: differs FreeType's own type for the argument; the definition's unit has a plain struct of the same fields
// iblis: differs the same record under this unit's own type name
// TT_Load_Context
FT_Error sub_000000014099A380(TT_ExecContext exec, TT_Face face, TT_Size size);   // 0x000000014099A380
// TT_RunIns
FT_Error sub_000000014099D630(TT_ExecContext exc);   // 0x000000014099D630
// tt_glyphzone_done
void sub_000000014099FBA0(TT_GlyphZone zone);   // 0x000000014099FBA0
// iblis: differs FreeType's own type for the argument; the definition's unit has a plain struct of the same fields
// tt_glyphzone_new
FT_Error sub_000000014099FC40(FT_Memory memory, FT_UShort maxPoints, FT_Short maxContours, TT_GlyphZone zone);   // 0x000000014099FC40
// tt_size_done_bytecode
void sub_00000001409A0A60(FT_Size ftsize);   // 0x00000001409A0A60
// iblis: differs FreeType's own type for the argument; the definition's unit has a plain struct of the same fields
// iblis: differs the same record under this unit's own type name

static __forceinline void ft_mem_free(FT_Memory memory, const void *P);

static __forceinline void ft_mem_free(FT_Memory memory, const void *P)
{
  if ( P )
    memory->free( memory, (void*)P );
}

static __forceinline FT_Pointer ft_mem_qalloc(FT_Memory memory, FT_Long size, FT_Error *p_error)
{
  FT_Error    error = FT_Err_Ok;
  FT_Pointer  block = NULL;

  if ( size > 0 )
  {
    block = memory->alloc( memory, size );
    if ( !block )
      error = FT_Err_Out_Of_Memory;
  }
  else if ( size < 0 )
  {
    /* may help catch/prevent security issues */
    error = FT_Err_Invalid_Argument;
  }

  *p_error = error;
  return block;
}

static __forceinline FT_Pointer ft_mem_alloc(FT_Memory memory, FT_Long size, FT_Error *p_error);

static __forceinline FT_Pointer ft_mem_alloc(FT_Memory memory, FT_Long size, FT_Error *p_error)
{
  FT_Error    error;
  FT_Pointer  block = ft_mem_qalloc( memory, size, &error );

  if ( !error && size > 0 )
    FT_MEM_ZERO( block, size );

  *p_error = error;
  return block;
}

static __forceinline FT_Pointer ft_mem_qrealloc(FT_Memory memory, FT_Long item_size, FT_Long cur_count, FT_Long new_count, void* block, FT_Error *p_error)
{
  FT_Error  error = FT_Err_Ok;

  /* Note that we now accept `item_size == 0' as a valid parameter, in
   * order to cover very weird cases where an ALLOC_MULT macro would be
   * called.
   */
  if ( cur_count < 0 || new_count < 0 || item_size < 0 )
  {
    /* may help catch/prevent nasty security issues */
    error = FT_Err_Invalid_Argument;
  }
  else if ( new_count == 0 || item_size == 0 )
  {
    ft_mem_free( memory, block );
    block = NULL;
  }
  else if ( new_count > FT_INT_MAX / item_size )
  {
    error = FT_Err_Array_Too_Large;
  }
  else if ( cur_count == 0 )
  {
    FT_ASSERT( !block );

    block = memory->alloc( memory, new_count * item_size );
    if ( block == NULL )
      error = FT_Err_Out_Of_Memory;
  }
  else
  {
    FT_Pointer  block2;
    FT_Long     cur_size = cur_count * item_size;
    FT_Long     new_size = new_count * item_size;

    block2 = memory->realloc( memory, cur_size, new_size, block );
    if ( !block2 )
      error = FT_Err_Out_Of_Memory;
    else
      block = block2;
  }

  *p_error = error;
  return block;
}

static __forceinline FT_Pointer ft_mem_realloc(FT_Memory memory, FT_Long item_size, FT_Long cur_count, FT_Long new_count, void* block, FT_Error *p_error);

static __forceinline FT_Pointer ft_mem_realloc(FT_Memory memory, FT_Long item_size, FT_Long cur_count, FT_Long new_count, void* block, FT_Error *p_error)
{
  FT_Error  error = FT_Err_Ok;

  block = ft_mem_qrealloc( memory, item_size,
                           cur_count, new_count, block, &error );
  if ( !error && new_count > cur_count )
    FT_MEM_ZERO( (char*)block + cur_count * item_size,
                 ( new_count - cur_count ) * item_size );

  *p_error = error;
  return block;
}

static __forceinline FT_Error Init_Context(TT_ExecContext exec, FT_Memory memory)
{
   FT_Error  error;

   FT_TRACE1(( "Init_Context: new object at 0x%08p\n", exec ));

   exec->memory   = memory;
   exec->callSize = 32;

   if ( FT_NEW_ARRAY( exec->callStack, exec->callSize ) )
     goto Fail_Memory;

   /* all values in the context are set to 0 already, but this is */
   /* here as a remainder                                         */
   exec->maxPoints   = 0;
   exec->maxContours = 0;

   exec->stackSize = 0;
   exec->glyphSize = 0;

   exec->stack    = NULL;
   exec->glyphIns = NULL;

   exec->face = NULL;
   exec->size = NULL;

   return FT_Err_Ok;

 Fail_Memory:
   FT_ERROR(( "Init_Context: not enough memory for %p\n", exec ));
   sub_000000014099A1F0( exec );

   return error;
}

static __forceinline TT_ExecContext TT_New_Context(TT_Driver driver)
{
  FT_Memory  memory;
  FT_Error   error;

  TT_ExecContext  exec = NULL;

  if ( !driver )
    goto Fail;

  memory = driver->root.root.memory;

  /* allocate object */
  if ( FT_NEW( exec ) )
    goto Fail;

  /* initialize it; in case of error this deallocates `exec' too */
  error = Init_Context( exec, memory );
  if ( error )
    goto Fail;

  return exec;

Fail:
  return NULL;
}

static const TT_GraphicsState tt_default_graphics_state =
  {
  0, 0, 0,
  { 0x4000, 0 },
  { 0x4000, 0 },
  { 0x4000, 0 },
  1, 64, 1,
  1, 68, 0, 0, 9, 3,
  0, 0, 0, 1, 1, 1
  };   // 0x000000014158E2C0

static __forceinline void TT_Set_CodeRange(TT_ExecContext exec, FT_Int range, void* base, FT_Long length)
{
  FT_ASSERT( range >= 1 && range <= 3 );

  exec->codeRangeTable[range - 1].base = (FT_Byte*)base;
  exec->codeRangeTable[range - 1].size = length;
}

static __forceinline void TT_Clear_CodeRange(TT_ExecContext exec, FT_Int range)
{
  FT_ASSERT( range >= 1 && range <= 3 );

  exec->codeRangeTable[range - 1].base = NULL;
  exec->codeRangeTable[range - 1].size = 0;
}

static __forceinline void TT_Goto_CodeRange(TT_ExecContext exec, FT_Int range, FT_Long IP)
{
  TT_CodeRange*  coderange;

  FT_ASSERT( range >= 1 && range <= 3 );

  coderange = &exec->codeRangeTable[range - 1];

  FT_ASSERT( coderange->base );

  /* NOTE: Because the last instruction of a program may be a CALL */
  /*       which will return to the first byte *after* the code    */
  /*       range, we test for IP <= Size instead of IP < Size.     */
  /*                                                               */
  FT_ASSERT( IP <= coderange->size );

  exec->code     = coderange->base;
  exec->codeSize = coderange->size;
  exec->IP       = IP;
  exec->curRange = range;
}

static __forceinline void TT_Save_Context(TT_ExecContext exec, TT_Size size)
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

static __forceinline FT_Error tt_size_run_fpgm(TT_Size size, FT_Bool pedantic)
{
  TT_Face         face = (TT_Face)size->root.face;
  TT_ExecContext  exec;
  FT_Error        error;

  exec = size->context;

  error = sub_000000014099A380( exec, face, size );
  if ( error )
    return error;

  exec->callTop = 0;
  exec->top     = 0;

  exec->period    = 64;
  exec->phase     = 0;
  exec->threshold = 0;

  exec->instruction_trap = FALSE;
  exec->F_dot_P          = 0x4000L;

  exec->pedantic_hinting = pedantic;

  {
    FT_Size_Metrics*  size_metrics = &exec->metrics;
    TT_Size_Metrics*  tt_metrics   = &exec->tt_metrics;

    size_metrics->x_ppem   = 0;
    size_metrics->y_ppem   = 0;
    size_metrics->x_scale  = 0;
    size_metrics->y_scale  = 0;

    tt_metrics->ppem  = 0;
    tt_metrics->scale = 0;
    tt_metrics->ratio = 0x10000L;
  }

  /* allow font program execution */
  TT_Set_CodeRange( exec,
                    tt_coderange_font,
                    face->font_program,
                    (FT_Long)face->font_program_size );

  /* disable CVT and glyph programs coderange */
  TT_Clear_CodeRange( exec, tt_coderange_cvt );
  TT_Clear_CodeRange( exec, tt_coderange_glyph );

  if ( face->font_program_size > 0 )
  {
    TT_Goto_CodeRange( exec, tt_coderange_font, 0 );

    FT_TRACE4(( "Executing `fpgm' table.\n" ));
    error = face->interpreter( exec );
  }
  else
    error = FT_Err_Ok;

  size->bytecode_ready = error;

  if ( !error )
    TT_Save_Context( exec, size );

  return error;
}

// 0x00000001409A0B50
FT_Error sub_00000001409A0B50(FT_Size ftsize, FT_Bool pedantic)
{
  FT_Error   error;
  TT_Size    size = (TT_Size)ftsize;
  TT_Face    face = (TT_Face)ftsize->face;
  FT_Memory  memory = face->root.memory;

  FT_UShort       n_twilight;
  TT_MaxProfile*  maxp = &face->max_profile;

  /* clean up bytecode related data */
  FT_FREE( size->function_defs );
  FT_FREE( size->instruction_defs );
  FT_FREE( size->cvt );
  FT_FREE( size->storage );

  if ( size->context )
    sub_000000014099A1F0( size->context );
  sub_000000014099FBA0( &size->twilight );

  size->bytecode_ready = -1;
  size->cvt_ready      = -1;

  size->context = TT_New_Context( (TT_Driver)face->root.driver );

  size->max_function_defs    = maxp->maxFunctionDefs;
  size->max_instruction_defs = maxp->maxInstructionDefs;

  size->num_function_defs    = 0;
  size->num_instruction_defs = 0;

  size->max_func = 0;
  size->max_ins  = 0;

  size->cvt_size     = face->cvt_size;
  size->storage_size = maxp->maxStorage;

  /* Set default metrics */
  {
    TT_Size_Metrics*  tt_metrics = &size->ttmetrics;

    tt_metrics->rotated   = FALSE;
    tt_metrics->stretched = FALSE;

    /* set default engine compensation */
    tt_metrics->compensations[0] = 0;   /* gray     */
    tt_metrics->compensations[1] = 0;   /* black    */
    tt_metrics->compensations[2] = 0;   /* white    */
    tt_metrics->compensations[3] = 0;   /* reserved */
  }

  /* allocate function defs, instruction defs, cvt, and storage area */
  if ( FT_NEW_ARRAY( size->function_defs,    size->max_function_defs    ) ||
       FT_NEW_ARRAY( size->instruction_defs, size->max_instruction_defs ) ||
       FT_NEW_ARRAY( size->cvt,              size->cvt_size             ) ||
       FT_NEW_ARRAY( size->storage,          size->storage_size         ) )
    goto Exit;

  /* reserve twilight zone */
  n_twilight = maxp->maxTwilightPoints;

  /* there are 4 phantom points (do we need this?) */
  n_twilight += 4;

  error = sub_000000014099FC40( memory, n_twilight, 0 /* maxContours: folded into the function, the call does not set the register */, &size->twilight );
  if ( error )
    goto Exit;

  size->twilight.n_points = n_twilight;

  size->GS = tt_default_graphics_state;

  /* set `face->interpreter' according to the debug hook present */
  {
    FT_Library  library = face->root.driver->root.library;

    face->interpreter = (TT_Interpreter)
                          library->debug_hooks[FT_DEBUG_HOOK_TRUETYPE];
    if ( !face->interpreter )
      face->interpreter = (TT_Interpreter)sub_000000014099D630;
  }

  /* Fine, now run the font program! */

  /* In case of an error while executing `fpgm', we intentionally don't */
  /* clean up immediately – bugs in the `fpgm' are so fundamental that  */
  /* all following hinting calls should fail.  Additionally, `fpgm' is  */
  /* to be executed just once; calling it again is completely useless   */
  /* and might even lead to extremely slow behaviour if it is malformed */
  /* (containing an infinite loop, for example).                        */
  error = tt_size_run_fpgm( size, pedantic );
  return error;

Exit:
  if ( error )
    sub_00000001409A0A60( ftsize );

  return error;
}
