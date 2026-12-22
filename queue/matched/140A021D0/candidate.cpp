// ps_hinter_init from the published source of FreeType 2.9.1 (src/pshinter/pshmod.c, src/pshinter/pshrec.c, src/pshinter/pshglob.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 2001-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

#define ft_memset   memset
#define FT_MEM_SET( dest, byte, count )               \
          ft_memset( dest, byte, (FT_Offset)(count) )
#define FT_MEM_ZERO( dest, count )  FT_MEM_SET( dest, 0, count )
#define FT_ZERO( p )  FT_MEM_ZERO( p, sizeof ( *(p) ) )

typedef unsigned __int64 size_t;
typedef struct FT_MemoryRec_* FT_Memory;
struct FT_MemoryRec_;
typedef struct FT_Outline_  FT_Outline;
typedef unsigned char FT_Byte;
typedef signed int FT_Int;
typedef unsigned int FT_UInt;
typedef signed long FT_Fixed;
typedef int FT_Error;
typedef size_t FT_Offset;
typedef enum FT_Render_Mode_
  {
    FT_RENDER_MODE_NORMAL = 0,
    FT_RENDER_MODE_LIGHT,
    FT_RENDER_MODE_MONO,
    FT_RENDER_MODE_LCD,
    FT_RENDER_MODE_LCD_V,
    FT_RENDER_MODE_MAX
  } FT_Render_Mode;
typedef struct FT_ModuleRec_
{
  unsigned char  unk0x000[0x10]; /* 0x000 */
  FT_Memory memory;              /* 0x010 */
} FT_ModuleRec;
typedef struct PS_PrivateRec_  PS_PrivateRec;
typedef PS_PrivateRec T1_Private;
typedef struct PSH_GlobalsRec_* PSH_Globals;
typedef FT_Error (*PSH_Globals_NewFunc)( FT_Memory memory, T1_Private* private_dict, PSH_Globals* aglobals );
typedef void (*PSH_Globals_SetScaleFunc)( PSH_Globals globals, FT_Fixed x_scale, FT_Fixed y_scale, FT_Fixed x_delta, FT_Fixed y_delta );
typedef void (*PSH_Globals_DestroyFunc)( PSH_Globals globals );
typedef struct PSH_Globals_FuncsRec_
{
  PSH_Globals_NewFunc create;         /* 0x000 */
  PSH_Globals_SetScaleFunc set_scale; /* 0x008 */
  PSH_Globals_DestroyFunc destroy;    /* 0x010 */
} PSH_Globals_FuncsRec, *PSH_Globals_Funcs;
typedef struct T1_HintsRec_* T1_Hints;
typedef void (*T1_Hints_OpenFunc)( T1_Hints hints );
typedef void (*T1_Hints_SetStemFunc)( T1_Hints hints, FT_UInt dimension, FT_Fixed* coords );
typedef void (*T1_Hints_SetStem3Func)( T1_Hints hints, FT_UInt dimension, FT_Fixed* coords );
typedef void (*T1_Hints_ResetFunc)( T1_Hints hints, FT_UInt end_point );
typedef FT_Error (*T1_Hints_CloseFunc)( T1_Hints hints, FT_UInt end_point );
typedef FT_Error (*T1_Hints_ApplyFunc)( T1_Hints hints, FT_Outline* outline, PSH_Globals globals, FT_Render_Mode hint_mode );
typedef struct T1_Hints_FuncsRec_
{
  T1_Hints hints;              /* 0x000 */
  T1_Hints_OpenFunc open;      /* 0x008 */
  T1_Hints_CloseFunc close;    /* 0x010 */
  T1_Hints_SetStemFunc stem;   /* 0x018 */
  T1_Hints_SetStem3Func stem3; /* 0x020 */
  T1_Hints_ResetFunc reset;    /* 0x028 */
  T1_Hints_ApplyFunc apply;    /* 0x030 */
} T1_Hints_FuncsRec;
typedef struct T2_HintsRec_* T2_Hints;
typedef void (*T2_Hints_OpenFunc)( T2_Hints hints );
typedef void (*T2_Hints_StemsFunc)( T2_Hints hints, FT_UInt dimension, FT_Int count, FT_Fixed* coordinates );
typedef void (*T2_Hints_MaskFunc)( T2_Hints hints, FT_UInt end_point, FT_UInt bit_count, const FT_Byte* bytes );
typedef void (*T2_Hints_CounterFunc)( T2_Hints hints, FT_UInt bit_count, const FT_Byte* bytes );
typedef FT_Error (*T2_Hints_CloseFunc)( T2_Hints hints, FT_UInt end_point );
typedef FT_Error (*T2_Hints_ApplyFunc)( T2_Hints hints, FT_Outline* outline, PSH_Globals globals, FT_Render_Mode hint_mode );
typedef struct T2_Hints_FuncsRec_
{
  T2_Hints hints;               /* 0x000 */
  T2_Hints_OpenFunc open;       /* 0x008 */
  T2_Hints_CloseFunc close;     /* 0x010 */
  T2_Hints_StemsFunc stems;     /* 0x018 */
  T2_Hints_MaskFunc hintmask;   /* 0x020 */
  T2_Hints_CounterFunc counter; /* 0x028 */
  T2_Hints_ApplyFunc apply;     /* 0x030 */
} T2_Hints_FuncsRec;
typedef struct PSH_GlobalsRec_
{
  FT_Memory memory;               /* 0x000 */
  unsigned char  unk0x008[0x9C0]; /* 0x008 */
} PSH_GlobalsRec;
typedef struct PS_HintsRec_
{
  FT_Memory memory;              /* 0x000 */
  unsigned char  unk0x008[0x70]; /* 0x008 */
} PS_HintsRec, *PS_Hints;
typedef struct PS_Hinter_Module_Rec_
{
  FT_ModuleRec root;                  /* 0x000 */
  PS_HintsRec ps_hints;               /* 0x018 */
  PSH_Globals_FuncsRec globals_funcs; /* 0x090 */
  T1_Hints_FuncsRec t1_funcs;         /* 0x0A8 */
  T2_Hints_FuncsRec t2_funcs;         /* 0x0E0 */
} PS_Hinter_ModuleRec, *PS_Hinter_Module;

// ps_hints_apply
FT_Error sub_0000000140A00FF0(PS_Hints ps_hints, FT_Outline* outline, PSH_Globals globals, FT_Render_Mode hint_mode);   // 0x0000000140A00FF0
// psh_globals_destroy
void sub_0000000140A01D60(PSH_Globals globals);   // 0x0000000140A01D60
// psh_globals_new
FT_Error sub_0000000140A01DA0(FT_Memory memory, T1_Private* priv, PSH_Globals *aglobals);   // 0x0000000140A01DA0
// psh_globals_set_scale
void sub_0000000140A020A0(PSH_Globals globals, FT_Fixed x_scale, FT_Fixed y_scale, FT_Fixed x_delta, FT_Fixed y_delta);   // 0x0000000140A020A0
// iblis: differs FreeType 2.9 declares it with these types; the ABI is the same
// ps_hints_t1stem3
void sub_0000000140A02E70(PS_Hints hints, FT_UInt dimension, FT_Fixed* stems);   // 0x0000000140A02E70
// iblis: differs FreeType 2.9 declares it with these types; the ABI is the same
// ps_hints_t1reset
void sub_0000000140A02F80(PS_Hints hints, FT_UInt end_point);   // 0x0000000140A02F80
// iblis: differs FreeType 2.9 declares it with these types; the ABI is the same
// ps_hints_t2mask
void sub_0000000140A03020(PS_Hints hints, FT_UInt end_point, FT_UInt bit_count, const FT_Byte* bytes);   // 0x0000000140A03020
// iblis: differs FreeType prototype; this unit spells the record types its own way
// ps_hints_t2counter
void sub_0000000140A030C0(PS_Hints hints, FT_UInt bit_count, const FT_Byte* bytes);   // 0x0000000140A030C0
// iblis: differs FreeType prototype; this unit spells the record types its own way
// ps_hints_close
FT_Error sub_0000000140A03160(PS_Hints hints, FT_UInt end_point);   // 0x0000000140A03160
// iblis: differs FreeType 2.9 declares it with these types; the ABI is the same
// t1_hints_open
void sub_0000000140A031B0(T1_Hints hints);   // 0x0000000140A031B0
// t1_hints_stem
void sub_0000000140A031D0(T1_Hints hints, FT_UInt dimension, FT_Fixed* coords);   // 0x0000000140A031D0
// t2_hints_open
void sub_0000000140A03260(T2_Hints hints);   // 0x0000000140A03260
// t2_hints_stems
void sub_0000000140A03280(T2_Hints hints, FT_UInt dimension, FT_Int count, FT_Fixed* coords);   // 0x0000000140A03280

static void ps_hints_init(PS_Hints hints, FT_Memory memory)
{
  FT_ZERO( hints );
  hints->memory = memory;
}

static void psh_globals_funcs_init(PSH_Globals_FuncsRec* funcs)
{
  funcs->create    = sub_0000000140A01DA0;
  funcs->set_scale = sub_0000000140A020A0;
  funcs->destroy   = sub_0000000140A01D60;
}

static void t1_hints_funcs_init(T1_Hints_FuncsRec* funcs)
{
  FT_ZERO( funcs );

  funcs->open  = (T1_Hints_OpenFunc)    sub_0000000140A031B0;
  funcs->close = (T1_Hints_CloseFunc)   sub_0000000140A03160;
  funcs->stem  = (T1_Hints_SetStemFunc) sub_0000000140A031D0;
  funcs->stem3 = (T1_Hints_SetStem3Func)sub_0000000140A02E70;
  funcs->reset = (T1_Hints_ResetFunc)   sub_0000000140A02F80;
  funcs->apply = (T1_Hints_ApplyFunc)   sub_0000000140A00FF0;
}

static void t2_hints_funcs_init(T2_Hints_FuncsRec* funcs)
{
  FT_ZERO( funcs );

  funcs->open    = (T2_Hints_OpenFunc)   sub_0000000140A03260;
  funcs->close   = (T2_Hints_CloseFunc)  sub_0000000140A03160;
  funcs->stems   = (T2_Hints_StemsFunc)  sub_0000000140A03280;
  funcs->hintmask= (T2_Hints_MaskFunc)   sub_0000000140A03020;
  funcs->counter = (T2_Hints_CounterFunc)sub_0000000140A030C0;
  funcs->apply   = (T2_Hints_ApplyFunc)  sub_0000000140A00FF0;
}

// 0x0000000140A021D0
FT_Error sub_0000000140A021D0(PS_Hinter_Module module)
{
  FT_Memory  memory = module->root.memory;
  void*      ph     = &module->ps_hints;

  ps_hints_init( &module->ps_hints, memory );

  psh_globals_funcs_init( &module->globals_funcs );

  t1_hints_funcs_init( &module->t1_funcs );
  module->t1_funcs.hints = (T1_Hints)ph;

  t2_hints_funcs_init( &module->t2_funcs );
  module->t2_funcs.hints = (T2_Hints)ph;

  return 0;
}
