// FT_Add_Module from the published source of FreeType 2.9.1 (src/base/ftobjs.c, src/base/ftutil.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 1996-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// Copyright 2002-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
extern "C" int strcmp(const char* szLeft, const char* szRight);

template <typename T>
inline T* cplusplus_typeof( T*, void* v ) { return static_cast<T*>( v ); }

#define NULL  0
#define FREETYPE_MAJOR  2
#define FREETYPE_MINOR  9
#define FREETYPE_VER_FIXED  ( ( (FT_Long)FREETYPE_MAJOR << 16 ) | \
                                FREETYPE_MINOR                  )
#define ft_strcmp   strcmp
#define FT_MAX_MODULES  32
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
#define FT_ALLOC( ptr, size )                           \
          FT_MEM_SET_ERROR( FT_MEM_ALLOC( ptr, size ) )
#define FT_MODULE( x )  ( (FT_Module)(x) )
#define FT_MODULE_CLASS( x )    FT_MODULE( x )->clazz
#define FT_MODULE_RENDERER            2
#define FT_MODULE_IS_RENDERER( x )  ( FT_MODULE_CLASS( x )->module_flags & \
                                      FT_MODULE_RENDERER )
#define FT_MEM_NEW( ptr )                        \
          FT_MEM_ALLOC( ptr, sizeof ( *(ptr) ) )
#define FT_NEW( ptr )  FT_MEM_SET_ERROR( FT_MEM_NEW( ptr ) )
#define FT_RENDERER( x )       ( (FT_Renderer)(x) )
#define FT_BEGIN_STMNT  do {
#define FT_END_STMNT    } while ( 0 )
#define FT_MEM_FREE( ptr )                \
          FT_BEGIN_STMNT                  \
            ft_mem_free( memory, (ptr) ); \
            (ptr) = NULL;                 \
          FT_END_STMNT
#define FT_FREE( ptr )  FT_MEM_FREE( ptr )
#define FT_MODULE_HINTER              4
#define FT_MODULE_IS_HINTER( x )  ( FT_MODULE_CLASS( x )->module_flags & \
                                    FT_MODULE_HINTER )
#define FT_MODULE_FONT_DRIVER         1
#define FT_MODULE_IS_DRIVER( x )  ( FT_MODULE_CLASS( x )->module_flags & \
                                    FT_MODULE_FONT_DRIVER )
#define FT_DRIVER( x )  ( (FT_Driver)(x) )

enum
{
  FT_Err_Ok = 0,
  FT_Err_Invalid_Argument = 6,
  FT_Err_Invalid_Library_Handle = 0x21,
  FT_Err_Invalid_Version = 4,
  FT_Err_Lower_Module_Version = 5,
  FT_Err_Out_Of_Memory = 0x40,
  FT_Err_Too_Many_Drivers = 0x30
};

typedef unsigned __int64 size_t;
typedef struct FT_MemoryRec_* FT_Memory;
typedef void* (*FT_Alloc_Func)( FT_Memory memory, long size );
typedef void (*FT_Free_Func)( FT_Memory memory, void* block );
struct FT_MemoryRec_
{
  unsigned char  unk0x000[0x8]; /* 0x000 */
  FT_Alloc_Func alloc;          /* 0x008 */
  FT_Free_Func free;            /* 0x010 */
  unsigned char  unk0x018[0x8]; /* 0x018 */
};
typedef struct FT_Vector_  FT_Vector;
typedef enum FT_Glyph_Format_
  {
    FT_GLYPH_FORMAT_NONE = ( ( (unsigned long)0 << 24 ) | ( (unsigned long)0 << 16 ) | ( (unsigned long)0 << 8 ) | (unsigned long)0 ),
    FT_GLYPH_FORMAT_COMPOSITE = ( ( (unsigned long)'c' << 24 ) | ( (unsigned long)'o' << 16 ) | ( (unsigned long)'m' << 8 ) | (unsigned long)'p' ),
    FT_GLYPH_FORMAT_BITMAP = ( ( (unsigned long)'b' << 24 ) | ( (unsigned long)'i' << 16 ) | ( (unsigned long)'t' << 8 ) | (unsigned long)'s' ),
    FT_GLYPH_FORMAT_OUTLINE = ( ( (unsigned long)'o' << 24 ) | ( (unsigned long)'u' << 16 ) | ( (unsigned long)'t' << 8 ) | (unsigned long)'l' ),
    FT_GLYPH_FORMAT_PLOTTER = ( ( (unsigned long)'p' << 24 ) | ( (unsigned long)'l' << 16 ) | ( (unsigned long)'o' << 8 ) | (unsigned long)'t' )
  } FT_Glyph_Format;
typedef struct FT_RasterRec_* FT_Raster;
typedef struct FT_Raster_Params_  FT_Raster_Params;
typedef int (*FT_Raster_NewFunc)( void* memory, FT_Raster* raster );
typedef void (*FT_Raster_DoneFunc)( FT_Raster raster );
typedef int (*FT_Raster_RenderFunc)( FT_Raster raster, const FT_Raster_Params* params );
typedef struct FT_Raster_Funcs_
{
  FT_Glyph_Format glyph_format;       /* 0x000 */
  unsigned char  unk0x004[0x4];       /* 0x004 */
  FT_Raster_NewFunc raster_new;       /* 0x008 */
  unsigned char  unk0x010[0x10];      /* 0x010 */
  FT_Raster_RenderFunc raster_render; /* 0x020 */
  FT_Raster_DoneFunc raster_done;     /* 0x028 */
} FT_Raster_Funcs;
typedef char FT_String;
typedef unsigned int FT_UInt;
typedef signed long FT_Long;
typedef unsigned long FT_ULong;
typedef signed long FT_Fixed;
typedef int FT_Error;
typedef void* FT_Pointer;
typedef size_t FT_Offset;
typedef struct FT_ListNodeRec_* FT_ListNode;
typedef struct FT_ListRec_* FT_List;
typedef struct FT_ListNodeRec_
{
  FT_ListNode prev; /* 0x000 */
  FT_ListNode next; /* 0x008 */
  void* data;       /* 0x010 */
} FT_ListNodeRec;
typedef struct FT_ListRec_
{
  FT_ListNode head; /* 0x000 */
  FT_ListNode tail; /* 0x008 */
} FT_ListRec;
typedef struct FT_LibraryRec_ *FT_Library;
typedef struct FT_ModuleRec_* FT_Module;
typedef struct FT_DriverRec_* FT_Driver;
typedef struct FT_RendererRec_* FT_Renderer;
typedef struct FT_GlyphSlotRec_* FT_GlyphSlot;
typedef struct FT_GlyphSlotRec_
{
  FT_Library library;            /* 0x000 */
  unsigned char  unk0x008[0x8];  /* 0x008 */
  FT_GlyphSlot next;             /* 0x010 */
  unsigned char  unk0x018[0xE0]; /* 0x018 */
} FT_GlyphSlotRec;
typedef enum FT_Render_Mode_
  {
    FT_RENDER_MODE_NORMAL = 0,
    FT_RENDER_MODE_LIGHT,
    FT_RENDER_MODE_MONO,
    FT_RENDER_MODE_LCD,
    FT_RENDER_MODE_LCD_V,
    FT_RENDER_MODE_MAX
  } FT_Render_Mode;
typedef FT_Error (*FT_Module_Constructor)( FT_Module module );
typedef struct FT_Module_Class_
{
  FT_ULong module_flags;             /* 0x000 */
  FT_Long module_size;               /* 0x004 */
  const FT_String* module_name;      /* 0x008 */
  FT_Fixed module_version;           /* 0x010 */
  FT_Fixed module_requires;          /* 0x014 */
  unsigned char  unk0x018[0x8];      /* 0x018 */
  FT_Module_Constructor module_init; /* 0x020 */
  unsigned char  unk0x028[0x10];     /* 0x028 */
} FT_Module_Class;
typedef FT_Error (*FT_Renderer_RenderFunc)( FT_Renderer renderer, FT_GlyphSlot slot, FT_Render_Mode mode, const FT_Vector* origin );
typedef struct FT_Renderer_Class_
{
  unsigned char  unk0x000[0x38];       /* 0x000 */
  FT_Glyph_Format glyph_format;        /* 0x038 */
  unsigned char  unk0x03C[0x4];        /* 0x03C */
  FT_Renderer_RenderFunc render_glyph; /* 0x040 */
  unsigned char  unk0x048[0x18];       /* 0x048 */
  FT_Raster_Funcs* raster_class;       /* 0x060 */
} FT_Renderer_Class;
typedef struct FT_Driver_ClassRec_
{
  unsigned char  unk0x000[0xA8]; /* 0x000 */
} FT_Driver_ClassRec, *FT_Driver_Class;
typedef struct FT_ModuleRec_
{
  FT_Module_Class* clazz; /* 0x000 */
  FT_Library library;     /* 0x008 */
  FT_Memory memory;       /* 0x010 */
} FT_ModuleRec;
typedef struct FT_RendererRec_
{
  unsigned char  unk0x000[0x18];      /* 0x000 */
  FT_Renderer_Class* clazz;           /* 0x018 */
  FT_Glyph_Format glyph_format;       /* 0x020 */
  unsigned char  unk0x024[0x3C];      /* 0x024 */
  FT_Raster raster;                   /* 0x060 */
  FT_Raster_RenderFunc raster_render; /* 0x068 */
  FT_Renderer_RenderFunc render;      /* 0x070 */
} FT_RendererRec;
typedef struct FT_DriverRec_
{
  unsigned char  unk0x000[0x18]; /* 0x000 */
  FT_Driver_Class clazz;         /* 0x018 */
  unsigned char  unk0x020[0x18]; /* 0x020 */
} FT_DriverRec;
typedef struct FT_LibraryRec_
{
  FT_Memory memory;              /* 0x000 */
  unsigned char  unk0x008[0xC];  /* 0x008 */
  FT_UInt num_modules;           /* 0x014 */
  FT_Module modules[32];         /* 0x018 */
  FT_ListRec renderers;          /* 0x118 */
  FT_Renderer cur_renderer;      /* 0x128 */
  FT_Module auto_hinter;         /* 0x130 */
  unsigned char  unk0x138[0x28]; /* 0x138 */
} FT_LibraryRec;

// FT_Remove_Module
FT_Error sub_00000001409D8D60(FT_Library library, FT_Module module);   // 0x00000001409D8D60
// iblis: differs FreeType prototype; this unit spells the record types its own way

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

static __forceinline FT_Pointer ft_mem_alloc(FT_Memory memory, FT_Long size, FT_Error *p_error)
{
  FT_Error    error;
  FT_Pointer  block = ft_mem_qalloc( memory, size, &error );

  if ( !error && size > 0 )
    FT_MEM_ZERO( block, size );

  *p_error = error;
  return block;
}

static __forceinline void FT_List_Add(FT_List list, FT_ListNode node)
{
  FT_ListNode  before;

  if ( !list || !node )
    return;

  before = list->tail;

  node->next = NULL;
  node->prev = before;

  if ( before )
    before->next = node;
  else
    list->head = node;

  list->tail = node;
}

static __forceinline FT_Renderer FT_Lookup_Renderer(FT_Library library, FT_Glyph_Format format, FT_ListNode* node)
{
  FT_ListNode  cur;
  FT_Renderer  result = NULL;

  if ( !library )
    goto Exit;

  cur = library->renderers.head;

  if ( node )
  {
    if ( *node )
      cur = (*node)->next;
    *node = NULL;
  }

  while ( cur )
  {
    FT_Renderer  renderer = FT_RENDERER( cur->data );

    if ( renderer->glyph_format == format )
    {
      if ( node )
        *node = cur;

      result = renderer;
      break;
    }
    cur = cur->next;
  }

Exit:
  return result;
}

static __forceinline void ft_set_current_renderer(FT_Library library)
{
  FT_Renderer  renderer;

  renderer = FT_Lookup_Renderer( library, FT_GLYPH_FORMAT_OUTLINE, 0 );
  library->cur_renderer = renderer;
}

static __forceinline void ft_mem_free(FT_Memory memory, const void *P)
{
  if ( P )
    memory->free( memory, (void*)P );
}

static __forceinline FT_Error ft_add_renderer(FT_Module module)
{
  FT_Library   library = module->library;
  FT_Memory    memory  = library->memory;
  FT_Error     error;
  FT_ListNode  node    = NULL;

  if ( FT_NEW( node ) )
    goto Exit;

  {
    FT_Renderer         render = FT_RENDERER( module );
    FT_Renderer_Class*  clazz  = (FT_Renderer_Class*)module->clazz;

    render->clazz        = clazz;
    render->glyph_format = clazz->glyph_format;

    /* allocate raster object if needed */
    if ( clazz->glyph_format == FT_GLYPH_FORMAT_OUTLINE &&
         clazz->raster_class->raster_new                )
    {
      error = clazz->raster_class->raster_new( memory, &render->raster );
      if ( error )
        goto Fail;

      render->raster_render = clazz->raster_class->raster_render;
      render->render        = clazz->render_glyph;
    }

    /* add to list */
    node->data = module;
    FT_List_Add( &library->renderers, node );

    ft_set_current_renderer( library );
  }

Fail:
  if ( error )
    FT_FREE( node );

Exit:
  return error;
}

// 0x00000001409D89E0
FT_Error sub_00000001409D89E0(FT_Library library, const FT_Module_Class* clazz)
{
    FT_Error   error;
    FT_Memory  memory;
    FT_Module  module = NULL;
    FT_UInt    nn;

#define FREETYPE_VER_FIXED ( ( (FT_Long)FREETYPE_MAJOR << 16 ) | FREETYPE_MINOR )

    if ( !library )
      return FT_Err_Invalid_Library_Handle;

    if ( !clazz )
      return FT_Err_Invalid_Argument;

    /* check FreeType version */
    if ( clazz->module_requires > FREETYPE_VER_FIXED )
      return FT_Err_Invalid_Version;

    /* look for a module with the same name in the library's table */
    for ( nn = 0; nn < library->num_modules; nn++ )
    {
      module = library->modules[nn];
      if ( ft_strcmp( module->clazz->module_name, clazz->module_name ) == 0 )
      {
        /* this installed module has the same name, compare their versions */
        if ( clazz->module_version <= module->clazz->module_version )
          return FT_Err_Lower_Module_Version;

        /* remove the module from our list, then exit the loop to replace */
        /* it by our new version..                                        */
        sub_00000001409D8D60( library, module );
        break;
      }
    }

    memory = library->memory;
    error  = FT_Err_Ok;

    if ( library->num_modules >= FT_MAX_MODULES )
    {
      error = FT_Err_Too_Many_Drivers;
      goto Exit;
    }

    /* allocate module object */
    if ( FT_ALLOC( module, clazz->module_size ) )
      goto Exit;

    /* base initialization */
    module->library = library;
    module->memory  = memory;
    module->clazz   = (FT_Module_Class*)clazz;

    /* check whether the module is a renderer - this must be performed */
    /* before the normal module initialization                         */
    if ( FT_MODULE_IS_RENDERER( module ) )
    {
      /* add to the renderers list */
      error = ft_add_renderer( module );
      if ( error )
        goto Fail;
    }

    /* is the module a auto-hinter? */
    if ( FT_MODULE_IS_HINTER( module ) )
      library->auto_hinter = module;

    /* if the module is a font driver */
    if ( FT_MODULE_IS_DRIVER( module ) )
    {
      FT_Driver  driver = FT_DRIVER( module );

      driver->clazz = (FT_Driver_Class)module->clazz;
    }

    if ( clazz->module_init )
    {
      error = clazz->module_init( module );
      if ( error )
        goto Fail;
    }

    /* add module to the library's table */
    library->modules[library->num_modules++] = module;

  Exit:
    return error;

  Fail:
    if ( FT_MODULE_IS_RENDERER( module ) )
    {
      FT_Renderer  renderer = FT_RENDERER( module );

      if ( renderer->clazz                                          &&
           renderer->clazz->glyph_format == FT_GLYPH_FORMAT_OUTLINE &&
           renderer->raster                                         )
        renderer->clazz->raster_class->raster_done( renderer->raster );
    }

    FT_FREE( module );
    goto Exit;
  }
