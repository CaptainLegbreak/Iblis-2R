// Destroy_Module from the published source of FreeType 2.9.1 (src/base/ftobjs.c, src/base/ftutil.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 1996-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// Copyright 2002-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

#define NULL  0
#define FT_MODULE( x )  ( (FT_Module)(x) )
#define FT_MODULE_CLASS( x )    FT_MODULE( x )->clazz
#define FT_MODULE_RENDERER            2
#define FT_MODULE_IS_RENDERER( x )  ( FT_MODULE_CLASS( x )->module_flags & \
                                      FT_MODULE_RENDERER )
#define FT_RENDERER( x )       ( (FT_Renderer)(x) )
#define FT_BEGIN_STMNT  do {
#define FT_END_STMNT    } while ( 0 )
#define FT_MEM_FREE( ptr )                \
          FT_BEGIN_STMNT                  \
            ft_mem_free( memory, (ptr) ); \
            (ptr) = NULL;                 \
          FT_END_STMNT
#define FT_FREE( ptr )  FT_MEM_FREE( ptr )
#define FT_MODULE_FONT_DRIVER         1
#define FT_MODULE_IS_DRIVER( x )  ( FT_MODULE_CLASS( x )->module_flags & \
                                    FT_MODULE_FONT_DRIVER )
#define FT_DRIVER( x )  ( (FT_Driver)(x) )

typedef struct FT_MemoryRec_* FT_Memory;
typedef void (*FT_Free_Func)( FT_Memory memory, void* block );
struct FT_MemoryRec_
{
  unsigned char  unk0x000[0x10]; /* 0x000 */
  FT_Free_Func free;             /* 0x010 */
  unsigned char  unk0x018[0x8];  /* 0x018 */
};
typedef enum FT_Glyph_Format_
  {
    FT_GLYPH_FORMAT_NONE = ( ( (unsigned long)0 << 24 ) | ( (unsigned long)0 << 16 ) | ( (unsigned long)0 << 8 ) | (unsigned long)0 ),
    FT_GLYPH_FORMAT_COMPOSITE = ( ( (unsigned long)'c' << 24 ) | ( (unsigned long)'o' << 16 ) | ( (unsigned long)'m' << 8 ) | (unsigned long)'p' ),
    FT_GLYPH_FORMAT_BITMAP = ( ( (unsigned long)'b' << 24 ) | ( (unsigned long)'i' << 16 ) | ( (unsigned long)'t' << 8 ) | (unsigned long)'s' ),
    FT_GLYPH_FORMAT_OUTLINE = ( ( (unsigned long)'o' << 24 ) | ( (unsigned long)'u' << 16 ) | ( (unsigned long)'t' << 8 ) | (unsigned long)'l' ),
    FT_GLYPH_FORMAT_PLOTTER = ( ( (unsigned long)'p' << 24 ) | ( (unsigned long)'l' << 16 ) | ( (unsigned long)'o' << 8 ) | (unsigned long)'t' )
  } FT_Glyph_Format;
typedef struct FT_RasterRec_* FT_Raster;
typedef void (*FT_Raster_DoneFunc)( FT_Raster raster );
typedef struct FT_Raster_Funcs_
{
  FT_Glyph_Format glyph_format;   /* 0x000 */
  unsigned char  unk0x004[0x24];  /* 0x004 */
  FT_Raster_DoneFunc raster_done; /* 0x028 */
} FT_Raster_Funcs;
typedef unsigned long FT_ULong;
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
typedef struct FT_FaceRec_* FT_Face;
typedef struct FT_FaceRec_
{
  unsigned char  unk0x000[0x98]; /* 0x000 */
  FT_Memory memory;              /* 0x098 */
  unsigned char  unk0x0A0[0x38]; /* 0x0A0 */
} FT_FaceRec;
typedef void (*FT_Module_Destructor)( FT_Module module );
typedef struct FT_Module_Class_
{
  FT_ULong module_flags;            /* 0x000 */
  unsigned char  unk0x004[0x24];    /* 0x004 */
  FT_Module_Destructor module_done; /* 0x028 */
  unsigned char  unk0x030[0x8];     /* 0x030 */
} FT_Module_Class;
typedef struct FT_Renderer_Class_
{
  FT_Module_Class root;          /* 0x000 */
  FT_Glyph_Format glyph_format;  /* 0x038 */
  unsigned char  unk0x03C[0x24]; /* 0x03C */
  FT_Raster_Funcs* raster_class; /* 0x060 */
} FT_Renderer_Class;
typedef struct FT_Driver_ClassRec_
{
  FT_Module_Class root;          /* 0x000 */
  unsigned char  unk0x038[0x70]; /* 0x038 */
} FT_Driver_ClassRec, *FT_Driver_Class;
typedef struct FT_ModuleRec_
{
  FT_Module_Class* clazz; /* 0x000 */
  FT_Library library;     /* 0x008 */
  FT_Memory memory;       /* 0x010 */
} FT_ModuleRec;
typedef struct FT_RendererRec_
{
  FT_ModuleRec root;             /* 0x000 */
  FT_Renderer_Class* clazz;      /* 0x018 */
  FT_Glyph_Format glyph_format;  /* 0x020 */
  unsigned char  unk0x024[0x3C]; /* 0x024 */
  FT_Raster raster;              /* 0x060 */
  unsigned char  unk0x068[0x10]; /* 0x068 */
} FT_RendererRec;
typedef struct FT_DriverRec_
{
  FT_ModuleRec root;            /* 0x000 */
  FT_Driver_Class clazz;        /* 0x018 */
  FT_ListRec faces_list;        /* 0x020 */
  unsigned char  unk0x030[0x8]; /* 0x030 */
} FT_DriverRec;
typedef struct FT_LibraryRec_
{
  FT_Memory memory;               /* 0x000 */
  unsigned char  unk0x008[0x110]; /* 0x008 */
  FT_ListRec renderers;           /* 0x118 */
  FT_Renderer cur_renderer;       /* 0x128 */
  FT_Module auto_hinter;          /* 0x130 */
  unsigned char  unk0x138[0x28];  /* 0x138 */
} FT_LibraryRec;
typedef void (*FT_List_Destructor)( FT_Memory memory, void* data, void* user );

// destroy_face
void sub_00000001409D7210(FT_Memory memory, FT_Face face, FT_Driver driver);   // 0x00000001409D7210
// iblis: differs FreeType 2.9 declares it with these types; the ABI is the same

static FT_ListNode FT_List_Find(FT_List list, void* data)
{
  FT_ListNode  cur;

  if ( !list )
    return NULL;

  cur = list->head;
  while ( cur )
  {
    if ( cur->data == data )
      return cur;

    cur = cur->next;
  }

  return NULL;
}

static void FT_List_Remove(FT_List list, FT_ListNode node)
{
  FT_ListNode  before, after;

  if ( !list || !node )
    return;

  before = node->prev;
  after  = node->next;

  if ( before )
    before->next = after;
  else
    list->head = after;

  if ( after )
    after->prev = before;
  else
    list->tail = before;
}

static void ft_mem_free(FT_Memory memory, const void *P)
{
  if ( P )
    memory->free( memory, (void*)P );
}

static FT_Renderer FT_Lookup_Renderer(FT_Library library, FT_Glyph_Format format, FT_ListNode* node)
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

static void ft_set_current_renderer(FT_Library library)
{
  FT_Renderer  renderer;

  renderer = FT_Lookup_Renderer( library, FT_GLYPH_FORMAT_OUTLINE, 0 );
  library->cur_renderer = renderer;
}

static void ft_remove_renderer(FT_Module module)
{
  FT_Library   library;
  FT_Memory    memory;
  FT_ListNode  node;

  library = module->library;
  if ( !library )
    return;

  memory = library->memory;

  node = FT_List_Find( &library->renderers, module );
  if ( node )
  {
    FT_Renderer  render = FT_RENDERER( module );

    /* release raster object, if any */
    if ( render->clazz->glyph_format == FT_GLYPH_FORMAT_OUTLINE &&
         render->raster                                         )
      render->clazz->raster_class->raster_done( render->raster );

    /* remove from list */
    FT_List_Remove( &library->renderers, node );
    FT_FREE( node );

    ft_set_current_renderer( library );
  }
}

static void FT_List_Finalize(FT_List list, FT_List_Destructor destroy, FT_Memory memory, void* user)
{
  FT_ListNode  cur;

  if ( !list || !memory )
    return;

  cur = list->head;
  while ( cur )
  {
    FT_ListNode  next = cur->next;
    void*        data = cur->data;

    if ( destroy )
      destroy( memory, data, user );

    FT_FREE( cur );
    cur = next;
  }

  list->head = NULL;
  list->tail = NULL;
}

static void Destroy_Driver(FT_Driver driver)
{
  FT_List_Finalize( &driver->faces_list,
                    (FT_List_Destructor)sub_00000001409D7210,
                    driver->root.memory,
                    driver );
}

// 0x00000001409D8830
void sub_00000001409D8830(FT_Module module)
{
  FT_Memory         memory  = module->memory;
  FT_Module_Class*  clazz   = module->clazz;
  FT_Library        library = module->library;

  if ( library && library->auto_hinter == module )
    library->auto_hinter = NULL;

  /* if the module is a renderer */
  if ( FT_MODULE_IS_RENDERER( module ) )
    ft_remove_renderer( module );

  /* if the module is a font driver, add some steps */
  if ( FT_MODULE_IS_DRIVER( module ) )
    Destroy_Driver( FT_DRIVER( module ) );

  /* finalize the module object */
  if ( clazz->module_done )
    clazz->module_done( module );

  /* discard it */
  FT_FREE( module );
}
