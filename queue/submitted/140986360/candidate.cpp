// FreeType 2.9.1 (FreeType licence): the library's own text.
// iblis: lang:c
#include <stddef.h>
#include <limits.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <setjmp.h>
#include <stdarg.h>
typedef signed int FT_Int32;
typedef unsigned int FT_UInt32;
typedef int FT_Fast;
typedef unsigned int FT_UFast;
typedef struct FT_MemoryRec_* FT_Memory;
typedef void*
  (*FT_Alloc_Func)( FT_Memory memory,
                    long size );
typedef void
  (*FT_Free_Func)( FT_Memory memory,
                   void* block );
typedef void*
  (*FT_Realloc_Func)( FT_Memory memory,
                      long cur_size,
                      long new_size,
                      void* block );
struct FT_MemoryRec_
  {
    void* user;
    FT_Alloc_Func alloc;
    FT_Free_Func free;
    FT_Realloc_Func realloc;
  };
typedef struct FT_StreamRec_* FT_Stream;
typedef union FT_StreamDesc_
  {
    long value;
    void* pointer;

  } FT_StreamDesc;
typedef unsigned long
  (*FT_Stream_IoFunc)( FT_Stream stream,
                       unsigned long offset,
                       unsigned char* buffer,
                       unsigned long count );
typedef void
  (*FT_Stream_CloseFunc)( FT_Stream stream );
typedef struct FT_StreamRec_
  {
    unsigned char* base;
    unsigned long size;
    unsigned long pos;

    FT_StreamDesc descriptor;
    FT_StreamDesc pathname;
    FT_Stream_IoFunc read;
    FT_Stream_CloseFunc close;

    FT_Memory memory;
    unsigned char* cursor;
    unsigned char* limit;

  } FT_StreamRec;
typedef signed long FT_Pos;
typedef struct FT_Vector_
  {
    FT_Pos x;
    FT_Pos y;

  } FT_Vector;
typedef struct FT_BBox_
  {
    FT_Pos xMin, yMin;
    FT_Pos xMax, yMax;

  } FT_BBox;
typedef struct FT_Bitmap_
  {
    unsigned int rows;
    unsigned int width;
    int pitch;
    unsigned char* buffer;
    unsigned short num_grays;
    unsigned char pixel_mode;
    unsigned char palette_mode;
    void* palette;

  } FT_Bitmap;
typedef struct FT_Outline_
  {
    short n_contours;
    short n_points;

    FT_Vector* points;
    char* tags;
    short* contours;

    int flags;

  } FT_Outline;
typedef enum FT_Glyph_Format_
  {
    FT_GLYPH_FORMAT_NONE = ( ( (unsigned long)0 << 24 ) | ( (unsigned long)0 << 16 ) | ( (unsigned long)0 << 8 ) | (unsigned long)0 ),

    FT_GLYPH_FORMAT_COMPOSITE = ( ( (unsigned long)'c' << 24 ) | ( (unsigned long)'o' << 16 ) | ( (unsigned long)'m' << 8 ) | (unsigned long)'p' ),
    FT_GLYPH_FORMAT_BITMAP = ( ( (unsigned long)'b' << 24 ) | ( (unsigned long)'i' << 16 ) | ( (unsigned long)'t' << 8 ) | (unsigned long)'s' ),
    FT_GLYPH_FORMAT_OUTLINE = ( ( (unsigned long)'o' << 24 ) | ( (unsigned long)'u' << 16 ) | ( (unsigned long)'t' << 8 ) | (unsigned long)'l' ),
    FT_GLYPH_FORMAT_PLOTTER = ( ( (unsigned long)'p' << 24 ) | ( (unsigned long)'l' << 16 ) | ( (unsigned long)'o' << 8 ) | (unsigned long)'t' )

  } FT_Glyph_Format;
typedef struct FT_RasterRec_* FT_Raster;
typedef struct FT_Span_
  {
    short x;
    unsigned short len;
    unsigned char coverage;

  } FT_Span;
typedef void
  (*FT_SpanFunc)( int y,
                  int count,
                  const FT_Span* spans,
                  void* user );
typedef int
  (*FT_Raster_BitTest_Func)( int y,
                             int x,
                             void* user );
typedef void
  (*FT_Raster_BitSet_Func)( int y,
                            int x,
                            void* user );
typedef struct FT_Raster_Params_
  {
    const FT_Bitmap* target;
    const void* source;
    int flags;
    FT_SpanFunc gray_spans;
    FT_SpanFunc black_spans;
    FT_Raster_BitTest_Func bit_test;
    FT_Raster_BitSet_Func bit_set;
    void* user;
    FT_BBox clip_box;

  } FT_Raster_Params;
typedef int
  (*FT_Raster_NewFunc)( void* memory,
                        FT_Raster* raster );
typedef void
  (*FT_Raster_DoneFunc)( FT_Raster raster );
typedef void
  (*FT_Raster_ResetFunc)( FT_Raster raster,
                          unsigned char* pool_base,
                          unsigned long pool_size );
typedef int
  (*FT_Raster_SetModeFunc)( FT_Raster raster,
                            unsigned long mode,
                            void* args );
typedef int
  (*FT_Raster_RenderFunc)( FT_Raster raster,
                           const FT_Raster_Params* params );
typedef struct FT_Raster_Funcs_
  {
    FT_Glyph_Format glyph_format;

    FT_Raster_NewFunc raster_new;
    FT_Raster_ResetFunc raster_reset;
    FT_Raster_SetModeFunc raster_set_mode;
    FT_Raster_RenderFunc raster_render;
    FT_Raster_DoneFunc raster_done;

  } FT_Raster_Funcs;
typedef unsigned char FT_Bool;
typedef signed char FT_Char;
typedef unsigned char FT_Byte;
typedef char FT_String;
typedef signed short FT_Short;
typedef unsigned short FT_UShort;
typedef signed int FT_Int;
typedef unsigned int FT_UInt;
typedef signed long FT_Long;
typedef unsigned long FT_ULong;
typedef signed long FT_Fixed;
typedef int FT_Error;
typedef void* FT_Pointer;
typedef size_t FT_Offset;
typedef struct FT_Matrix_
  {
    FT_Fixed xx, xy;
    FT_Fixed yx, yy;

  } FT_Matrix;
typedef void (*FT_Generic_Finalizer)( void* object );
typedef struct FT_Generic_
  {
    void* data;
    FT_Generic_Finalizer finalizer;

  } FT_Generic;
typedef struct FT_ListNodeRec_* FT_ListNode;
typedef struct FT_ListNodeRec_
  {
    FT_ListNode prev;
    FT_ListNode next;
    void* data;

  } FT_ListNodeRec;
typedef struct FT_ListRec_
  {
    FT_ListNode head;
    FT_ListNode tail;

  } FT_ListRec;
enum {




  FT_Err_Ok = 0x00,

  FT_Err_Invalid_Glyph_Format = 0x12 + 0,

  FT_Err_Invalid_Stream_Operation = 0x55 + 0,



  FT_Err_Max };
typedef struct FT_Glyph_Metrics_
  {
    FT_Pos width;
    FT_Pos height;

    FT_Pos horiBearingX;
    FT_Pos horiBearingY;
    FT_Pos horiAdvance;

    FT_Pos vertBearingX;
    FT_Pos vertBearingY;
    FT_Pos vertAdvance;

  } FT_Glyph_Metrics;
typedef struct FT_Bitmap_Size_
  {
    FT_Short height;
    FT_Short width;

    FT_Pos size;

    FT_Pos x_ppem;
    FT_Pos y_ppem;

  } FT_Bitmap_Size;
typedef struct FT_LibraryRec_ *FT_Library;
typedef struct FT_ModuleRec_* FT_Module;
typedef struct FT_DriverRec_* FT_Driver;
typedef struct FT_RendererRec_* FT_Renderer;
typedef struct FT_FaceRec_* FT_Face;
typedef struct FT_SizeRec_* FT_Size;
typedef struct FT_GlyphSlotRec_* FT_GlyphSlot;
typedef struct FT_CharMapRec_* FT_CharMap;
typedef enum FT_Encoding_
  {
    FT_ENCODING_NONE = ( ( (FT_UInt32)(0) << 24 ) | ( (FT_UInt32)(0) << 16 ) | ( (FT_UInt32)(0) << 8 ) | (FT_UInt32)(0) ),

    FT_ENCODING_MS_SYMBOL = ( ( (FT_UInt32)('s') << 24 ) | ( (FT_UInt32)('y') << 16 ) | ( (FT_UInt32)('m') << 8 ) | (FT_UInt32)('b') ),
    FT_ENCODING_UNICODE = ( ( (FT_UInt32)('u') << 24 ) | ( (FT_UInt32)('n') << 16 ) | ( (FT_UInt32)('i') << 8 ) | (FT_UInt32)('c') ),

    FT_ENCODING_SJIS = ( ( (FT_UInt32)('s') << 24 ) | ( (FT_UInt32)('j') << 16 ) | ( (FT_UInt32)('i') << 8 ) | (FT_UInt32)('s') ),
    FT_ENCODING_PRC = ( ( (FT_UInt32)('g') << 24 ) | ( (FT_UInt32)('b') << 16 ) | ( (FT_UInt32)(' ') << 8 ) | (FT_UInt32)(' ') ),
    FT_ENCODING_BIG5 = ( ( (FT_UInt32)('b') << 24 ) | ( (FT_UInt32)('i') << 16 ) | ( (FT_UInt32)('g') << 8 ) | (FT_UInt32)('5') ),
    FT_ENCODING_WANSUNG = ( ( (FT_UInt32)('w') << 24 ) | ( (FT_UInt32)('a') << 16 ) | ( (FT_UInt32)('n') << 8 ) | (FT_UInt32)('s') ),
    FT_ENCODING_JOHAB = ( ( (FT_UInt32)('j') << 24 ) | ( (FT_UInt32)('o') << 16 ) | ( (FT_UInt32)('h') << 8 ) | (FT_UInt32)('a') ),


    FT_ENCODING_GB2312 = FT_ENCODING_PRC,
    FT_ENCODING_MS_SJIS = FT_ENCODING_SJIS,
    FT_ENCODING_MS_GB2312 = FT_ENCODING_PRC,
    FT_ENCODING_MS_BIG5 = FT_ENCODING_BIG5,
    FT_ENCODING_MS_WANSUNG = FT_ENCODING_WANSUNG,
    FT_ENCODING_MS_JOHAB = FT_ENCODING_JOHAB,

    FT_ENCODING_ADOBE_STANDARD = ( ( (FT_UInt32)('A') << 24 ) | ( (FT_UInt32)('D') << 16 ) | ( (FT_UInt32)('O') << 8 ) | (FT_UInt32)('B') ),
    FT_ENCODING_ADOBE_EXPERT = ( ( (FT_UInt32)('A') << 24 ) | ( (FT_UInt32)('D') << 16 ) | ( (FT_UInt32)('B') << 8 ) | (FT_UInt32)('E') ),
    FT_ENCODING_ADOBE_CUSTOM = ( ( (FT_UInt32)('A') << 24 ) | ( (FT_UInt32)('D') << 16 ) | ( (FT_UInt32)('B') << 8 ) | (FT_UInt32)('C') ),
    FT_ENCODING_ADOBE_LATIN_1 = ( ( (FT_UInt32)('l') << 24 ) | ( (FT_UInt32)('a') << 16 ) | ( (FT_UInt32)('t') << 8 ) | (FT_UInt32)('1') ),

    FT_ENCODING_OLD_LATIN_2 = ( ( (FT_UInt32)('l') << 24 ) | ( (FT_UInt32)('a') << 16 ) | ( (FT_UInt32)('t') << 8 ) | (FT_UInt32)('2') ),

    FT_ENCODING_APPLE_ROMAN = ( ( (FT_UInt32)('a') << 24 ) | ( (FT_UInt32)('r') << 16 ) | ( (FT_UInt32)('m') << 8 ) | (FT_UInt32)('n') )

  } FT_Encoding;
typedef struct FT_CharMapRec_
  {
    FT_Face face;
    FT_Encoding encoding;
    FT_UShort platform_id;
    FT_UShort encoding_id;

  } FT_CharMapRec;
typedef struct FT_Face_InternalRec_* FT_Face_Internal;
typedef struct FT_FaceRec_
  {
    FT_Long num_faces;
    FT_Long face_index;

    FT_Long face_flags;
    FT_Long style_flags;

    FT_Long num_glyphs;

    FT_String* family_name;
    FT_String* style_name;

    FT_Int num_fixed_sizes;
    FT_Bitmap_Size* available_sizes;

    FT_Int num_charmaps;
    FT_CharMap* charmaps;

    FT_Generic generic;




    FT_BBox bbox;

    FT_UShort units_per_EM;
    FT_Short ascender;
    FT_Short descender;
    FT_Short height;

    FT_Short max_advance_width;
    FT_Short max_advance_height;

    FT_Short underline_position;
    FT_Short underline_thickness;

    FT_GlyphSlot glyph;
    FT_Size size;
    FT_CharMap charmap;



    FT_Driver driver;
    FT_Memory memory;
    FT_Stream stream;

    FT_ListRec sizes_list;

    FT_Generic autohint;
    void* extensions;

    FT_Face_Internal internal;



  } FT_FaceRec;
typedef struct FT_Size_InternalRec_* FT_Size_Internal;
typedef struct FT_Size_Metrics_
  {
    FT_UShort x_ppem;
    FT_UShort y_ppem;

    FT_Fixed x_scale;
    FT_Fixed y_scale;

    FT_Pos ascender;
    FT_Pos descender;
    FT_Pos height;
    FT_Pos max_advance;

  } FT_Size_Metrics;
typedef struct FT_SizeRec_
  {
    FT_Face face;
    FT_Generic generic;
    FT_Size_Metrics metrics;
    FT_Size_Internal internal;

  } FT_SizeRec;
typedef struct FT_SubGlyphRec_* FT_SubGlyph;
typedef struct FT_Slot_InternalRec_* FT_Slot_Internal;
typedef struct FT_GlyphSlotRec_
  {
    FT_Library library;
    FT_Face face;
    FT_GlyphSlot next;
    FT_UInt reserved;
    FT_Generic generic;

    FT_Glyph_Metrics metrics;
    FT_Fixed linearHoriAdvance;
    FT_Fixed linearVertAdvance;
    FT_Vector advance;

    FT_Glyph_Format format;

    FT_Bitmap bitmap;
    FT_Int bitmap_left;
    FT_Int bitmap_top;

    FT_Outline outline;

    FT_UInt num_subglyphs;
    FT_SubGlyph subglyphs;

    void* control_data;
    long control_len;

    FT_Pos lsb_delta;
    FT_Pos rsb_delta;

    void* other;

    FT_Slot_Internal internal;

  } FT_GlyphSlotRec;
typedef struct FT_Parameter_
  {
    FT_ULong tag;
    FT_Pointer data;

  } FT_Parameter;
typedef enum FT_Size_Request_Type_
  {
    FT_SIZE_REQUEST_TYPE_NOMINAL,
    FT_SIZE_REQUEST_TYPE_REAL_DIM,
    FT_SIZE_REQUEST_TYPE_BBOX,
    FT_SIZE_REQUEST_TYPE_CELL,
    FT_SIZE_REQUEST_TYPE_SCALES,

    FT_SIZE_REQUEST_TYPE_MAX

  } FT_Size_Request_Type;
typedef struct FT_Size_RequestRec_
  {
    FT_Size_Request_Type type;
    FT_Long width;
    FT_Long height;
    FT_UInt horiResolution;
    FT_UInt vertResolution;

  } FT_Size_RequestRec;
typedef struct FT_Size_RequestRec_ *FT_Size_Request;
typedef enum FT_Render_Mode_
  {
    FT_RENDER_MODE_NORMAL = 0,
    FT_RENDER_MODE_LIGHT,
    FT_RENDER_MODE_MONO,
    FT_RENDER_MODE_LCD,
    FT_RENDER_MODE_LCD_V,

    FT_RENDER_MODE_MAX

  } FT_Render_Mode;
typedef FT_Pointer FT_Module_Interface;
typedef FT_Error
  (*FT_Module_Constructor)( FT_Module module );
typedef void
  (*FT_Module_Destructor)( FT_Module module );
typedef FT_Module_Interface
  (*FT_Module_Requester)( FT_Module module,
                          const char* name );
typedef struct FT_Module_Class_
  {
    FT_ULong module_flags;
    FT_Long module_size;
    const FT_String* module_name;
    FT_Fixed module_version;
    FT_Fixed module_requires;

    const void* module_interface;

    FT_Module_Constructor module_init;
    FT_Module_Destructor module_done;
    FT_Module_Requester get_interface;

  } FT_Module_Class;
typedef void
  (*FT_DebugHook_Func)( void* arg );
typedef struct FT_Glyph_Class_ FT_Glyph_Class;
typedef struct FT_GlyphRec_* FT_Glyph;
typedef struct FT_GlyphRec_
  {
    FT_Library library;
    const FT_Glyph_Class* clazz;
    FT_Glyph_Format format;
    FT_Vector advance;

  } FT_GlyphRec;
typedef FT_Error
  (*FT_Glyph_InitFunc)( FT_Glyph glyph,
                        FT_GlyphSlot slot );
typedef void
  (*FT_Glyph_DoneFunc)( FT_Glyph glyph );
typedef void
  (*FT_Glyph_TransformFunc)( FT_Glyph glyph,
                             const FT_Matrix* matrix,
                             const FT_Vector* delta );
typedef void
  (*FT_Glyph_GetBBoxFunc)( FT_Glyph glyph,
                           FT_BBox* abbox );
typedef FT_Error
  (*FT_Glyph_CopyFunc)( FT_Glyph source,
                        FT_Glyph target );
typedef FT_Error
  (*FT_Glyph_PrepareFunc)( FT_Glyph glyph,
                           FT_GlyphSlot slot );
struct FT_Glyph_Class_
  {
    FT_Long glyph_size;
    FT_Glyph_Format glyph_format;

    FT_Glyph_InitFunc glyph_init;
    FT_Glyph_DoneFunc glyph_done;
    FT_Glyph_CopyFunc glyph_copy;
    FT_Glyph_TransformFunc glyph_transform;
    FT_Glyph_GetBBoxFunc glyph_bbox;
    FT_Glyph_PrepareFunc glyph_prepare;
  };
typedef FT_Error
  (*FT_Renderer_RenderFunc)( FT_Renderer renderer,
                             FT_GlyphSlot slot,
                             FT_Render_Mode mode,
                             const FT_Vector* origin );
typedef FT_Error
  (*FT_Renderer_TransformFunc)( FT_Renderer renderer,
                                FT_GlyphSlot slot,
                                const FT_Matrix* matrix,
                                const FT_Vector* delta );
typedef void
  (*FT_Renderer_GetCBoxFunc)( FT_Renderer renderer,
                              FT_GlyphSlot slot,
                              FT_BBox* cbox );
typedef FT_Error
  (*FT_Renderer_SetModeFunc)( FT_Renderer renderer,
                              FT_ULong mode_tag,
                              FT_Pointer mode_ptr );
typedef struct FT_Renderer_Class_
  {
    FT_Module_Class root;

    FT_Glyph_Format glyph_format;

    FT_Renderer_RenderFunc render_glyph;
    FT_Renderer_TransformFunc transform_glyph;
    FT_Renderer_GetCBoxFunc get_glyph_cbox;
    FT_Renderer_SetModeFunc set_mode;

    FT_Raster_Funcs* raster_class;

  } FT_Renderer_Class;
typedef struct FT_SubGlyphRec_
  {
    FT_Int index;
    FT_UShort flags;
    FT_Int arg1;
    FT_Int arg2;
    FT_Matrix transform;

  } FT_SubGlyphRec;
typedef struct FT_GlyphLoadRec_
  {
    FT_Outline outline;
    FT_Vector* extra_points;
    FT_Vector* extra_points2;
    FT_UInt num_subglyphs;
    FT_SubGlyph subglyphs;

  } FT_GlyphLoadRec, *FT_GlyphLoad;
typedef struct FT_GlyphLoaderRec_
  {
    FT_Memory memory;
    FT_UInt max_points;
    FT_UInt max_contours;
    FT_UInt max_subglyphs;
    FT_Bool use_extra;

    FT_GlyphLoadRec base;
    FT_GlyphLoadRec current;

    void* other;

  } FT_GlyphLoaderRec, *FT_GlyphLoader;
extern FT_Error FT_GlyphLoader_CheckSubGlyphs( FT_GlyphLoader loader, FT_UInt n_subs );   // 0x0000000140963430
// iblis: differs the library's own declaration
extern void FT_GlyphLoader_Prepare( FT_GlyphLoader loader );   // 0x0000000140963560
// iblis: differs the library's own declaration
typedef FT_Error
  (*FT_Face_InitFunc)( FT_Stream stream,
                       FT_Face face,
                       FT_Int typeface_index,
                       FT_Int num_params,
                       FT_Parameter* parameters );
typedef void
  (*FT_Face_DoneFunc)( FT_Face face );
typedef FT_Error
  (*FT_Size_InitFunc)( FT_Size size );
typedef void
  (*FT_Size_DoneFunc)( FT_Size size );
typedef FT_Error
  (*FT_Slot_InitFunc)( FT_GlyphSlot slot );
typedef void
  (*FT_Slot_DoneFunc)( FT_GlyphSlot slot );
typedef FT_Error
  (*FT_Size_RequestFunc)( FT_Size size,
                          FT_Size_Request req );
typedef FT_Error
  (*FT_Size_SelectFunc)( FT_Size size,
                         FT_ULong size_index );
typedef FT_Error
  (*FT_Slot_LoadFunc)( FT_GlyphSlot slot,
                       FT_Size size,
                       FT_UInt glyph_index,
                       FT_Int32 load_flags );
typedef FT_Error
  (*FT_Face_GetKerningFunc)( FT_Face face,
                             FT_UInt left_glyph,
                             FT_UInt right_glyph,
                             FT_Vector* kerning );
typedef FT_Error
  (*FT_Face_AttachFunc)( FT_Face face,
                         FT_Stream stream );
typedef FT_Error
  (*FT_Face_GetAdvancesFunc)( FT_Face face,
                              FT_UInt first,
                              FT_UInt count,
                              FT_Int32 flags,
                              FT_Fixed* advances );
typedef struct FT_Driver_ClassRec_
  {
    FT_Module_Class root;

    FT_Long face_object_size;
    FT_Long size_object_size;
    FT_Long slot_object_size;

    FT_Face_InitFunc init_face;
    FT_Face_DoneFunc done_face;

    FT_Size_InitFunc init_size;
    FT_Size_DoneFunc done_size;

    FT_Slot_InitFunc init_slot;
    FT_Slot_DoneFunc done_slot;

    FT_Slot_LoadFunc load_glyph;

    FT_Face_GetKerningFunc get_kerning;
    FT_Face_AttachFunc attach_file;
    FT_Face_GetAdvancesFunc get_advances;


    FT_Size_RequestFunc request_size;
    FT_Size_SelectFunc select_size;

  } FT_Driver_ClassRec, *FT_Driver_Class;
typedef struct FT_AutoHinterRec_ *FT_AutoHinter;
typedef void
  (*FT_AutoHinter_GlobalGetFunc)( FT_AutoHinter hinter,
                                  FT_Face face,
                                  void** global_hints,
                                  long* global_len );
typedef void
  (*FT_AutoHinter_GlobalResetFunc)( FT_AutoHinter hinter,
                                    FT_Face face );
typedef FT_Error
  (*FT_AutoHinter_GlyphLoadFunc)( FT_AutoHinter hinter,
                                  FT_GlyphSlot slot,
                                  FT_Size size,
                                  FT_UInt glyph_index,
                                  FT_Int32 load_flags );
typedef struct FT_ServiceCacheRec_
  {
    FT_Pointer service_POSTSCRIPT_FONT_NAME;
    FT_Pointer service_MULTI_MASTERS;
    FT_Pointer service_METRICS_VARIATIONS;
    FT_Pointer service_GLYPH_DICT;
    FT_Pointer service_PFR_METRICS;
    FT_Pointer service_WINFNT;

  } FT_ServiceCacheRec, *FT_ServiceCache;
typedef struct FT_CMapRec_* FT_CMap;
typedef const struct FT_CMap_ClassRec_* FT_CMap_Class;
typedef struct FT_CMapRec_
  {
    FT_CharMapRec charmap;
    FT_CMap_Class clazz;

  } FT_CMapRec;
typedef FT_Error
  (*FT_CMap_InitFunc)( FT_CMap cmap,
                       FT_Pointer init_data );
typedef void
  (*FT_CMap_DoneFunc)( FT_CMap cmap );
typedef FT_UInt
  (*FT_CMap_CharIndexFunc)( FT_CMap cmap,
                            FT_UInt32 char_code );
typedef FT_UInt
  (*FT_CMap_CharNextFunc)( FT_CMap cmap,
                           FT_UInt32 *achar_code );
typedef FT_UInt
  (*FT_CMap_CharVarIndexFunc)( FT_CMap cmap,
                               FT_CMap unicode_cmap,
                               FT_UInt32 char_code,
                               FT_UInt32 variant_selector );
typedef FT_Bool
  (*FT_CMap_CharVarIsDefaultFunc)( FT_CMap cmap,
                                   FT_UInt32 char_code,
                                   FT_UInt32 variant_selector );
typedef FT_UInt32 *
  (*FT_CMap_VariantListFunc)( FT_CMap cmap,
                              FT_Memory mem );
typedef FT_UInt32 *
  (*FT_CMap_CharVariantListFunc)( FT_CMap cmap,
                                  FT_Memory mem,
                                  FT_UInt32 char_code );
typedef FT_UInt32 *
  (*FT_CMap_VariantCharListFunc)( FT_CMap cmap,
                                  FT_Memory mem,
                                  FT_UInt32 variant_selector );
typedef struct FT_CMap_ClassRec_
  {
    FT_ULong size;

    FT_CMap_InitFunc init;
    FT_CMap_DoneFunc done;
    FT_CMap_CharIndexFunc char_index;
    FT_CMap_CharNextFunc char_next;




    FT_CMap_CharVarIndexFunc char_var_index;
    FT_CMap_CharVarIsDefaultFunc char_var_default;
    FT_CMap_VariantListFunc variant_list;
    FT_CMap_CharVariantListFunc charvariant_list;
    FT_CMap_VariantCharListFunc variantchar_list;

  } FT_CMap_ClassRec;
typedef struct FT_Face_InternalRec_
  {
    FT_Matrix transform_matrix;
    FT_Vector transform_delta;
    FT_Int transform_flags;

    FT_ServiceCacheRec services;





    FT_Char no_stem_darkening;
    FT_Int32 random_seed;






    FT_Int refcount;

  } FT_Face_InternalRec;
typedef struct FT_Slot_InternalRec_
  {
    FT_GlyphLoader loader;
    FT_UInt flags;
    FT_Bool glyph_transformed;
    FT_Matrix glyph_matrix;
    FT_Vector glyph_delta;
    void* glyph_hints;

  } FT_GlyphSlot_InternalRec;
typedef struct FT_Size_InternalRec_
  {
    void* module_data;

    FT_Render_Mode autohint_mode;
    FT_Size_Metrics autohint_metrics;

  } FT_Size_InternalRec;
typedef struct FT_ModuleRec_
  {
    FT_Module_Class* clazz;
    FT_Library library;
    FT_Memory memory;

  } FT_ModuleRec;
typedef struct FT_RendererRec_
  {
    FT_ModuleRec root;
    FT_Renderer_Class* clazz;
    FT_Glyph_Format glyph_format;
    FT_Glyph_Class glyph_class;

    FT_Raster raster;
    FT_Raster_RenderFunc raster_render;
    FT_Renderer_RenderFunc render;

  } FT_RendererRec;
typedef struct FT_DriverRec_
  {
    FT_ModuleRec root;
    FT_Driver_Class clazz;
    FT_ListRec faces_list;
    FT_GlyphLoader glyph_loader;

  } FT_DriverRec;
typedef struct FT_LibraryRec_
  {
    FT_Memory memory;

    FT_Int version_major;
    FT_Int version_minor;
    FT_Int version_patch;

    FT_UInt num_modules;
    FT_Module modules[32];

    FT_ListRec renderers;
    FT_Renderer cur_renderer;
    FT_Module auto_hinter;

    FT_DebugHook_Func debug_hooks[4];
    FT_Int refcount;

  } FT_LibraryRec;
typedef FT_Error
  (*FT_Face_GetGlyphNameFunc)( FT_Face face,
                               FT_UInt glyph_index,
                               FT_Pointer buffer,
                               FT_UInt buffer_max );
typedef FT_UInt
  (*FT_Face_GetGlyphNameIndexFunc)( FT_Face face,
                                    FT_String* glyph_name );
typedef struct PS_FontInfoRec_
  {
    FT_String* version;
    FT_String* notice;
    FT_String* full_name;
    FT_String* family_name;
    FT_String* weight;
    FT_Long italic_angle;
    FT_Bool is_fixed_pitch;
    FT_Short underline_position;
    FT_UShort underline_thickness;

  } PS_FontInfoRec;
typedef struct PS_FontInfoRec_* PS_FontInfo;
typedef struct PS_PrivateRec_
  {
    FT_Int unique_id;
    FT_Int lenIV;

    FT_Byte num_blue_values;
    FT_Byte num_other_blues;
    FT_Byte num_family_blues;
    FT_Byte num_family_other_blues;

    FT_Short blue_values[14];
    FT_Short other_blues[10];

    FT_Short family_blues [14];
    FT_Short family_other_blues[10];

    FT_Fixed blue_scale;
    FT_Int blue_shift;
    FT_Int blue_fuzz;

    FT_UShort standard_width[1];
    FT_UShort standard_height[1];

    FT_Byte num_snap_widths;
    FT_Byte num_snap_heights;
    FT_Bool force_bold;
    FT_Bool round_stem_up;

    FT_Short snap_widths [13];
    FT_Short snap_heights[13];

    FT_Fixed expansion_factor;

    FT_Long language_group;
    FT_Long password;

    FT_Short min_feature[2];

  } PS_PrivateRec;
typedef struct PS_PrivateRec_* PS_Private;
typedef PS_PrivateRec T1_Private;
typedef struct PS_DesignMap_
  {
    FT_Byte num_points;
    FT_Long* design_points;
    FT_Fixed* blend_points;

  } PS_DesignMapRec, *PS_DesignMap;
typedef struct PS_BlendRec_
  {
    FT_UInt num_designs;
    FT_UInt num_axis;

    FT_String* axis_names[4];
    FT_Fixed* design_pos[16];
    PS_DesignMapRec design_map[4];

    FT_Fixed* weight_vector;
    FT_Fixed* default_weight_vector;

    PS_FontInfo font_infos[16 + 1];
    PS_Private privates [16 + 1];

    FT_ULong blend_bitflags;

    FT_BBox* bboxes [16 + 1];







    FT_UInt default_design_vector[16];
    FT_UInt num_default_design_vector;

  } PS_BlendRec, *PS_Blend;
typedef struct PSH_GlobalsRec_* PSH_Globals;
typedef FT_Error
  (*PSH_Globals_NewFunc)( FT_Memory memory,
                          T1_Private* private_dict,
                          PSH_Globals* aglobals );
typedef void
  (*PSH_Globals_SetScaleFunc)( PSH_Globals globals,
                               FT_Fixed x_scale,
                               FT_Fixed y_scale,
                               FT_Fixed x_delta,
                               FT_Fixed y_delta );
typedef void
  (*PSH_Globals_DestroyFunc)( PSH_Globals globals );
typedef struct PSH_Globals_FuncsRec_
  {
    PSH_Globals_NewFunc create;
    PSH_Globals_SetScaleFunc set_scale;
    PSH_Globals_DestroyFunc destroy;

  } PSH_Globals_FuncsRec, *PSH_Globals_Funcs;
typedef struct T1_HintsRec_* T1_Hints;
typedef const struct T1_Hints_FuncsRec_* T1_Hints_Funcs;
typedef void
  (*T1_Hints_OpenFunc)( T1_Hints hints );
typedef void
  (*T1_Hints_SetStemFunc)( T1_Hints hints,
                           FT_UInt dimension,
                           FT_Fixed* coords );
typedef void
  (*T1_Hints_SetStem3Func)( T1_Hints hints,
                            FT_UInt dimension,
                            FT_Fixed* coords );
typedef void
  (*T1_Hints_ResetFunc)( T1_Hints hints,
                         FT_UInt end_point );
typedef FT_Error
  (*T1_Hints_CloseFunc)( T1_Hints hints,
                         FT_UInt end_point );
typedef FT_Error
  (*T1_Hints_ApplyFunc)( T1_Hints hints,
                         FT_Outline* outline,
                         PSH_Globals globals,
                         FT_Render_Mode hint_mode );
typedef struct T1_Hints_FuncsRec_
  {
    T1_Hints hints;
    T1_Hints_OpenFunc open;
    T1_Hints_CloseFunc close;
    T1_Hints_SetStemFunc stem;
    T1_Hints_SetStem3Func stem3;
    T1_Hints_ResetFunc reset;
    T1_Hints_ApplyFunc apply;

  } T1_Hints_FuncsRec;
typedef struct T2_HintsRec_* T2_Hints;
typedef const struct T2_Hints_FuncsRec_* T2_Hints_Funcs;
typedef void
  (*T2_Hints_OpenFunc)( T2_Hints hints );
typedef void
  (*T2_Hints_StemsFunc)( T2_Hints hints,
                         FT_UInt dimension,
                         FT_Int count,
                         FT_Fixed* coordinates );
typedef void
  (*T2_Hints_MaskFunc)( T2_Hints hints,
                        FT_UInt end_point,
                        FT_UInt bit_count,
                        const FT_Byte* bytes );
typedef void
  (*T2_Hints_CounterFunc)( T2_Hints hints,
                           FT_UInt bit_count,
                           const FT_Byte* bytes );
typedef FT_Error
  (*T2_Hints_CloseFunc)( T2_Hints hints,
                         FT_UInt end_point );
typedef FT_Error
  (*T2_Hints_ApplyFunc)( T2_Hints hints,
                         FT_Outline* outline,
                         PSH_Globals globals,
                         FT_Render_Mode hint_mode );
typedef struct T2_Hints_FuncsRec_
  {
    T2_Hints hints;
    T2_Hints_OpenFunc open;
    T2_Hints_CloseFunc close;
    T2_Hints_StemsFunc stems;
    T2_Hints_MaskFunc hintmask;
    T2_Hints_CounterFunc counter;
    T2_Hints_ApplyFunc apply;

  } T2_Hints_FuncsRec;
typedef struct PSHinter_Interface_
  {
    PSH_Globals_Funcs (*get_globals_funcs)( FT_Module module );
    T1_Hints_Funcs (*get_t1_funcs) ( FT_Module module );
    T2_Hints_Funcs (*get_t2_funcs) ( FT_Module module );

  } PSHinter_Interface;
typedef PSHinter_Interface* PSHinter_Service;
typedef union FT_Hashkey_
  {
    FT_Int num;
    const char* str;

  } FT_Hashkey;
typedef struct FT_HashnodeRec_
  {
    FT_Hashkey key;
    size_t data;

  } FT_HashnodeRec;
typedef struct FT_HashnodeRec_ *FT_Hashnode;
typedef FT_ULong
  (*FT_Hash_LookupFunc)( FT_Hashkey* key );
typedef FT_Bool
  (*FT_Hash_CompareFunc)( FT_Hashkey* a,
                          FT_Hashkey* b );
typedef struct FT_HashRec_
  {
    FT_UInt limit;
    FT_UInt size;
    FT_UInt used;

    FT_Hash_LookupFunc lookup;
    FT_Hash_CompareFunc compare;

    FT_Hashnode* table;

  } FT_HashRec;
typedef struct FT_HashRec_ *FT_Hash;
size_t* hash_lookup( FT_Hashkey key, FT_Hash hash );   // 0x0000000140963730
// iblis: differs the library's own declaration
typedef FT_UInt32
  (*PS_Unicode_ValueFunc)( const char* glyph_name );
typedef const char*
  (*PS_Macintosh_NameFunc)( FT_UInt name_index );
typedef const char*
  (*PS_Adobe_Std_StringsFunc)( FT_UInt string_index );
typedef struct PS_UniMap_
  {
    FT_UInt32 unicode;
    FT_UInt glyph_index;

  } PS_UniMap;
typedef struct PS_UnicodesRec_* PS_Unicodes;
typedef struct PS_UnicodesRec_
  {
    FT_CMapRec cmap;
    FT_UInt num_maps;
    PS_UniMap* maps;

  } PS_UnicodesRec;
typedef const char*
  (*PS_GetGlyphNameFunc)( FT_Pointer data,
                          FT_UInt string_index );
typedef void
  (*PS_FreeGlyphNameFunc)( FT_Pointer data,
                           const char* name );
typedef FT_Error
  (*PS_Unicodes_InitFunc)( FT_Memory memory,
                           PS_Unicodes unicodes,
                           FT_UInt num_glyphs,
                           PS_GetGlyphNameFunc get_glyph_name,
                           PS_FreeGlyphNameFunc free_glyph_name,
                           FT_Pointer glyph_data );
typedef FT_UInt
  (*PS_Unicodes_CharIndexFunc)( PS_Unicodes unicodes,
                                FT_UInt32 unicode );
typedef FT_UInt32
  (*PS_Unicodes_CharNextFunc)( PS_Unicodes unicodes,
                               FT_UInt32 *unicode );
typedef struct FT_Service_PsCMapsRec_ const * FT_Service_PsCMaps ;
struct FT_Service_PsCMapsRec_
  {
    PS_Unicode_ValueFunc unicode_value;

    PS_Unicodes_InitFunc unicodes_init;
    PS_Unicodes_CharIndexFunc unicodes_char_index;
    PS_Unicodes_CharNextFunc unicodes_char_next;

    PS_Macintosh_NameFunc macintosh_name;
    PS_Adobe_Std_StringsFunc adobe_std_strings;
    const unsigned short* adobe_std_encoding;
    const unsigned short* adobe_expert_encoding;
  };
typedef struct PS_FontExtraRec_
  {
    FT_UShort fs_type;

  } PS_FontExtraRec;
typedef struct TT_Header_
  {
    FT_Fixed Table_Version;
    FT_Fixed Font_Revision;

    FT_Long CheckSum_Adjust;
    FT_Long Magic_Number;

    FT_UShort Flags;
    FT_UShort Units_Per_EM;

    FT_Long Created [2];
    FT_Long Modified[2];

    FT_Short xMin;
    FT_Short yMin;
    FT_Short xMax;
    FT_Short yMax;

    FT_UShort Mac_Style;
    FT_UShort Lowest_Rec_PPEM;

    FT_Short Font_Direction;
    FT_Short Index_To_Loc_Format;
    FT_Short Glyph_Data_Format;

  } TT_Header;
typedef struct TT_HoriHeader_
  {
    FT_Fixed Version;
    FT_Short Ascender;
    FT_Short Descender;
    FT_Short Line_Gap;

    FT_UShort advance_Width_Max;

    FT_Short min_Left_Side_Bearing;
    FT_Short min_Right_Side_Bearing;
    FT_Short xMax_Extent;
    FT_Short caret_Slope_Rise;
    FT_Short caret_Slope_Run;
    FT_Short caret_Offset;

    FT_Short Reserved[4];

    FT_Short metric_Data_Format;
    FT_UShort number_Of_HMetrics;





    void* long_metrics;
    void* short_metrics;

  } TT_HoriHeader;
typedef struct TT_VertHeader_
  {
    FT_Fixed Version;
    FT_Short Ascender;
    FT_Short Descender;
    FT_Short Line_Gap;

    FT_UShort advance_Height_Max;

    FT_Short min_Top_Side_Bearing;
    FT_Short min_Bottom_Side_Bearing;
    FT_Short yMax_Extent;
    FT_Short caret_Slope_Rise;
    FT_Short caret_Slope_Run;
    FT_Short caret_Offset;

    FT_Short Reserved[4];

    FT_Short metric_Data_Format;
    FT_UShort number_Of_VMetrics;





    void* long_metrics;
    void* short_metrics;

  } TT_VertHeader;
typedef struct TT_OS2_
  {
    FT_UShort version;
    FT_Short xAvgCharWidth;
    FT_UShort usWeightClass;
    FT_UShort usWidthClass;
    FT_UShort fsType;
    FT_Short ySubscriptXSize;
    FT_Short ySubscriptYSize;
    FT_Short ySubscriptXOffset;
    FT_Short ySubscriptYOffset;
    FT_Short ySuperscriptXSize;
    FT_Short ySuperscriptYSize;
    FT_Short ySuperscriptXOffset;
    FT_Short ySuperscriptYOffset;
    FT_Short yStrikeoutSize;
    FT_Short yStrikeoutPosition;
    FT_Short sFamilyClass;

    FT_Byte panose[10];

    FT_ULong ulUnicodeRange1;
    FT_ULong ulUnicodeRange2;
    FT_ULong ulUnicodeRange3;
    FT_ULong ulUnicodeRange4;

    FT_Char achVendID[4];

    FT_UShort fsSelection;
    FT_UShort usFirstCharIndex;
    FT_UShort usLastCharIndex;
    FT_Short sTypoAscender;
    FT_Short sTypoDescender;
    FT_Short sTypoLineGap;
    FT_UShort usWinAscent;
    FT_UShort usWinDescent;



    FT_ULong ulCodePageRange1;
    FT_ULong ulCodePageRange2;



    FT_Short sxHeight;
    FT_Short sCapHeight;
    FT_UShort usDefaultChar;
    FT_UShort usBreakChar;
    FT_UShort usMaxContext;



    FT_UShort usLowerOpticalPointSize;
    FT_UShort usUpperOpticalPointSize;

  } TT_OS2;
typedef struct TT_Postscript_
  {
    FT_Fixed FormatType;
    FT_Fixed italicAngle;
    FT_Short underlinePosition;
    FT_Short underlineThickness;
    FT_ULong isFixedPitch;
    FT_ULong minMemType42;
    FT_ULong maxMemType42;
    FT_ULong minMemType1;
    FT_ULong maxMemType1;




  } TT_Postscript;
typedef struct TT_PCLT_
  {
    FT_Fixed Version;
    FT_ULong FontNumber;
    FT_UShort Pitch;
    FT_UShort xHeight;
    FT_UShort Style;
    FT_UShort TypeFamily;
    FT_UShort CapHeight;
    FT_UShort SymbolSet;
    FT_Char TypeFace[16];
    FT_Char CharacterComplement[8];
    FT_Char FileName[6];
    FT_Char StrokeWeight;
    FT_Char WidthType;
    FT_Byte SerifStyle;
    FT_Byte Reserved;

  } TT_PCLT;
typedef struct TT_MaxProfile_
  {
    FT_Fixed version;
    FT_UShort numGlyphs;
    FT_UShort maxPoints;
    FT_UShort maxContours;
    FT_UShort maxCompositePoints;
    FT_UShort maxCompositeContours;
    FT_UShort maxZones;
    FT_UShort maxTwilightPoints;
    FT_UShort maxStorage;
    FT_UShort maxFunctionDefs;
    FT_UShort maxInstructionDefs;
    FT_UShort maxStackElements;
    FT_UShort maxSizeOfInstructions;
    FT_UShort maxComponentElements;
    FT_UShort maxComponentDepth;

  } TT_MaxProfile;
typedef struct FT_Var_Axis_
  {
    FT_String* name;

    FT_Fixed minimum;
    FT_Fixed def;
    FT_Fixed maximum;

    FT_ULong tag;
    FT_UInt strid;

  } FT_Var_Axis;
typedef struct FT_Var_Named_Style_
  {
    FT_Fixed* coords;
    FT_UInt strid;
    FT_UInt psid;

  } FT_Var_Named_Style;
typedef struct FT_MM_Var_
  {
    FT_UInt num_axis;
    FT_UInt num_designs;
    FT_UInt num_namedstyles;
    FT_Var_Axis* axis;
    FT_Var_Named_Style* namedstyle;

  } FT_MM_Var;
typedef struct TTC_HeaderRec_
  {
    FT_ULong tag;
    FT_Fixed version;
    FT_Long count;
    FT_ULong* offsets;

  } TTC_HeaderRec;
typedef struct TT_TableRec_
  {
    FT_ULong Tag;
    FT_ULong CheckSum;
    FT_ULong Offset;
    FT_ULong Length;

  } TT_TableRec, *TT_Table;
typedef struct TT_NameRec_
  {
    FT_UShort platformID;
    FT_UShort encodingID;
    FT_UShort languageID;
    FT_UShort nameID;
    FT_UShort stringLength;
    FT_ULong stringOffset;




    FT_Byte* string;

  } TT_NameRec, *TT_Name;
typedef struct TT_LangTagRec_
  {
    FT_UShort stringLength;
    FT_ULong stringOffset;




    FT_Byte* string;

  } TT_LangTagRec, *TT_LangTag;
typedef struct TT_NameTableRec_
  {
    FT_UShort format;
    FT_UInt numNameRecords;
    FT_UInt storageOffset;
    TT_NameRec* names;
    FT_UInt numLangTagRecords;
    TT_LangTagRec* langTags;
    FT_Stream stream;

  } TT_NameTableRec, *TT_NameTable;
typedef struct TT_GaspRangeRec_
  {
    FT_UShort maxPPEM;
    FT_UShort gaspFlag;

  } TT_GaspRangeRec, *TT_GaspRange;
typedef struct TT_Gasp_
  {
    FT_UShort version;
    FT_UShort numRanges;
    TT_GaspRange gaspRanges;

  } TT_GaspRec;
typedef struct TT_SBit_LineMetricsRec_
  {
    FT_Char ascender;
    FT_Char descender;
    FT_Byte max_width;
    FT_Char caret_slope_numerator;
    FT_Char caret_slope_denominator;
    FT_Char caret_offset;
    FT_Char min_origin_SB;
    FT_Char min_advance_SB;
    FT_Char max_before_BL;
    FT_Char min_after_BL;
    FT_Char pads[2];

  } TT_SBit_LineMetricsRec, *TT_SBit_LineMetrics;
typedef struct TT_SBit_ScaleRec_
  {
    TT_SBit_LineMetricsRec hori;
    TT_SBit_LineMetricsRec vert;

    FT_Byte x_ppem;
    FT_Byte y_ppem;

    FT_Byte x_ppem_substitute;
    FT_Byte y_ppem_substitute;

  } TT_SBit_ScaleRec, *TT_SBit_Scale;
typedef struct TT_Post_20Rec_
  {
    FT_UShort num_glyphs;
    FT_UShort num_names;
    FT_UShort* glyph_indices;
    FT_Char** glyph_names;

  } TT_Post_20Rec, *TT_Post_20;
typedef struct TT_Post_25_
  {
    FT_UShort num_glyphs;
    FT_Char* offsets;

  } TT_Post_25Rec, *TT_Post_25;
typedef struct TT_Post_NamesRec_
  {
    FT_Bool loaded;

    union
    {
      TT_Post_20Rec format_20;
      TT_Post_25Rec format_25;

    } names;

  } TT_Post_NamesRec, *TT_Post_Names;
typedef struct GX_BlendRec_ *GX_Blend;
typedef struct TT_BDFRec_
  {
    FT_Byte* table;
    FT_Byte* table_end;
    FT_Byte* strings;
    FT_ULong strings_size;
    FT_UInt num_strikes;
    FT_Bool loaded;

  } TT_BDFRec, *TT_BDF;
typedef struct TT_FaceRec_* TT_Face;
typedef FT_Error
  (*TT_Interpreter)( void* exec_context );
typedef struct TT_LoaderRec_* TT_Loader;
typedef FT_Error
  (*TT_Loader_GotoTableFunc)( TT_Face face,
                              FT_ULong tag,
                              FT_Stream stream,
                              FT_ULong* length );
typedef FT_Error
  (*TT_Loader_StartGlyphFunc)( TT_Loader loader,
                               FT_UInt glyph_index,
                               FT_ULong offset,
                               FT_UInt byte_count );
typedef FT_Error
  (*TT_Loader_ReadGlyphFunc)( TT_Loader loader );
typedef void
  (*TT_Loader_EndGlyphFunc)( TT_Loader loader );
typedef enum TT_SbitTableType_
  {
    TT_SBIT_TABLE_TYPE_NONE = 0,
    TT_SBIT_TABLE_TYPE_EBLC,

    TT_SBIT_TABLE_TYPE_CBLC,
    TT_SBIT_TABLE_TYPE_SBIX,


    TT_SBIT_TABLE_TYPE_MAX

  } TT_SbitTableType;
typedef struct TT_FaceRec_
  {
    FT_FaceRec root;

    TTC_HeaderRec ttc_header;

    FT_ULong format_tag;
    FT_UShort num_tables;
    TT_Table dir_tables;

    TT_Header header;
    TT_HoriHeader horizontal;

    TT_MaxProfile max_profile;

    FT_Bool vertical_info;
    TT_VertHeader vertical;

    FT_UShort num_names;
    TT_NameTableRec name_table;

    TT_OS2 os2;
    TT_Postscript postscript;

    FT_Byte* cmap_table;
    FT_ULong cmap_size;

    TT_Loader_GotoTableFunc goto_table;

    TT_Loader_StartGlyphFunc access_glyph_frame;
    TT_Loader_EndGlyphFunc forget_glyph_frame;
    TT_Loader_ReadGlyphFunc read_glyph_header;
    TT_Loader_ReadGlyphFunc read_simple_glyph;
    TT_Loader_ReadGlyphFunc read_composite_glyph;



    void* sfnt;



    void* psnames;




    void* mm;



    void* var;



    void* psaux;
    TT_GaspRec gasp;


    TT_PCLT pclt;


    FT_ULong num_sbit_scales;
    TT_SBit_Scale sbit_scales;


    TT_Post_NamesRec postscript_names;
    FT_ULong font_program_size;
    FT_Byte* font_program;


    FT_ULong cvt_program_size;
    FT_Byte* cvt_program;


    FT_ULong cvt_size;
    FT_Short* cvt;



    TT_Interpreter interpreter;
    FT_Generic extra;

    const char* postscript_name;

    FT_ULong glyf_len;
    FT_ULong glyf_offset;

    FT_Bool is_cff2;


    FT_Bool doblend;
    GX_Blend blend;

    FT_UInt32 variation_support;

    const char* var_postscript_prefix;
    FT_UInt var_postscript_prefix_len;





    FT_ULong horz_metrics_size;
    FT_ULong vert_metrics_size;

    FT_ULong num_locations;
    FT_Byte* glyph_locations;

    FT_Byte* hdmx_table;
    FT_ULong hdmx_table_size;
    FT_UInt hdmx_record_count;
    FT_ULong hdmx_record_size;
    FT_Byte* hdmx_record_sizes;

    FT_Byte* sbit_table;
    FT_ULong sbit_table_size;
    TT_SbitTableType sbit_table_type;
    FT_UInt sbit_num_strikes;
    FT_UInt* sbit_strike_map;

    FT_Byte* kern_table;
    FT_ULong kern_table_size;
    FT_UInt num_kern_tables;
    FT_UInt32 kern_avail_bits;
    FT_UInt32 kern_order_bits;


    TT_BDFRec bdf;



    FT_ULong horz_metrics_offset;
    FT_ULong vert_metrics_offset;
    FT_ULong ebdt_start;
    FT_ULong ebdt_size;


  } TT_FaceRec;
typedef struct TT_GlyphZoneRec_
  {
    FT_Memory memory;
    FT_UShort max_points;
    FT_Short max_contours;
    FT_UShort n_points;
    FT_Short n_contours;

    FT_Vector* org;
    FT_Vector* cur;
    FT_Vector* orus;

    FT_Byte* tags;
    FT_UShort* contours;

    FT_UShort first_point;

  } TT_GlyphZoneRec, *TT_GlyphZone;
typedef struct TT_ExecContextRec_* TT_ExecContext;
typedef struct TT_SizeRec_* TT_Size;
typedef struct TT_LoaderRec_
  {
    TT_Face face;
    TT_Size size;
    FT_GlyphSlot glyph;
    FT_GlyphLoader gloader;

    FT_ULong load_flags;
    FT_UInt glyph_index;

    FT_Stream stream;
    FT_Int byte_len;

    FT_Short n_contours;
    FT_BBox bbox;
    FT_Int left_bearing;
    FT_Int advance;
    FT_Int linear;
    FT_Bool linear_def;
    FT_Vector pp1;
    FT_Vector pp2;


    TT_GlyphZoneRec base;
    TT_GlyphZoneRec zone;

    TT_ExecContext exec;
    FT_Byte* instructions;
    FT_ULong ins_pos;


    void* other;


    FT_Int top_bearing;
    FT_Int vadvance;
    FT_Vector pp3;
    FT_Vector pp4;


    FT_Byte* cursor;
    FT_Byte* limit;


    FT_ListRec composites;

  } TT_LoaderRec;
typedef struct CFF_IndexRec_
  {
    FT_Stream stream;
    FT_ULong start;
    FT_UInt hdr_size;
    FT_UInt count;
    FT_Byte off_size;
    FT_ULong data_offset;
    FT_ULong data_size;

    FT_ULong* offsets;
    FT_Byte* bytes;

  } CFF_IndexRec, *CFF_Index;
typedef struct CFF_EncodingRec_
  {
    FT_UInt format;
    FT_ULong offset;

    FT_UInt count;
    FT_UShort sids [256];
    FT_UShort codes[256];

  } CFF_EncodingRec, *CFF_Encoding;
typedef struct CFF_CharsetRec_
  {

    FT_UInt format;
    FT_ULong offset;

    FT_UShort* sids;
    FT_UShort* cids;

    FT_UInt max_cid;
    FT_UInt num_glyphs;

  } CFF_CharsetRec, *CFF_Charset;
typedef struct CFF_VarData_
  {





    FT_UInt regionIdxCount;
    FT_UInt* regionIndices;

  } CFF_VarData;
typedef struct CFF_AxisCoords_
  {
    FT_Fixed startCoord;
    FT_Fixed peakCoord;
    FT_Fixed endCoord;

  } CFF_AxisCoords;
typedef struct CFF_VarRegion_
  {
    CFF_AxisCoords* axisList;

  } CFF_VarRegion;
typedef struct CFF_VStoreRec_
  {
    FT_UInt dataCount;
    CFF_VarData* varData;

    FT_UShort axisCount;
    FT_UInt regionCount;
    CFF_VarRegion* varRegionList;

  } CFF_VStoreRec, *CFF_VStore;
typedef struct CFF_FontRec_* CFF_Font;
typedef struct CFF_BlendRec_
  {
    FT_Bool builtBV;
    FT_Bool usedBV;
    CFF_Font font;
    FT_UInt lastVsindex;
    FT_UInt lenNDV;
    FT_Fixed* lastNDV;
    FT_UInt lenBV;
    FT_Int32* BV;

  } CFF_BlendRec, *CFF_Blend;
typedef struct CFF_FontRecDictRec_
  {
    FT_UInt version;
    FT_UInt notice;
    FT_UInt copyright;
    FT_UInt full_name;
    FT_UInt family_name;
    FT_UInt weight;
    FT_Bool is_fixed_pitch;
    FT_Fixed italic_angle;
    FT_Fixed underline_position;
    FT_Fixed underline_thickness;
    FT_Int paint_type;
    FT_Int charstring_type;
    FT_Matrix font_matrix;
    FT_Bool has_font_matrix;
    FT_ULong units_per_em;
    FT_Vector font_offset;
    FT_ULong unique_id;
    FT_BBox font_bbox;
    FT_Pos stroke_width;
    FT_ULong charset_offset;
    FT_ULong encoding_offset;
    FT_ULong charstrings_offset;
    FT_ULong private_offset;
    FT_ULong private_size;
    FT_Long synthetic_base;
    FT_UInt embedded_postscript;


    FT_UInt cid_registry;
    FT_UInt cid_ordering;
    FT_Long cid_supplement;

    FT_Long cid_font_version;
    FT_Long cid_font_revision;
    FT_Long cid_font_type;
    FT_ULong cid_count;
    FT_ULong cid_uid_base;
    FT_ULong cid_fd_array_offset;
    FT_ULong cid_fd_select_offset;
    FT_UInt cid_font_name;




    FT_UShort num_designs;
    FT_UShort num_axes;


    FT_ULong vstore_offset;
    FT_UInt maxstack;

  } CFF_FontRecDictRec, *CFF_FontRecDict;
typedef struct CFF_SubFontRec_* CFF_SubFont;
typedef struct CFF_PrivateRec_
  {
    FT_Byte num_blue_values;
    FT_Byte num_other_blues;
    FT_Byte num_family_blues;
    FT_Byte num_family_other_blues;

    FT_Pos blue_values[14];
    FT_Pos other_blues[10];
    FT_Pos family_blues[14];
    FT_Pos family_other_blues[10];

    FT_Fixed blue_scale;
    FT_Pos blue_shift;
    FT_Pos blue_fuzz;
    FT_Pos standard_width;
    FT_Pos standard_height;

    FT_Byte num_snap_widths;
    FT_Byte num_snap_heights;
    FT_Pos snap_widths[13];
    FT_Pos snap_heights[13];
    FT_Bool force_bold;
    FT_Fixed force_bold_threshold;
    FT_Int lenIV;
    FT_Int language_group;
    FT_Fixed expansion_factor;
    FT_Long initial_random_seed;
    FT_ULong local_subrs_offset;
    FT_Pos default_width;
    FT_Pos nominal_width;


    FT_UInt vsindex;
    CFF_SubFont subfont;

  } CFF_PrivateRec, *CFF_Private;
typedef struct CFF_FDSelectRec_
  {
    FT_Byte format;
    FT_UInt range_count;


    FT_Byte* data;
    FT_UInt data_size;


    FT_UInt cache_first;
    FT_UInt cache_count;
    FT_Byte cache_fd;

  } CFF_FDSelectRec, *CFF_FDSelect;
typedef struct CFF_SubFontRec_
  {
    CFF_FontRecDictRec font_dict;
    CFF_PrivateRec private_dict;


    CFF_BlendRec blend;
    FT_UInt lenNDV;
    FT_Fixed* NDV;
    FT_Byte* blend_stack;
    FT_Byte* blend_top;
    FT_UInt blend_used;
    FT_UInt blend_alloc;

    CFF_IndexRec local_subrs_index;
    FT_Byte** local_subrs;


    FT_UInt32 random;

  } CFF_SubFontRec;
typedef struct CFF_FontRec_
  {
    FT_Library library;
    FT_Stream stream;
    FT_Memory memory;
    FT_ULong base_offset;
    FT_UInt num_faces;
    FT_UInt num_glyphs;

    FT_Byte version_major;
    FT_Byte version_minor;
    FT_Byte header_size;

    FT_UInt top_dict_length;

    FT_Bool cff2;

    CFF_IndexRec name_index;
    CFF_IndexRec top_dict_index;
    CFF_IndexRec global_subrs_index;

    CFF_EncodingRec encoding;
    CFF_CharsetRec charset;

    CFF_IndexRec charstrings_index;
    CFF_IndexRec font_dict_index;
    CFF_IndexRec private_index;
    CFF_IndexRec local_subrs_index;

    FT_String* font_name;


    FT_Byte** global_subrs;


    FT_UInt num_strings;
    FT_Byte** strings;
    FT_Byte* string_pool;
    FT_ULong string_pool_size;

    CFF_SubFontRec top_font;
    FT_UInt num_subfonts;
    CFF_SubFont subfonts[256];

    CFF_FDSelectRec fd_select;


    PSHinter_Service pshinter;


    FT_Service_PsCMaps psnames;


    const void* cffload;


    PS_FontInfoRec* font_info;


    FT_String* registry;
    FT_String* ordering;


    FT_Generic cf2_instance;


    CFF_VStoreRec vstore;


    PS_FontExtraRec* font_extra;

  } CFF_FontRec;
typedef struct CFF_SizeRec_
  {
    FT_SizeRec root;
    FT_ULong strike_index;

  } CFF_SizeRec, *CFF_Size;
typedef struct CFF_GlyphSlotRec_
  {
    FT_GlyphSlotRec root;

    FT_Bool hint;
    FT_Bool scaled;

    FT_Fixed x_scale;
    FT_Fixed y_scale;

  } CFF_GlyphSlotRec, *CFF_GlyphSlot;
typedef void
  (*T1_Field_ParseFunc)( FT_Face face,
                         FT_Pointer parser );
typedef struct PS_Builder_ PS_Builder;
typedef struct PS_Builder_FuncsRec_
  {
    void
    (*init)( PS_Builder* ps_builder,
             void* builder,
             FT_Bool is_t1 );

    void
    (*done)( PS_Builder* builder );

  } PS_Builder_FuncsRec;
struct PS_Builder_
  {
    FT_Memory memory;
    FT_Face face;
    CFF_GlyphSlot glyph;
    FT_GlyphLoader loader;
    FT_Outline* base;
    FT_Outline* current;

    FT_Pos* pos_x;
    FT_Pos* pos_y;

    FT_Vector* left_bearing;
    FT_Vector* advance;

    FT_BBox* bbox;
    FT_Bool path_begun;
    FT_Bool load_points;
    FT_Bool no_recurse;

    FT_Bool metrics_only;
    FT_Bool is_t1;

    PS_Builder_FuncsRec funcs;

  };
typedef struct PS_Decoder_Zone_
  {
    FT_Byte* base;
    FT_Byte* limit;
    FT_Byte* cursor;

  } PS_Decoder_Zone;
typedef FT_Error
  (*CFF_Decoder_Get_Glyph_Callback)( TT_Face face,
                                     FT_UInt glyph_index,
                                     FT_Byte** pointer,
                                     FT_ULong* length );
typedef void
  (*CFF_Decoder_Free_Glyph_Callback)( TT_Face face,
                                      FT_Byte** pointer,
                                      FT_ULong length );
typedef struct PS_Decoder_
  {
    PS_Builder builder;

    FT_Fixed stack[48 + 1];
    FT_Fixed* top;

    PS_Decoder_Zone zones[16 + 1];
    PS_Decoder_Zone* zone;

    FT_Int flex_state;
    FT_Int num_flex_vectors;
    FT_Vector flex_vectors[7];

    CFF_Font cff;
    CFF_SubFont current_subfont;
    FT_Generic* cf2_instance;

    FT_Pos* glyph_width;
    FT_Bool width_only;
    FT_Int num_hints;

    FT_UInt num_locals;
    FT_UInt num_globals;

    FT_Int locals_bias;
    FT_Int globals_bias;

    FT_Byte** locals;
    FT_Byte** globals;

    FT_Byte** glyph_names;
    FT_UInt num_glyphs;

    FT_Render_Mode hint_mode;

    FT_Bool seac;

    CFF_Decoder_Get_Glyph_Callback get_glyph_callback;
    CFF_Decoder_Free_Glyph_Callback free_glyph_callback;


    FT_Service_PsCMaps psnames;

    FT_Int lenIV;
    FT_UInt* locals_len;
    FT_Hash locals_hash;

    FT_Matrix font_matrix;
    FT_Vector font_offset;

    PS_Blend blend;

    FT_Long* buildchar;
    FT_UInt len_buildchar;

  } PS_Decoder;
typedef struct T1_BuilderRec_* T1_Builder;
typedef FT_Error
  (*T1_Builder_Check_Points_Func)( T1_Builder builder,
                                   FT_Int count );
typedef void
  (*T1_Builder_Add_Point_Func)( T1_Builder builder,
                                FT_Pos x,
                                FT_Pos y,
                                FT_Byte flag );
typedef FT_Error
  (*T1_Builder_Add_Point1_Func)( T1_Builder builder,
                                 FT_Pos x,
                                 FT_Pos y );
typedef FT_Error
  (*T1_Builder_Add_Contour_Func)( T1_Builder builder );
typedef FT_Error
  (*T1_Builder_Start_Point_Func)( T1_Builder builder,
                                  FT_Pos x,
                                  FT_Pos y );
typedef void
  (*T1_Builder_Close_Contour_Func)( T1_Builder builder );
typedef struct T1_Builder_FuncsRec_
  {
    void
    (*init)( T1_Builder builder,
             FT_Face face,
             FT_Size size,
             FT_GlyphSlot slot,
             FT_Bool hinting );

    void
    (*done)( T1_Builder builder );

    T1_Builder_Check_Points_Func check_points;
    T1_Builder_Add_Point_Func add_point;
    T1_Builder_Add_Point1_Func add_point1;
    T1_Builder_Add_Contour_Func add_contour;
    T1_Builder_Start_Point_Func start_point;
    T1_Builder_Close_Contour_Func close_contour;

  } T1_Builder_FuncsRec;
typedef enum T1_ParseState_
  {
    T1_Parse_Start,
    T1_Parse_Have_Width,
    T1_Parse_Have_Moveto,
    T1_Parse_Have_Path

  } T1_ParseState;
typedef struct T1_BuilderRec_
  {
    FT_Memory memory;
    FT_Face face;
    FT_GlyphSlot glyph;
    FT_GlyphLoader loader;
    FT_Outline* base;
    FT_Outline* current;

    FT_Pos pos_x;
    FT_Pos pos_y;

    FT_Vector left_bearing;
    FT_Vector advance;

    FT_BBox bbox;
    T1_ParseState parse_state;
    FT_Bool load_points;
    FT_Bool no_recurse;

    FT_Bool metrics_only;

    void* hints_funcs;
    void* hints_globals;

    T1_Builder_FuncsRec funcs;

  } T1_BuilderRec;
typedef struct T1_Decoder_ZoneRec_
  {
    FT_Byte* cursor;
    FT_Byte* base;
    FT_Byte* limit;

  } T1_Decoder_ZoneRec, *T1_Decoder_Zone;
typedef struct T1_DecoderRec_* T1_Decoder;
typedef FT_Error
  (*T1_Decoder_Callback)( T1_Decoder decoder,
                          FT_UInt glyph_index );
typedef struct T1_Decoder_FuncsRec_
  {
    FT_Error
    (*init)( T1_Decoder decoder,
             FT_Face face,
             FT_Size size,
             FT_GlyphSlot slot,
             FT_Byte** glyph_names,
             PS_Blend blend,
             FT_Bool hinting,
             FT_Render_Mode hint_mode,
             T1_Decoder_Callback callback );

    void
    (*done)( T1_Decoder decoder );







    FT_Error
    (*parse_metrics)( T1_Decoder decoder,
                      FT_Byte* base,
                      FT_UInt len );


    FT_Error
    (*parse_charstrings)( PS_Decoder* decoder,
                          FT_Byte* charstring_base,
                          FT_ULong charstring_len );


  } T1_Decoder_FuncsRec;
typedef struct T1_DecoderRec_
  {
    T1_BuilderRec builder;

    FT_Long stack[256];
    FT_Long* top;

    T1_Decoder_ZoneRec zones[16 + 1];
    T1_Decoder_Zone zone;

    FT_Service_PsCMaps psnames;
    FT_UInt num_glyphs;
    FT_Byte** glyph_names;

    FT_Int lenIV;
    FT_Int num_subrs;
    FT_Byte** subrs;
    FT_UInt* subrs_len;
    FT_Hash subrs_hash;

    FT_Matrix font_matrix;
    FT_Vector font_offset;

    FT_Int flex_state;
    FT_Int num_flex_vectors;
    FT_Vector flex_vectors[7];

    PS_Blend blend;

    FT_Render_Mode hint_mode;

    T1_Decoder_Callback parse_callback;
    T1_Decoder_FuncsRec funcs;

    FT_Long* buildchar;
    FT_UInt len_buildchar;

    FT_Bool seac;

    FT_Generic cf2_instance;

  } T1_DecoderRec;
typedef struct CFF_Builder_ CFF_Builder;
typedef FT_Error
  (*CFF_Builder_Check_Points_Func)( CFF_Builder* builder,
                                    FT_Int count );
typedef void
  (*CFF_Builder_Add_Point_Func)( CFF_Builder* builder,
                                 FT_Pos x,
                                 FT_Pos y,
                                 FT_Byte flag );
typedef FT_Error
  (*CFF_Builder_Add_Point1_Func)( CFF_Builder* builder,
                                  FT_Pos x,
                                  FT_Pos y );
typedef FT_Error
  (*CFF_Builder_Start_Point_Func)( CFF_Builder* builder,
                                   FT_Pos x,
                                   FT_Pos y );
typedef void
  (*CFF_Builder_Close_Contour_Func)( CFF_Builder* builder );
typedef FT_Error
  (*CFF_Builder_Add_Contour_Func)( CFF_Builder* builder );
typedef struct CFF_Builder_FuncsRec_
  {
    void
    (*init)( CFF_Builder* builder,
             TT_Face face,
             CFF_Size size,
             CFF_GlyphSlot glyph,
             FT_Bool hinting );

    void
    (*done)( CFF_Builder* builder );

    CFF_Builder_Check_Points_Func check_points;
    CFF_Builder_Add_Point_Func add_point;
    CFF_Builder_Add_Point1_Func add_point1;
    CFF_Builder_Add_Contour_Func add_contour;
    CFF_Builder_Start_Point_Func start_point;
    CFF_Builder_Close_Contour_Func close_contour;

  } CFF_Builder_FuncsRec;
struct CFF_Builder_
  {
    FT_Memory memory;
    TT_Face face;
    CFF_GlyphSlot glyph;
    FT_GlyphLoader loader;
    FT_Outline* base;
    FT_Outline* current;

    FT_Pos pos_x;
    FT_Pos pos_y;

    FT_Vector left_bearing;
    FT_Vector advance;

    FT_BBox bbox;

    FT_Bool path_begun;
    FT_Bool load_points;
    FT_Bool no_recurse;

    FT_Bool metrics_only;

    void* hints_funcs;
    void* hints_globals;

    CFF_Builder_FuncsRec funcs;
  };
FT_Int t1_lookup_glyph_by_stdcharcode_ps( PS_Decoder* decoder, FT_Int charcode );   // 0x0000000140981A20
// iblis: differs the library's own declaration
typedef FT_Int32 CF2_F16Dot16;
enum {

  CF2_Err_Invalid_Glyph_Format = 0x12 + 0,




  CF2_Err_Out_Of_Memory = 0x40 + 0,



  CF2_Err_Max };
typedef FT_Int32 CF2_Frac;
typedef enum CF2_NumberType_
  {
    CF2_NumberFixed,
    CF2_NumberFrac,
    CF2_NumberInt

  } CF2_NumberType;
typedef struct CF2_ArrStackRec_
  {
    FT_Memory memory;
    FT_Error* error;

    size_t sizeItem;
    size_t allocated;
    size_t chunk;
    size_t count;
    size_t totalSize;

    void* ptr;

  } CF2_ArrStackRec, *CF2_ArrStack;
void cf2_arrstack_push( CF2_ArrStack arrstack, const void* ptr );   // 0x0000000143241680
// iblis: differs the library's own declaration
typedef struct CF2_BufferRec_
  {
    FT_Error* error;
    const FT_Byte* start;
    const FT_Byte* end;
    const FT_Byte* ptr;

  } CF2_BufferRec, *CF2_Buffer;
typedef FT_Fast CF2_RenderingFlags;
typedef struct CF2_Matrix_
  {
    CF2_F16Dot16 a;
    CF2_F16Dot16 b;
    CF2_F16Dot16 c;
    CF2_F16Dot16 d;
    CF2_F16Dot16 tx;
    CF2_F16Dot16 ty;

  } CF2_Matrix;
typedef struct CF2_FontRec_ CF2_FontRec, *CF2_Font;
typedef struct CF2_HintRec_ CF2_HintRec, *CF2_Hint;
typedef struct CF2_CallbackParamsRec_
  {
    FT_Vector pt0;
    FT_Vector pt1;
    FT_Vector pt2;
    FT_Vector pt3;

    FT_Fast op;

  } CF2_CallbackParamsRec, *CF2_CallbackParams;
typedef struct CF2_OutlineCallbacksRec_ CF2_OutlineCallbacksRec,
                                           *CF2_OutlineCallbacks;
typedef void
  (*CF2_Callback_Type)( CF2_OutlineCallbacks callbacks,
                        const CF2_CallbackParams params );
struct CF2_OutlineCallbacksRec_
  {
    CF2_Callback_Type moveTo;
    CF2_Callback_Type lineTo;
    CF2_Callback_Type quadTo;
    CF2_Callback_Type cubeTo;

    FT_Fast windingMomentum;

    FT_Memory memory;
    FT_Error* error;
  };
FT_Error cf2_getSeacComponent( PS_Decoder* decoder, FT_Fast code, CF2_Buffer buf );   // 0x0000000140983EC0
// iblis: differs the library's own declaration
typedef struct CF2_OutlineRec_
  {
    CF2_OutlineCallbacksRec root;
    PS_Decoder* decoder;

  } CF2_OutlineRec, *CF2_Outline;
typedef FT_UShort
  (*FT_Get_Standard_Encoding_Func)( FT_UInt charcode );
typedef FT_Error
  (*FT_Load_Private_Dict_Func)( CFF_Font font,
                                CFF_SubFont subfont,
                                FT_UInt lenNDV,
                                FT_Fixed* NDV );
typedef FT_Byte
  (*FT_FD_Select_Get_Func)( CFF_FDSelect fdselect,
                            FT_UInt glyph_index );
typedef FT_Bool
  (*FT_Blend_Check_Vector_Func)( CFF_Blend blend,
                                 FT_UInt vsindex,
                                 FT_UInt lenNDV,
                                 FT_Fixed* NDV );
typedef FT_Error
  (*FT_Blend_Build_Vector_Func)( CFF_Blend blend,
                                 FT_UInt vsindex,
                                 FT_UInt lenNDV,
                                 FT_Fixed* NDV );
typedef struct FT_Service_CFFLoadRec_ const * FT_Service_CFFLoad ;
struct FT_Service_CFFLoadRec_
  {
    FT_Get_Standard_Encoding_Func get_standard_encoding;
    FT_Load_Private_Dict_Func load_private_dict;
    FT_FD_Select_Get_Func fd_select_get;
    FT_Blend_Check_Vector_Func blend_check_vector;
    FT_Blend_Build_Vector_Func blend_build_vector;
  };
struct CF2_HintRec_
  {
    FT_UFast flags;
    size_t index;

    CF2_F16Dot16 csCoord;
    CF2_F16Dot16 dsCoord;
    CF2_F16Dot16 scale;
  };
typedef struct CF2_BlueRec_
  {
    CF2_F16Dot16 csBottomEdge;
    CF2_F16Dot16 csTopEdge;
    CF2_F16Dot16 csFlatEdge;
    CF2_F16Dot16 dsFlatEdge;

    FT_Bool bottomZone;

  } CF2_BlueRec;
enum
  {
    CF2_MAX_BLUES = 7,
    CF2_MAX_OTHERBLUES = 5
  };
typedef struct CF2_BluesRec_
  {
    CF2_F16Dot16 scale;
    FT_UFast count;
    FT_Bool suppressOvershoot;
    FT_Bool doEmBoxHints;

    CF2_F16Dot16 blueScale;
    CF2_F16Dot16 blueShift;
    CF2_F16Dot16 blueFuzz;

    CF2_F16Dot16 boost;

    CF2_HintRec emBoxTopEdge;
    CF2_HintRec emBoxBottomEdge;

    CF2_BlueRec zone[CF2_MAX_BLUES + CF2_MAX_OTHERBLUES];

  } CF2_BluesRec, *CF2_Blues;
enum
  {
    CF2_MAX_HINTS = 96
  };
typedef struct CF2_HintMaskRec_
  {
    FT_Error* error;

    FT_Bool isValid;
    FT_Bool isNew;

    size_t bitCount;
    size_t byteCount;

    FT_Byte mask[( CF2_MAX_HINTS + 7 ) / 8];

  } CF2_HintMaskRec, *CF2_HintMask;
typedef struct CF2_StemHintRec_
  {
    FT_Bool used;

    CF2_F16Dot16 min;
    CF2_F16Dot16 max;

    CF2_F16Dot16 minDS;
    CF2_F16Dot16 maxDS;

  } CF2_StemHintRec, *CF2_StemHint;
enum
  {
    CF2_MAX_HINT_EDGES = CF2_MAX_HINTS * 2
  };
typedef struct CF2_HintMapRec_
  {
    CF2_Font font;


    struct CF2_HintMapRec_* initialHintMap;


    CF2_ArrStack hintMoves;

    FT_Bool isValid;
    FT_Bool hinted;

    CF2_F16Dot16 scale;
    FT_UFast count;


    FT_UFast lastIndex;

    CF2_HintRec edge[CF2_MAX_HINT_EDGES];

  } CF2_HintMapRec, *CF2_HintMap;
// noalias (non-original): link-time code generation knew that it keeps no pointer to the locals it gets
__declspec(noalias) void cf2_hintmap_build( CF2_HintMap hintmap, CF2_ArrStack hStemHintArray, CF2_ArrStack vStemHintArray, CF2_HintMask hintMask, CF2_F16Dot16 hintOrigin, FT_Bool initialMap );   // 0x00000001409845F0
// iblis: differs this is the library's own prototype
typedef struct CF2_GlyphPathRec_
  {


    CF2_Font font;
    CF2_OutlineCallbacks callbacks;


    CF2_HintMapRec hintMap;
    CF2_HintMapRec firstHintMap;
    CF2_HintMapRec initialHintMap;

    CF2_ArrStackRec hintMoves;

    CF2_F16Dot16 scaleX;
    CF2_F16Dot16 scaleC;
    CF2_F16Dot16 scaleY;

    FT_Vector fractionalTranslation;





    FT_Bool pathIsOpen;
    FT_Bool pathIsClosing;
    FT_Bool darken;
    FT_Bool moveIsPending;


    CF2_ArrStack hStemHintArray;
    CF2_ArrStack vStemHintArray;
    CF2_HintMask hintMask;
    CF2_F16Dot16 hintOriginY;
    const CF2_BluesRec* blues;

    CF2_F16Dot16 xOffset;
    CF2_F16Dot16 yOffset;


    CF2_F16Dot16 miterLimit;

    CF2_F16Dot16 snapThreshold;

    FT_Vector offsetStart0;
    FT_Vector offsetStart1;


    FT_Vector currentCS;

    FT_Vector currentDS;

    FT_Vector start;


    FT_Bool elemIsQueued;
    FT_Fast prevElemOp;

    FT_Vector prevElemP0;
    FT_Vector prevElemP1;
    FT_Vector prevElemP2;
    FT_Vector prevElemP3;

  } CF2_GlyphPathRec, *CF2_GlyphPath;
void cf2_glyphpath_lineTo( CF2_GlyphPath glyphpath, CF2_F16Dot16 x, CF2_F16Dot16 y );   // 0x0000000140985700
// iblis: differs the library's own declaration
void cf2_glyphpath_curveTo( CF2_GlyphPath glyphpath, CF2_F16Dot16 x1, CF2_F16Dot16 y1, CF2_F16Dot16 x2, CF2_F16Dot16 y2, CF2_F16Dot16 x3, CF2_F16Dot16 y3 );   // 0x00000001409858B0
// iblis: differs the library's own declaration
void cf2_glyphpath_closeOpenPath( CF2_GlyphPath glyphpath );   // 0x0000000140985AC0
// iblis: differs the library's own declaration
struct CF2_FontRec_
  {
    FT_Memory memory;
    FT_Error error;

    FT_Bool isT1;
    FT_Bool isCFF2;
    CF2_RenderingFlags renderingFlags;





    CF2_Matrix currentTransform;
    CF2_Matrix innerTransform;
    CF2_Matrix outerTransform;
    CF2_F16Dot16 ppem;


    CFF_BlendRec blend;
    FT_UFast vsindex;
    FT_UFast lenNDV;
    FT_Fixed* NDV;

    FT_Fast unitsPerEm;

    CF2_F16Dot16 syntheticEmboldeningAmountX;
    CF2_F16Dot16 syntheticEmboldeningAmountY;


    CF2_OutlineRec outline;
    PS_Decoder* decoder;
    CFF_SubFont lastSubfont;



    FT_Bool hinted;
    FT_Bool darkened;

    FT_Bool stemDarkened;

    FT_Int darkenParams[8];


    CF2_F16Dot16 stdVW;
    CF2_F16Dot16 stdHW;
    CF2_F16Dot16 darkenX;
    CF2_F16Dot16 darkenY;

    FT_Bool reverseWinding;


    CF2_BluesRec blues;

    FT_Service_CFFLoad cffload;
  };
void
  sub_0000000140986360( CF2_Font font,
                          CF2_Buffer charstring,
                          CF2_OutlineCallbacks callbacks,
                          const FT_Vector* translation,
                          FT_Bool doingSeac,
                          CF2_F16Dot16 curX,
                          CF2_F16Dot16 curY,
                          CF2_F16Dot16* width );
typedef FT_Error
  (*FT_Get_MM_Var_Func)( FT_Face face,
                         FT_MM_Var* *master );
typedef FT_Error
  (*FT_Set_MM_Design_Func)( FT_Face face,
                            FT_UInt num_coords,
                            FT_Long* coords );
typedef FT_Error
  (*FT_Set_Var_Design_Func)( FT_Face face,
                             FT_UInt num_coords,
                             FT_Fixed* coords );
typedef FT_Error
  (*FT_Set_MM_Blend_Func)( FT_Face face,
                           FT_UInt num_coords,
                           FT_Long* coords );
typedef FT_Error
  (*FT_Get_Var_Design_Func)( FT_Face face,
                             FT_UInt num_coords,
                             FT_Fixed* coords );
typedef FT_Error
  (*FT_Set_Instance_Func)( FT_Face face,
                           FT_UInt instance_index );
typedef FT_Error
  (*FT_Get_MM_Blend_Func)( FT_Face face,
                           FT_UInt num_coords,
                           FT_Long* coords );
typedef FT_Error
  (*FT_Get_Var_Blend_Func)( FT_Face face,
                            FT_UInt *num_coords,
                            FT_Fixed* *coords,
                            FT_Fixed* *normalizedcoords,
                            FT_MM_Var* *mm_var );
typedef struct CF2_StackNumber_
  {
    union
    {
      CF2_F16Dot16 r;
      CF2_Frac f;
      FT_Fast i;
    } u;

    CF2_NumberType type;

  } CF2_StackNumber;
typedef struct CF2_StackRec_
  {
    FT_Memory memory;
    FT_Error* error;
    CF2_StackNumber* buffer;
    CF2_StackNumber* top;
    FT_UInt stackSize;

  } CF2_StackRec, *CF2_Stack;


enum
  {
    cf2_cmdRESERVED_0,
    cf2_cmdHSTEM,
    cf2_cmdRESERVED_2,
    cf2_cmdVSTEM,
    cf2_cmdVMOVETO,
    cf2_cmdRLINETO,
    cf2_cmdHLINETO,
    cf2_cmdVLINETO,
    cf2_cmdRRCURVETO,
    cf2_cmdCLOSEPATH,
    cf2_cmdCALLSUBR,
    cf2_cmdRETURN,
    cf2_cmdESC,
    cf2_cmdHSBW,
    cf2_cmdENDCHAR,
    cf2_cmdVSINDEX,
    cf2_cmdBLEND,
    cf2_cmdRESERVED_17,
    cf2_cmdHSTEMHM,
    cf2_cmdHINTMASK,
    cf2_cmdCNTRMASK,
    cf2_cmdRMOVETO,
    cf2_cmdHMOVETO,
    cf2_cmdVSTEMHM,
    cf2_cmdRCURVELINE,
    cf2_cmdRLINECURVE,
    cf2_cmdVVCURVETO,
    cf2_cmdHHCURVETO,
    cf2_cmdEXTENDEDNMBR,
    cf2_cmdCALLGSUBR,
    cf2_cmdVHCURVETO,
    cf2_cmdHVCURVETO
  };
enum
  {
    cf2_escDOTSECTION,
    cf2_escVSTEM3,
    cf2_escHSTEM3,
    cf2_escAND,
    cf2_escOR,
    cf2_escNOT,
    cf2_escSEAC,
    cf2_escSBW,
    cf2_escRESERVED_8,
    cf2_escABS,
    cf2_escADD,
    cf2_escSUB,
    cf2_escDIV,
    cf2_escRESERVED_13,
    cf2_escNEG,
    cf2_escEQ,
    cf2_escCALLOTHERSUBR,
    cf2_escPOP,
    cf2_escDROP,
    cf2_escRESERVED_19,
    cf2_escPUT,
    cf2_escGET,
    cf2_escIFELSE,
    cf2_escRANDOM,
    cf2_escMUL,
    cf2_escRESERVED_25,
    cf2_escSQRT,
    cf2_escDUP,
    cf2_escEXCH,
    cf2_escINDEX,
    cf2_escROLL,
    cf2_escRESERVED_31,
    cf2_escRESERVED_32,
    cf2_escSETCURRENTPT,
    cf2_escHFLEX,
    cf2_escFLEX,
    cf2_escHFLEX1,
    cf2_escFLEX1,
    cf2_escRESERVED_38
  };

// noalias (non-original): link-time code generation knew that it keeps no pointer to the locals it gets
__declspec(noalias) void cf2_doStems( const CF2_Font font, CF2_Stack opStack, CF2_ArrStack stemHintArray, CF2_F16Dot16* width, FT_Bool* haveWidth, CF2_F16Dot16 hintOffset );   // 0x0000000140985B30
// iblis: differs this is the library's own prototype

/* which of the 12 values `hflex' takes from the stack: 1, 0, 1, 1, 1, 0, 1, 0, 1, 0, 1, 0 */
extern const FT_Bool hflexFromStack[12];   // 0x000000014157E850
/* 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 */
extern const FT_Bool flexFromStack[12];   // 0x000000014157E900
/* 1, 1, 1, 1, 1, 0, 1, 0, 1, 1, 1, 0 */
extern const FT_Bool hflex1FromStack[12];   // 0x000000014157E2D8
/* 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0 */
extern const FT_Bool flex1FromStack[12];   // 0x000000014157E5E0
// noalias (non-original): link-time code generation knew that it keeps no pointer to the locals it gets
__declspec(noalias) FT_Bool cf2_arrstack_setNumElements( CF2_ArrStack arrstack, size_t numElements );   // 0x0000000140982380
// iblis: differs this is the library's own prototype
void cf2_glyphpath_pushPrevElem( CF2_GlyphPath glyphpath, CF2_HintMap hintmap, FT_Vector* nextP0, FT_Vector nextP1, FT_Bool close );   // 0x00000001409850E0
// iblis: differs this is the library's own prototype
FT_Error FT_GlyphLoader_CheckPoints( FT_GlyphLoader loader, FT_UInt n_points, FT_UInt n_contours );   // 0x0000000140962F80
typedef struct FT_Data_
  {
    const FT_Byte* pointer;
    FT_Int length;
  } FT_Data;
typedef struct T1_FontRec_
  {
    unsigned char unk0x000[0x178];
    FT_Byte** charstrings;
    FT_UInt* charstrings_len;
  } T1_FontRec;
typedef struct T1_FaceRec_
  {
    unsigned char unk0x000[0xD8];
    T1_FontRec type1;
  } T1_FaceRec, *T1_Face;

// noalias (non-original): link-time code generation knew that it keeps no pointer to the locals it gets
__declspec(noalias) void cf2_doFlex( CF2_Stack opStack, CF2_F16Dot16* curX, CF2_F16Dot16* curY, CF2_GlyphPath glyphPath, const FT_Bool* readFromStack, FT_Bool doConditionalLastRead );   // 0x0000000140985D80
// iblis: differs this is the library's own prototype

void cf2_doBlend( const CFF_Blend blend, CF2_Stack opStack, FT_UFast numBlends );   // 0x00000001409860F0

#undef FT_THROW
#undef FT_SET_ERROR
#define FT_THROW( e ) FT_ERR_ ## e
#define FT_ERR_Invalid_Argument 0x06
#define FT_ERR_Array_Too_Large 0x0A
#define FT_ERR_Out_Of_Memory 0x40
#define FT_ERR_Invalid_Stream_Operation 0x55
#undef FT_NEXT_USHORT
#define FT_NEXT_USHORT( p ) ( p += 2, (FT_UShort)( ( (FT_UInt)(p)[-2] << 8 ) | (p)[-1] ) )
#undef FT_NEXT_ULONG
#define FT_NEXT_ULONG( p ) ( p += 4, ( (FT_UInt32)(p)[-4] << 24 ) | ( (FT_UInt32)(p)[-3] << 16 ) | ( (FT_UInt32)(p)[-2] << 8 ) | (p)[-1] )

static __forceinline void
ft_mem_free( FT_Memory    memory,
             const void*  P )
{
    if ( P )
      memory->free( memory, (void*)P );
}

static __forceinline void*
ft_mem_qalloc( FT_Memory  memory,
               FT_Long    size,
               FT_Error  *p_error )
{
    FT_Error  error = FT_Err_Ok;
    void*     block = NULL;

    if ( size > 0 )
    {
      block = memory->alloc( memory, size );
      if ( !block )
        error = FT_THROW( Out_Of_Memory );
    }
    else if ( size < 0 )
    {
      /* may help catch/prevent security issues */
      error = FT_THROW( Invalid_Argument );
    }

    *p_error = error;
    return block;
}

static __forceinline void*
ft_mem_alloc( FT_Memory  memory,
              FT_Long    size,
              FT_Error  *p_error )
{
    FT_Error  error;
    void*     block = ft_mem_qalloc( memory, size, &error );

    if ( !error && size > 0 )
      memset( block, 0, (size_t)size );

    *p_error = error;
    return block;
}

static __forceinline void*
ft_mem_qrealloc( FT_Memory  memory,
                 FT_Long    item_size,
                 FT_Long    cur_count,
                 FT_Long    new_count,
                 void*      block,
                 FT_Error  *p_error )
{
    FT_Error  error = FT_Err_Ok;

    if ( cur_count < 0 || new_count < 0 || item_size < 0 )
    {
      /* may help catch/prevent nasty security issues */
      error = FT_THROW( Invalid_Argument );
    }
    else if ( new_count == 0 || item_size == 0 )
    {
      ft_mem_free( memory, block );
      block = NULL;
    }
    else if ( new_count > 0x7FFFFFFF / item_size )
    {
      error = FT_THROW( Array_Too_Large );
    }
    else if ( cur_count == 0 )
    {
      block = memory->alloc( memory, new_count * item_size );
      if ( block == NULL )
        error = FT_THROW( Out_Of_Memory );
    }
    else
    {
      void*    block2;
      FT_Long  cur_size = cur_count * item_size;
      FT_Long  new_size = new_count * item_size;

      block2 = memory->realloc( memory, cur_size, new_size, block );
      if ( !block2 )
        error = FT_THROW( Out_Of_Memory );
      else
        block = block2;
    }

    *p_error = error;
    return block;
}

static __forceinline void*
ft_mem_realloc( FT_Memory  memory,
                FT_Long    item_size,
                FT_Long    cur_count,
                FT_Long    new_count,
                void*      block,
                FT_Error  *p_error )
{
    FT_Error  error = FT_Err_Ok;

    block = ft_mem_qrealloc( memory, item_size, cur_count, new_count, block, &error );
    if ( !error && new_count > cur_count )
      memset( (char*)block + cur_count * item_size, 0, (size_t)( ( new_count - cur_count ) * item_size ) );

    *p_error = error;
    return block;
}

static __forceinline FT_Long
FT_MulFix( FT_Long  a,
           FT_Long  b )
{
    long long  ab = (long long)a * (long long)b;


    /* this requires arithmetic right shift of signed numbers */
    return (FT_Long)( ( ab + 0x8000L - ( ab < 0 ) ) >> 16 );
}

static __forceinline FT_Long
FT_DivFix( FT_Long a_,
           FT_Long b_ )
{
    FT_Int s = 1;
    unsigned long long a, b, q;
    FT_Long q_;
    a = (unsigned long long)a_;
    b = (unsigned long long)b_;
    if ( a_ < 0 )
    {
      a = 0U - a;
      s = -s;
    }
    if ( b_ < 0 )
    {
      b = 0U - b;
      s = -s;
    }
    q = b > 0 ? ( ( a << 16 ) + ( b >> 1 ) ) / b
              : 0x7FFFFFFFUL;
    q_ = (FT_Long)q;
    return s < 0 ? (FT_Long)( (FT_ULong)0 - (FT_ULong)q_ ) : q_;
}

static __forceinline FT_Fixed
FT_RoundFix( FT_Fixed a )
{
    return ( (FT_Long)( (FT_ULong)(a) + (FT_ULong)(0x8000L - ( a < 0 )) ) ) & ~0xFFFFL;
}

static __forceinline void
cf2_setError( FT_Error* error, FT_Error value )
{
    if ( error && *error == 0 )
      *error = value;
}

static __forceinline FT_UFast
cf2_stack_count( CF2_Stack stack )
{
    return (FT_UFast)( stack->top - stack->buffer );
}

static __forceinline CF2_Stack
cf2_stack_init( FT_Memory memory, FT_Error* e, FT_UInt stackSize )
{
    FT_Error error = 0;
    CF2_Stack stack = NULL;
    if ( !( stack = (CF2_Stack)ft_mem_alloc( memory, sizeof ( *stack ), &error ), error != 0 ) )
    {
      stack->memory = memory;
      stack->error = e;
    }
    if ( ( stack->buffer = (CF2_StackNumber*)ft_mem_realloc( memory, sizeof ( *stack->buffer ), 0, (FT_Long)stackSize, NULL, &error ), error != 0 ) )
    {
      do { ft_mem_free( memory, stack ); stack = NULL; } while ( 0 );
      return NULL;
    }
    stack->stackSize = stackSize;
    stack->top = stack->buffer;
    return stack;
}

static __forceinline void
cf2_stack_free( CF2_Stack stack )
{
    if ( stack )
    {
      FT_Memory memory = stack->memory;
      do { ft_mem_free( memory, stack->buffer ); stack->buffer = NULL; } while ( 0 );
      do { ft_mem_free( memory, stack ); stack = NULL; } while ( 0 );
    }
}

static __forceinline void
cf2_stack_pushInt( CF2_Stack stack, FT_Fast val )
{
    if ( stack->top == stack->buffer + stack->stackSize )
    {
      cf2_setError( stack->error, 0x82 );
      return;
    }
    stack->top->u.i = val;
    stack->top->type = CF2_NumberInt;
    stack->top++;
}

static __forceinline void
cf2_stack_pushFixed( CF2_Stack stack, CF2_F16Dot16 val )
{
    if ( stack->top == stack->buffer + stack->stackSize )
    {
      cf2_setError( stack->error, 0x82 );
      return;
    }
    stack->top->u.r = val;
    stack->top->type = CF2_NumberFixed;
    stack->top++;
}

static __forceinline FT_Fast
cf2_stack_popInt( CF2_Stack stack )
{
    if ( stack->top == stack->buffer )
    {
      cf2_setError( stack->error, 0xA1 );
      return 0;
    }
    if ( stack->top[-1].type != CF2_NumberInt )
    {
      cf2_setError( stack->error, 0xA0 );
      return 0;
    }
    stack->top--;
    return stack->top->u.i;
}

static __forceinline CF2_F16Dot16
cf2_stack_popFixed( CF2_Stack stack )
{
    if ( stack->top == stack->buffer )
    {
      cf2_setError( stack->error, 0xA1 );
      return ( (CF2_F16Dot16)( (FT_UInt32)(0) << 16 ) );
    }
    stack->top--;
    switch ( stack->top->type )
    {
    case CF2_NumberInt:
      return ( (CF2_F16Dot16)( (FT_UInt32)(stack->top->u.i) << 16 ) );
    case CF2_NumberFrac:
      return ( (stack->top->u.f) < 0 ? -( ( -(stack->top->u.f) + 0x2000 ) >> 14 ) : ( ( (stack->top->u.f) + 0x2000 ) >> 14 ) );
    default:
      return stack->top->u.r;
    }
}

static __forceinline CF2_F16Dot16
cf2_stack_getReal( CF2_Stack stack, FT_UFast idx )
{
    if ( idx >= cf2_stack_count( stack ) )
    {
      cf2_setError( stack->error, 0x82 );
      return ( (CF2_F16Dot16)( (FT_UInt32)(0) << 16 ) );
    }
    switch ( stack->buffer[idx].type )
    {
    case CF2_NumberInt:
      return ( (CF2_F16Dot16)( (FT_UInt32)(stack->buffer[idx].u.i) << 16 ) );
    case CF2_NumberFrac:
      return ( (stack->buffer[idx].u.f) < 0 ? -( ( -(stack->buffer[idx].u.f) + 0x2000 ) >> 14 ) : ( ( (stack->buffer[idx].u.f) + 0x2000 ) >> 14 ) );
    default:
      return stack->buffer[idx].u.r;
    }
}

static __forceinline void
cf2_stack_setReal( CF2_Stack stack, FT_UFast idx, CF2_F16Dot16 val )
{
    if ( idx > cf2_stack_count( stack ) )
    {
      cf2_setError( stack->error, 0x82 );
      return;
    }
    stack->buffer[idx].u.r = val;
    stack->buffer[idx].type = CF2_NumberFixed;
}

static __forceinline void
cf2_stack_pop( CF2_Stack stack, FT_UFast num )
{
    if ( num > cf2_stack_count( stack ) )
    {
      cf2_setError( stack->error, 0xA1 );
      return;
    }
    stack->top -= num;
}

static __forceinline void
cf2_stack_roll( CF2_Stack stack, FT_Fast count, FT_Fast shift )
{
    /* we initialize this variable to avoid compiler warnings */
    CF2_StackNumber last = { { 0 }, CF2_NumberInt };
    FT_Fast start_idx, idx, i;
    if ( count < 2 )
      return; /* nothing to do (values 0 and 1) */
    if ( (FT_UFast)count > cf2_stack_count( stack ) )
    {
      cf2_setError( stack->error, 0x82 );
      return;
    }
    if ( shift < 0 )
      shift = -( ( -shift ) % count );
    else
      shift %= count;
    if ( shift == 0 )
      return; /* nothing to do */
    start_idx = -1;
    idx = -1;
    for ( i = 0; i < count; i++ )
    {
      CF2_StackNumber tmp;
      if ( start_idx == idx )
      {
        start_idx++;
        idx = start_idx;
        last = stack->buffer[idx];
      }
      idx += shift;
      if ( idx >= count )
        idx -= count;
      else if ( idx < 0 )
        idx += count;
      tmp = stack->buffer[idx];
      stack->buffer[idx] = last;
      last = tmp;
    }
}

static __forceinline void
cf2_stack_clear( CF2_Stack stack )
{
    stack->top = stack->buffer;
}

static __forceinline void
cf2_arrstack_init( CF2_ArrStack arrstack, FT_Memory memory, FT_Error* error, size_t sizeItem )
{
    /* initialize the structure */
    arrstack->memory = memory;
    arrstack->error = error;
    arrstack->sizeItem = sizeItem;
    arrstack->allocated = 0;
    arrstack->chunk = 10; /* chunks of 10 items */
    arrstack->count = 0;
    arrstack->totalSize = 0;
    arrstack->ptr = NULL;
}

static __forceinline void
cf2_arrstack_finalize( CF2_ArrStack arrstack )
{
    FT_Memory memory = arrstack->memory; /* for FT_FREE */
    arrstack->allocated = 0;
    arrstack->count = 0;
    arrstack->totalSize = 0;
    /* free the data buffer */
    do { ft_mem_free( memory, arrstack->ptr ); arrstack->ptr = NULL; } while ( 0 );
}

static __forceinline void
cf2_arrstack_setCount( CF2_ArrStack arrstack, size_t numElements )
{
    if ( numElements > arrstack->allocated )
    {
      /* expand the allocation first */
      if ( !cf2_arrstack_setNumElements( arrstack, numElements ) )
        return;
    }
    arrstack->count = numElements;
}

static __forceinline void
cf2_arrstack_clear( CF2_ArrStack arrstack )
{
    arrstack->count = 0;
}

static __forceinline size_t
cf2_arrstack_size( const CF2_ArrStack arrstack )
{
    return arrstack->count;
}

static __forceinline void*
cf2_arrstack_getBuffer( const CF2_ArrStack arrstack )
{
    return arrstack->ptr;
}

static __forceinline void*
cf2_arrstack_getPointer( const CF2_ArrStack arrstack, size_t idx )
{
    void* newPtr;
    if ( idx >= arrstack->count )
    {
      /* overflow */
      cf2_setError( arrstack->error, 0x82 );
      idx = 0; /* choose safe default */
    }
    newPtr = (FT_Byte*)arrstack->ptr + idx * arrstack->sizeItem;
    return newPtr;
}

static __forceinline FT_Fast
cf2_buf_readByte( CF2_Buffer buf )
{
    if ( buf->ptr < buf->end )
      return *(buf->ptr)++;
    else
    {
      cf2_setError( buf->error, 0x55 /* FT_Err_Invalid_Stream_Operation */ );
      return 0;
    }
}

static __forceinline FT_Bool
cf2_buf_isEnd( CF2_Buffer buf )
{
    return (FT_Bool)( buf->ptr >= buf->end );
}

static __forceinline void
cf2_hintmask_init( CF2_HintMask hintmask, FT_Error* error )
{
    memset( hintmask, 0, sizeof ( *(hintmask) ) );
    hintmask->error = error;
}

static __forceinline FT_Bool
cf2_hintmask_isValid( const CF2_HintMask hintmask )
{
    return hintmask->isValid;
}

static __forceinline FT_Bool
cf2_hintmask_isNew( const CF2_HintMask hintmask )
{
    return hintmask->isNew;
}

static __forceinline size_t
cf2_hintmask_setCounts( CF2_HintMask hintmask, size_t bitCount )
{
    if ( bitCount > CF2_MAX_HINTS )
    {
      /* total of h and v stems must be <= 96 */
      cf2_setError( hintmask->error, 0x12 /* FT_Err_Invalid_Glyph_Format */ );
      return 0;
    }
    hintmask->bitCount = bitCount;
    hintmask->byteCount = ( hintmask->bitCount + 7 ) / 8;
    hintmask->isValid = 1;
    hintmask->isNew = 1;
    return bitCount;
}
/* consume the hintmask bytes from the charstring, advancing the src */
/* pointer                                                           */

static __forceinline void
cf2_hintmask_read( CF2_HintMask hintmask, CF2_Buffer charstring, size_t bitCount )
{
    size_t i;
    /* initialize counts and isValid */
    if ( cf2_hintmask_setCounts( hintmask, bitCount ) == 0 )
      return;
    /* set mask and advance interpreter's charstring pointer */
    for ( i = 0; i < hintmask->byteCount; i++ )
      hintmask->mask[i] = (FT_Byte)cf2_buf_readByte( charstring );
}

static __forceinline FT_Bool
cf2_hintmap_isValid( const CF2_HintMap hintmap )
{
    return hintmap->isValid;
}

static __forceinline void
cf2_hintmap_init( CF2_HintMap hintmap, CF2_Font font, CF2_HintMap initialMap, CF2_ArrStack hintMoves, CF2_F16Dot16 scale )
{
    memset( hintmap, 0, sizeof ( *(hintmap) ) );
    /* copy parameters from font instance */
    hintmap->hinted = font->hinted;
    hintmap->scale = scale;
    hintmap->font = font;
    hintmap->initialHintMap = initialMap;
    /* will clear in `cf2_hintmap_adjustHints' */
    hintmap->hintMoves = hintMoves;
}

static __forceinline void
cf2_glyphpath_init( CF2_GlyphPath glyphpath, CF2_Font font, CF2_OutlineCallbacks callbacks, CF2_F16Dot16 scaleY, CF2_ArrStack hStemHintArray, CF2_ArrStack vStemHintArray, CF2_HintMask hintMask, CF2_F16Dot16 hintOriginY, const CF2_Blues blues, const FT_Vector* fractionalTranslation )
{
    memset( glyphpath, 0, sizeof ( *(glyphpath) ) );
    glyphpath->font = font;
    glyphpath->callbacks = callbacks;
    cf2_arrstack_init( &glyphpath->hintMoves,
                       font->memory,
                       &font->error,
                       16 /* sizeof ( CF2_HintMoveRec ) */ );
    cf2_hintmap_init( &glyphpath->initialHintMap,
                      font,
                      &glyphpath->initialHintMap,
                      &glyphpath->hintMoves,
                      scaleY );
    cf2_hintmap_init( &glyphpath->firstHintMap,
                      font,
                      &glyphpath->initialHintMap,
                      &glyphpath->hintMoves,
                      scaleY );
    cf2_hintmap_init( &glyphpath->hintMap,
                      font,
                      &glyphpath->initialHintMap,
                      &glyphpath->hintMoves,
                      scaleY );
    glyphpath->scaleX = font->innerTransform.a;
    glyphpath->scaleC = font->innerTransform.c;
    glyphpath->scaleY = font->innerTransform.d;
    glyphpath->fractionalTranslation = *fractionalTranslation;
    glyphpath->hStemHintArray = hStemHintArray;
    glyphpath->vStemHintArray = vStemHintArray;
    glyphpath->hintMask = hintMask; /* ptr to current mask */
    glyphpath->hintOriginY = hintOriginY;
    glyphpath->blues = blues;
    glyphpath->darken = font->darkened;
    glyphpath->xOffset = font->darkenX;
    glyphpath->yOffset = font->darkenY;
    glyphpath->miterLimit = 2 * ( ( (glyphpath->xOffset) < 0 ? (FT_Int32)( (FT_UInt32)0 - (FT_UInt32)(glyphpath->xOffset) ) : (glyphpath->xOffset) ) > ( (glyphpath->yOffset) < 0 ? (FT_Int32)( (FT_UInt32)0 - (FT_UInt32)(glyphpath->yOffset) ) : (glyphpath->yOffset) ) ? ( (glyphpath->xOffset) < 0 ? (FT_Int32)( (FT_UInt32)0 - (FT_UInt32)(glyphpath->xOffset) ) : (glyphpath->xOffset) ) : ( (glyphpath->yOffset) < 0 ? (FT_Int32)( (FT_UInt32)0 - (FT_UInt32)(glyphpath->yOffset) ) : (glyphpath->yOffset) ) );
    /* .1 character space unit */
    glyphpath->snapThreshold = 0x199A;
    glyphpath->moveIsPending = 1;
    glyphpath->pathIsOpen = 0;
    glyphpath->pathIsClosing = 0;
    glyphpath->elemIsQueued = 0;
}

static __forceinline void
cf2_glyphpath_finalize( CF2_GlyphPath glyphpath )
{
    cf2_arrstack_finalize( &glyphpath->hintMoves );
}

static __forceinline void
cf2_glyphpath_moveTo( CF2_GlyphPath glyphpath, CF2_F16Dot16 x, CF2_F16Dot16 y )
{
    cf2_glyphpath_closeOpenPath( glyphpath );
    /* save the parameters of the move till later, when we'll know how to */
    /* offset it;                                                         */
    /* also save last move point                                          */
    glyphpath->currentCS.x = glyphpath->start.x = x;
    glyphpath->currentCS.y = glyphpath->start.y = y;
    glyphpath->moveIsPending = 1;
    /* ensure we have a valid map with current mask */
    if ( !cf2_hintmap_isValid( &glyphpath->hintMap ) ||
         cf2_hintmask_isNew( glyphpath->hintMask ) )
      cf2_hintmap_build( &glyphpath->hintMap,
                         glyphpath->hStemHintArray,
                         glyphpath->vStemHintArray,
                         glyphpath->hintMask,
                         glyphpath->hintOriginY,
                         0 );
    /* save a copy of current HintMap to use when drawing initial point */
    glyphpath->firstHintMap = glyphpath->hintMap; /* structure copy */
}

static __forceinline CF2_F16Dot16
cf2_getDefaultWidthX( PS_Decoder* decoder )
{
    return ( (CF2_F16Dot16)( (FT_UInt32)(decoder->current_subfont->private_dict.default_width) << 16 ) );
}

static __forceinline CF2_F16Dot16
cf2_getNominalWidthX( PS_Decoder* decoder )
{
    return ( (CF2_F16Dot16)( (FT_UInt32)(decoder->current_subfont->private_dict.nominal_width) << 16 ) );
}

static __forceinline FT_UInt
cf2_getMaxstack( PS_Decoder* decoder )
{
    return decoder->cff->top_font.font_dict.maxstack;
}

static __forceinline FT_Fast
cf2_initGlobalRegionBuffer( PS_Decoder* decoder, FT_Fast subrNum, CF2_Buffer buf )
{
    FT_UFast idx;
    memset( buf, 0, sizeof ( *(buf) ) );
    idx = (FT_UFast)( subrNum + decoder->globals_bias );
    if ( idx >= decoder->num_globals )
      return 1; /* error */
    buf->start =
    buf->ptr = decoder->globals[idx];
    buf->end = decoder->globals[idx + 1];
    return 0; /* success */
}

static __forceinline FT_Fast
cf2_initLocalRegionBuffer( PS_Decoder* decoder, FT_Fast subrNum, CF2_Buffer buf )
{
    FT_UFast idx;
    memset( buf, 0, sizeof ( *(buf) ) );
    idx = (FT_UFast)( subrNum + decoder->locals_bias );
    if ( idx >= decoder->num_locals )
      return 1; /* error */
    buf->start = decoder->locals[idx];
    if ( decoder->builder.is_t1 )
    {
      /* The Type 1 driver stores subroutines without the seed bytes. */
      /* The CID driver stores subroutines with seed bytes.  This     */
      /* case is taken care of when decoder->subrs_len == 0.          */
      if ( decoder->locals_len )
        buf->end = buf->start + decoder->locals_len[idx];
      else
      {
        /* We are using subroutines from a CID font.  Adjust for the seed bytes. */
        buf->start += ( decoder->lenIV >= 0 ? decoder->lenIV : 0 );
        buf->end = decoder->locals[idx + 1];
      }
    }
    else
    {
      buf->end = decoder->locals[idx + 1];
    }
    buf->ptr = buf->start;
    return 0; /* success */
}

static __forceinline void
cf2_freeSeacComponent( PS_Decoder* decoder, CF2_Buffer buf )
{
    decoder->free_glyph_callback( (TT_Face)decoder->builder.face,
                                  (FT_Byte**)&buf->start,
                                  (FT_ULong)( buf->end - buf->start ) );
}

static __forceinline FT_Error
cf2_getT1SeacComponent( PS_Decoder* decoder, FT_UInt glyph_index, CF2_Buffer buf )
{
    FT_Data glyph_data;
    FT_Error error = 0;
    T1_Face type1_face = (T1_Face)decoder->builder.face;
    {
      glyph_data.pointer = type1_face->type1.charstrings[glyph_index];
      glyph_data.length = (FT_Int)type1_face->type1.charstrings_len[glyph_index];
    }
    if ( !error )
    {
      FT_Byte* charstring_base = (FT_Byte*)glyph_data.pointer;
      FT_ULong charstring_len = (FT_ULong)glyph_data.length;
      memset( buf, 0, sizeof ( *(buf) ) );
      buf->start =
      buf->ptr = charstring_base;
      buf->end = charstring_base + charstring_len;
    }
    return error;
}

static __forceinline void
cf2_freeT1SeacComponent( PS_Decoder* decoder, CF2_Buffer buf )
{
    (void)decoder;
    (void)buf;
}

static __forceinline FT_UInt32
cff_random( FT_UInt32 r )
{
    /* a 32bit version of the `xorshift' algorithm */
    r ^= r << 13;
    r ^= r >> 17;
    r ^= r << 5;
    return r;
}

static __forceinline FT_Error
ps_builder_check_points( PS_Builder* builder, FT_Int count )
{
    return ( ( count == 0 ||
               ( (FT_UInt)builder->loader->base.outline.n_points +
                 (FT_UInt)builder->loader->current.outline.n_points +
                 (FT_UInt)count ) <= builder->loader->max_points )
             ? 0
             : FT_GlyphLoader_CheckPoints( builder->loader, (FT_UInt)count, 0 ) );
}
/* cf2_glyphpath_closeOpenPath once more: the original inlined it where a glyph ends, and calls it where a path starts */

static __forceinline void
cf2_glyphpath_closeOpenPath_inlined( CF2_GlyphPath glyphpath )
{
    if ( glyphpath->pathIsOpen )
    {
      glyphpath->pathIsClosing = 1;
      cf2_glyphpath_lineTo( glyphpath,
                            glyphpath->start.x,
                            glyphpath->start.y );
      /* empty the final element from the queue and close the path */
      if ( glyphpath->elemIsQueued )
        cf2_glyphpath_pushPrevElem( glyphpath,
                                    &glyphpath->hintMap,
                                    &glyphpath->offsetStart0,
                                    glyphpath->offsetStart1,
                                    1 );
      /* reset state machine */
      glyphpath->moveIsPending = 1;
      glyphpath->pathIsOpen = 0;
      glyphpath->pathIsClosing = 0;
      glyphpath->elemIsQueued = 0;
    }
}

static __forceinline size_t*
ft_hash_num_lookup( FT_Int num, FT_Hash hash )
{
    FT_Hashkey hk;
    hk.num = num;
    return hash_lookup( hk, hash );
}

// 0x0000000140980B40
static __declspec(noinline) void
ps_builder_close_contour( PS_Builder* builder )
{
    FT_Outline* outline = builder->current;
    FT_Int first;
    if ( !outline )
      return;
    first = outline->n_contours <= 1
            ? 0 : outline->contours[outline->n_contours - 2] + 1;
    /* in malformed fonts it can happen that a contour was started */
    /* but no points were added                                    */
    if ( outline->n_contours && first == outline->n_points )
    {
      outline->n_contours--;
      return;
    }
    /* We must not include the last point in the path if it */
    /* is located on the first point.                       */
    if ( outline->n_points > 1 )
    {
      FT_Vector* p1 = outline->points + first;
      FT_Vector* p2 = outline->points + outline->n_points - 1;
      FT_Byte* control = (FT_Byte*)outline->tags + outline->n_points - 1;
      /* `delete' last point only if it coincides with the first */
      /* point and it is not a control point (which can happen). */
      if ( p1->x == p2->x && p1->y == p2->y )
        if ( *control == 1 /* FT_CURVE_TAG_ON */ )
          outline->n_points--;
    }
    if ( outline->n_contours > 0 )
    {
      /* Don't add contours only consisting of one point, i.e., */
      /* check whether begin point and last point are the same. */
      if ( first == outline->n_points - 1 )
      {
        outline->n_contours--;
        outline->n_points--;
      }
      else
        outline->contours[outline->n_contours - 1] =
          (short)( outline->n_points - 1 );
    }
}

// 0x0000000140986360
void sub_0000000140986360( CF2_Font font,
                          CF2_Buffer buf,
                          CF2_OutlineCallbacks callbacks,
                          const FT_Vector* translation,
                          FT_Bool doingSeac,
                          CF2_F16Dot16 curX,
                          CF2_F16Dot16 curY,
                          CF2_F16Dot16* width )
  {
    FT_Error lastError = FT_Err_Ok;
    PS_Decoder* decoder = font->decoder;
    FT_Error* error = &font->error;
    FT_Memory memory = font->memory;
    CF2_F16Dot16 scaleY = font->innerTransform.d;
    CF2_F16Dot16 nominalWidthX = cf2_getNominalWidthX( decoder );
    FT_Int known_othersubr_result_cnt = 0;
    FT_Bool large_int = 0;
    FT_Bool initial_map_ready = 0;
    CF2_F16Dot16 results[3];
    FT_Int result_cnt = 0;
    CF2_F16Dot16 hintOriginY = curY;
    CF2_Stack opStack = (void*)0;
    FT_UInt stackSize;
    FT_Byte op1;
    CF2_F16Dot16 storage[32];
    CF2_F16Dot16 flexStore[6];
    FT_UInt32 instructionLimit = 20000000UL;
    CF2_ArrStackRec subrStack;
    FT_Bool haveWidth;
    CF2_Buffer charstring = (void*)0;
    FT_Fast charstringIndex = -1;
    CF2_ArrStackRec hStemHintArray;
    CF2_ArrStackRec vStemHintArray;
    CF2_HintMaskRec hintMask;
    CF2_GlyphPathRec glyphPath;
    memset( &storage, 0, (FT_Offset)(sizeof ( *(&storage) )) );
    memset( &results, 0, (FT_Offset)(sizeof ( *(&results) )) );
    memset( &flexStore, 0, (FT_Offset)(sizeof ( *(&flexStore) )) );
    cf2_arrstack_init( &subrStack,
                       memory,
                       error,
                       sizeof ( CF2_BufferRec ) );
    cf2_arrstack_init( &hStemHintArray,
                       memory,
                       error,
                       sizeof ( CF2_StemHintRec ) );
    cf2_arrstack_init( &vStemHintArray,
                       memory,
                       error,
                       sizeof ( CF2_StemHintRec ) );
    cf2_hintmask_init( &hintMask, error );
    cf2_glyphpath_init( &glyphPath,
                        font,
                        callbacks,
                        scaleY,
                        &hStemHintArray,
                        &vStemHintArray,
                        &hintMask,
                        hintOriginY,
                        &font->blues,
                        translation );
    haveWidth = font->isCFF2 ? 1 : 0;
    *width = cf2_getDefaultWidthX( decoder );
    stackSize = font->isCFF2 ? cf2_getMaxstack( decoder )
                             : 48;
    opStack = cf2_stack_init( memory, error, stackSize );
    if ( !opStack )
    {
      lastError = CF2_Err_Out_Of_Memory;
      goto exit;
    }
    cf2_arrstack_setCount( &subrStack, 16 + 1 );
    charstring = (CF2_Buffer)cf2_arrstack_getBuffer( &subrStack );
    *charstring = *buf;
    charstringIndex = 0;
    if ( *error )
      goto exit;
    while ( 1 )
    {
      if ( font->isT1 )
        do { } while ( 0 )
                                                    ;
      if ( cf2_buf_isEnd( charstring ) )
      {
        if ( charstringIndex )
          op1 = cf2_cmdRETURN;
        else
          op1 = cf2_cmdENDCHAR;
      }
      else
      {
        op1 = (FT_Byte)cf2_buf_readByte( charstring );
        if ( ( op1 == cf2_cmdRETURN || op1 == cf2_cmdENDCHAR ) &&
             font->isCFF2 )
          op1 = cf2_cmdRESERVED_0;
      }
      if ( font->isT1 )
      {
        if ( !initial_map_ready &&
             !( op1 == cf2_cmdHSTEM ||
                op1 == cf2_cmdVSTEM ||
                op1 == cf2_cmdHSBW ||
                op1 == cf2_cmdCALLSUBR ||
                op1 == cf2_cmdRETURN ||
                op1 == cf2_cmdESC ||
                op1 == cf2_cmdENDCHAR ||
                op1 >= 32 ) )
        {
          cf2_stack_clear( opStack );
          continue;
        }
        if ( result_cnt > 0 &&
             !( op1 == cf2_cmdCALLSUBR ||
                op1 == cf2_cmdRETURN ||
                op1 == cf2_cmdESC ||
                op1 >= 32 ) )
        {
          result_cnt = 0;
        }
        if ( large_int && !( op1 >= 32 || op1 == cf2_escDIV ) )
        {
          do { } while ( 0 )
                                                         ;
          large_int = 0;
        }
      }
      if ( *error )
        goto exit;
      instructionLimit--;
      if ( instructionLimit == 0 )
      {
        lastError = CF2_Err_Invalid_Glyph_Format;
        goto exit;
      }
      switch( op1 )
      {
      case cf2_cmdRESERVED_0:
      case cf2_cmdRESERVED_2:
      case cf2_cmdRESERVED_17:
        do { } while ( 0 );
        break;
      case cf2_cmdVSINDEX:
        do { } while ( 0 );
        if ( !font->isCFF2 )
          break;
        if ( font->blend.usedBV )
        {
          lastError = CF2_Err_Invalid_Glyph_Format;
          goto exit;
        }
        {
          FT_Int temp = cf2_stack_popInt( opStack );
          if ( temp >= 0 )
            font->vsindex = (FT_UInt)temp;
        }
        break;
      case cf2_cmdBLEND:
        {
          FT_UInt numBlends;
          do { } while ( 0 );
          if ( !font->isCFF2 )
            break;
          if ( !font->blend.font )
          {
            lastError = CF2_Err_Invalid_Glyph_Format;
            goto exit;
          }
          if ( font->cffload->blend_check_vector( &font->blend,
                                                  font->vsindex,
                                                  font->lenNDV,
                                                  font->NDV ) )
          {
            lastError = font->cffload->blend_build_vector( &font->blend,
                                                           font->vsindex,
                                                           font->lenNDV,
                                                           font->NDV );
            if ( lastError )
              goto exit;
          }
          numBlends = (FT_UInt)cf2_stack_popInt( opStack );
          if ( numBlends > stackSize )
          {
            lastError = CF2_Err_Invalid_Glyph_Format;
            goto exit;
          }
          cf2_doBlend( &font->blend, opStack, numBlends );
          font->blend.usedBV = 1;
        }
        continue;
      case cf2_cmdHSTEMHM:
      case cf2_cmdHSTEM:
        do { } while ( 0 );
        if ( !font->isT1 )
        {
          if ( cf2_hintmask_isValid( &hintMask ) )
          {
            do { } while ( 0 )
                                                            ;
            break;
          }
        }
        cf2_doStems( font,
                     opStack,
                     &hStemHintArray,
                     width,
                     &haveWidth,
                     font->isT1 ? decoder->builder.left_bearing->y
                                : 0 );
        if ( decoder->width_only )
          goto exit;
        break;
      case cf2_cmdVSTEMHM:
      case cf2_cmdVSTEM:
        do { } while ( 0 );
        if ( !font->isT1 )
        {
          if ( cf2_hintmask_isValid( &hintMask ) )
          {
            do { } while ( 0 )
                                                          ;
            break;
          }
        }
        cf2_doStems( font,
                     opStack,
                     &vStemHintArray,
                     width,
                     &haveWidth,
                     font->isT1 ? decoder->builder.left_bearing->x
                                : 0 );
        if ( decoder->width_only )
          goto exit;
        break;
      case cf2_cmdVMOVETO:
        do { } while ( 0 );
        if ( font->isT1 && !decoder->flex_state && !haveWidth )
          do { } while ( 0 )
                                                               ;
        if ( cf2_stack_count( opStack ) > 1 && !haveWidth )
          *width = (FT_Int32)( (FT_UInt32)(cf2_stack_getReal( opStack, 0 )) + (FT_UInt32)(nominalWidthX) )
                                             ;
        haveWidth = 1;
        if ( decoder->width_only )
          goto exit;
        curY = (FT_Int32)( (FT_UInt32)(curY) + (FT_UInt32)(cf2_stack_popFixed( opStack )) );
        if ( !decoder->flex_state )
          cf2_glyphpath_moveTo( &glyphPath, curX, curY );
        break;
      case cf2_cmdRLINETO:
        {
          FT_UFast idx;
          FT_UFast count = cf2_stack_count( opStack );
          do { } while ( 0 );
          for ( idx = 0; idx < count; idx += 2 )
          {
            curX = (FT_Int32)( (FT_UInt32)(curX) + (FT_UInt32)(cf2_stack_getReal( opStack, idx + 0 )) )
                                                                  ;
            curY = (FT_Int32)( (FT_UInt32)(curY) + (FT_UInt32)(cf2_stack_getReal( opStack, idx + 1 )) )
                                                                  ;
            cf2_glyphpath_lineTo( &glyphPath, curX, curY );
          }
          cf2_stack_clear( opStack );
        }
        continue;
      case cf2_cmdHLINETO:
      case cf2_cmdVLINETO:
        {
          FT_UFast idx;
          FT_UFast count = cf2_stack_count( opStack );
          FT_Bool isX = ( (FT_Bool)( op1 == cf2_cmdHLINETO ) );
          do { } while ( 0 );
          for ( idx = 0; idx < count; idx++ )
          {
            CF2_F16Dot16 v = cf2_stack_getReal( opStack, idx );
            if ( isX )
              curX = (FT_Int32)( (FT_UInt32)(curX) + (FT_UInt32)(v) );
            else
              curY = (FT_Int32)( (FT_UInt32)(curY) + (FT_UInt32)(v) );
            isX = !isX;
            cf2_glyphpath_lineTo( &glyphPath, curX, curY );
          }
          cf2_stack_clear( opStack );
        }
        continue;
      case cf2_cmdRCURVELINE:
      case cf2_cmdRRCURVETO:
        {
          FT_UFast count = cf2_stack_count( opStack );
          FT_UFast idx = 0;
          do { } while ( 0 )
                                                                  ;
          while ( idx + 6 <= count )
          {
            CF2_F16Dot16 x1, y1, x2, y2, x3, y3;
            x1 = (FT_Int32)( (FT_UInt32)(cf2_stack_getReal( opStack, idx + 0 )) + (FT_UInt32)(curX) );
            y1 = (FT_Int32)( (FT_UInt32)(cf2_stack_getReal( opStack, idx + 1 )) + (FT_UInt32)(curY) );
            x2 = (FT_Int32)( (FT_UInt32)(cf2_stack_getReal( opStack, idx + 2 )) + (FT_UInt32)(x1) );
            y2 = (FT_Int32)( (FT_UInt32)(cf2_stack_getReal( opStack, idx + 3 )) + (FT_UInt32)(y1) );
            x3 = (FT_Int32)( (FT_UInt32)(cf2_stack_getReal( opStack, idx + 4 )) + (FT_UInt32)(x2) );
            y3 = (FT_Int32)( (FT_UInt32)(cf2_stack_getReal( opStack, idx + 5 )) + (FT_UInt32)(y2) );
            cf2_glyphpath_curveTo( &glyphPath, x1, y1, x2, y2, x3, y3 );
            curX = x3;
            curY = y3;
            idx += 6;
          }
          if ( op1 == cf2_cmdRCURVELINE )
          {
            curX = (FT_Int32)( (FT_UInt32)(curX) + (FT_UInt32)(cf2_stack_getReal( opStack, idx + 0 )) )
                                                                  ;
            curY = (FT_Int32)( (FT_UInt32)(curY) + (FT_UInt32)(cf2_stack_getReal( opStack, idx + 1 )) )
                                                                  ;
            cf2_glyphpath_lineTo( &glyphPath, curX, curY );
          }
          cf2_stack_clear( opStack );
        }
        continue;
      case cf2_cmdCLOSEPATH:
        if ( !font->isT1 )
          do { } while ( 0 );
        else
        {
          do { } while ( 0 );
          ps_builder_close_contour( &decoder->builder );
          haveWidth = 1;
        }
        break;
      case cf2_cmdCALLGSUBR:
      case cf2_cmdCALLSUBR:
        {
          FT_Fast subrNum;
          do { } while ( 0 )
                                                              ;
          if ( ( !font->isT1 && charstringIndex > 16 ) ||
               ( font->isT1 && charstringIndex > 16 ) )
          {
            lastError = CF2_Err_Invalid_Glyph_Format;
            goto exit;
          }
          charstring = (CF2_Buffer)
                         cf2_arrstack_getPointer(
                           &subrStack,
                           (size_t)charstringIndex + 1 );
          subrNum = cf2_stack_popInt( opStack );
          if ( font->isT1 && decoder->locals_hash )
          {
            size_t* val = ft_hash_num_lookup( subrNum,
                                               decoder->locals_hash );
            if ( val )
              subrNum = *val;
            else
              subrNum = -1;
          }
          switch ( op1 )
          {
          case cf2_cmdCALLGSUBR:
            do { } while ( 0 )
                                              ;
            if ( cf2_initGlobalRegionBuffer( decoder,
                                             subrNum,
                                             charstring ) )
            {
              lastError = CF2_Err_Invalid_Glyph_Format;
              goto exit;
            }
            break;
          default:
            do { } while ( 0 )
                                              ;
            if ( cf2_initLocalRegionBuffer( decoder,
                                            subrNum,
                                            charstring ) )
            {
              lastError = CF2_Err_Invalid_Glyph_Format;
              goto exit;
            }
          }
          charstringIndex += 1;
        }
        continue;
      case cf2_cmdRETURN:
        do { } while ( 0 );
        if ( charstringIndex < 1 )
        {
          lastError = CF2_Err_Invalid_Glyph_Format;
          goto exit;
        }
        charstring = (CF2_Buffer)
                       cf2_arrstack_getPointer(
                         &subrStack,
                         (FT_UFast)--charstringIndex );
        continue;
      case cf2_cmdESC:
        {
          FT_Byte op2 = (FT_Byte)cf2_buf_readByte( charstring );
          switch ( op2 )
          {
          case cf2_escHFLEX:
            {
              do { } while ( 0 );
              cf2_doFlex( opStack,
                          &curX,
                          &curY,
                          &glyphPath,
                          hflexFromStack,
                          0 );
            }
            continue;
          case cf2_escFLEX:
            {
              do { } while ( 0 );
              cf2_doFlex( opStack,
                          &curX,
                          &curY,
                          &glyphPath,
                          flexFromStack,
                          0 );
            }
            break;
          case cf2_escHFLEX1:
            {
              do { } while ( 0 );
              cf2_doFlex( opStack,
                          &curX,
                          &curY,
                          &glyphPath,
                          hflex1FromStack,
                          0 );
            }
            continue;
          case cf2_escFLEX1:
            {
              do { } while ( 0 );
              cf2_doFlex( opStack,
                          &curX,
                          &curY,
                          &glyphPath,
                          flex1FromStack,
                          1 );
            }
            continue;
          case cf2_escRESERVED_8:
          case cf2_escRESERVED_13:
          case cf2_escRESERVED_19:
          case cf2_escRESERVED_25:
          case cf2_escRESERVED_31:
          case cf2_escRESERVED_32:
            do { } while ( 0 );
            break;
          default:
            {
              if ( font->isCFF2 || op2 >= cf2_escRESERVED_38 )
                do { } while ( 0 );
              else if ( font->isT1 && result_cnt > 0 && op2 != cf2_escPOP )
              {
                result_cnt = 0;
              }
              else
              {
                switch ( op2 )
                {
                case cf2_escDOTSECTION:
                  do { } while ( 0 );
                  break;
                case cf2_escVSTEM3:
                case cf2_escHSTEM3:
                  {
                    if ( !font->isT1 )
                      do { } while ( 0 );
                    else
                    {
                      CF2_F16Dot16 v0, v1, v2;
                      FT_Bool isV = ( (FT_Bool)( op2 == cf2_escVSTEM3 ) );
                      do { } while ( 0 )
                                                      ;
                      do { } while ( 0 );
                      v0 = cf2_stack_getReal( opStack, 0 );
                      v1 = cf2_stack_getReal( opStack, 2 );
                      v2 = cf2_stack_getReal( opStack, 4 );
                      cf2_stack_setReal(
                        opStack, 2,
                        (FT_Int32)( (FT_UInt32)((FT_Int32)( (FT_UInt32)(v1) - (FT_UInt32)(v0) )) - (FT_UInt32)(cf2_stack_getReal( opStack, 1 )) )
                                                                     );
                      cf2_stack_setReal(
                        opStack, 4,
                        (FT_Int32)( (FT_UInt32)((FT_Int32)( (FT_UInt32)(v2) - (FT_UInt32)(v1) )) - (FT_UInt32)(cf2_stack_getReal( opStack, 3 )) )
                                                                     );
                      cf2_doStems( font,
                                   opStack,
                                   isV ? &vStemHintArray : &hStemHintArray,
                                   width,
                                   &haveWidth,
                                   isV ? decoder->builder.left_bearing->x
                                       : decoder->builder.left_bearing->y );
                      if ( decoder->width_only )
                        goto exit;
                    }
                  }
                  break;
                case cf2_escAND:
                  {
                    CF2_F16Dot16 arg1;
                    CF2_F16Dot16 arg2;
                    do { } while ( 0 );
                    arg2 = cf2_stack_popFixed( opStack );
                    arg1 = cf2_stack_popFixed( opStack );
                    cf2_stack_pushInt( opStack, arg1 && arg2 );
                  }
                  continue;
                case cf2_escOR:
                  {
                    CF2_F16Dot16 arg1;
                    CF2_F16Dot16 arg2;
                    do { } while ( 0 );
                    arg2 = cf2_stack_popFixed( opStack );
                    arg1 = cf2_stack_popFixed( opStack );
                    cf2_stack_pushInt( opStack, arg1 || arg2 );
                  }
                  continue;
                case cf2_escNOT:
                  {
                    CF2_F16Dot16 arg;
                    do { } while ( 0 );
                    arg = cf2_stack_popFixed( opStack );
                    cf2_stack_pushInt( opStack, !arg );
                  }
                  continue;
                case cf2_escSEAC:
                  if ( !font->isT1 )
                    do { } while ( 0 );
                  else
                  {
                    FT_Error error2;
                    FT_Fast bchar_index, achar_index;
                    FT_Vector left_bearing, advance;
                    CF2_BufferRec component;
                    CF2_F16Dot16 dummyWidth;
                    FT_Fast achar = cf2_stack_popInt( opStack );
                    FT_Fast bchar = cf2_stack_popInt( opStack );
                    FT_Pos ady = cf2_stack_popFixed ( opStack );
                    FT_Pos adx = cf2_stack_popFixed ( opStack );
                    FT_Pos asb = cf2_stack_popFixed ( opStack );
                    do { } while ( 0 );
                    if ( doingSeac )
                    {
                      do { } while ( 0 );
                      lastError = CF2_Err_Invalid_Glyph_Format;
                      goto exit;
                    }
                    if ( decoder->builder.metrics_only )
                    {
                      do { } while ( 0 );
                      lastError = CF2_Err_Invalid_Glyph_Format;
                      goto exit;
                    }
                      if ( decoder->glyph_names == 0 )
                      {
                        do { } while ( 0 )
                                                                              ;
                        lastError = CF2_Err_Invalid_Glyph_Format;
                        goto exit;
                      }
                    adx += decoder->builder.left_bearing->x;
                    {
                      bchar_index = t1_lookup_glyph_by_stdcharcode_ps(
                                      decoder, bchar );
                      achar_index = t1_lookup_glyph_by_stdcharcode_ps(
                                      decoder, achar );
                    }
                    if ( bchar_index < 0 || achar_index < 0 )
                    {
                      do { } while ( 0 )
                                                                     ;
                      lastError = CF2_Err_Invalid_Glyph_Format;
                      goto exit;
                    }
                    if ( decoder->builder.no_recurse )
                    {
                      FT_GlyphSlot glyph = (FT_GlyphSlot)decoder->builder.glyph;
                      FT_GlyphLoader loader = glyph->internal->loader;
                      FT_SubGlyph subg;
                      error2 = FT_GlyphLoader_CheckSubGlyphs( loader, 2 );
                      if ( error2 )
                      {
                        lastError = error2;
                        goto exit;
                      }
                      subg = loader->current.subglyphs;
                      subg->index = bchar_index;
                      subg->flags = 2 |
                                    0x200;
                      subg->arg1 = 0;
                      subg->arg2 = 0;
                      subg++;
                      subg->index = achar_index;
                      subg->flags = 2;
                      subg->arg1 = (FT_Int)( FT_RoundFix( adx - asb ) >> 16 );
                      subg->arg2 = (FT_Int)( FT_RoundFix( ady ) >> 16 );
                      glyph->num_subglyphs = 2;
                      glyph->subglyphs = loader->base.subglyphs;
                      glyph->format = FT_GLYPH_FORMAT_COMPOSITE;
                      loader->current.num_subglyphs = 2;
                      goto exit;
                    }
                    FT_GlyphLoader_Prepare( decoder->builder.loader );
                    error2 = cf2_getT1SeacComponent( decoder,
                                                     (FT_UInt)bchar_index,
                                                     &component );
                    if ( error2 )
                    {
                      lastError = error2;
                      goto exit;
                    }
                    sub_0000000140986360( font,
                                            &component,
                                            callbacks,
                                            translation,
                                            1,
                                            0,
                                            0,
                                            &dummyWidth );
                    cf2_freeT1SeacComponent( decoder, &component );
                    left_bearing = *decoder->builder.left_bearing;
                    advance = *decoder->builder.advance;
                    decoder->builder.left_bearing->x = 0;
                    decoder->builder.left_bearing->y = 0;
                    error2 = cf2_getT1SeacComponent( decoder,
                                                     (FT_UInt)achar_index,
                                                     &component );
                    if ( error2 )
                    {
                      lastError = error2;
                      goto exit;
                    }
                    sub_0000000140986360( font,
                                            &component,
                                            callbacks,
                                            translation,
                                            1,
                                            adx - asb,
                                            ady,
                                            &dummyWidth );
                    cf2_freeT1SeacComponent( decoder, &component );
                    *decoder->builder.left_bearing = left_bearing;
                    *decoder->builder.advance = advance;
                    goto exit;
                  }
                  break;
                case cf2_escSBW:
                  if ( !font->isT1 )
                    do { } while ( 0 );
                  else
                  {
                    CF2_F16Dot16 lsb_x, lsb_y;
                    PS_Builder* builder;
                    do { } while ( 0 );
                    builder = &decoder->builder;
                    builder->advance->y = cf2_stack_popFixed( opStack );
                    builder->advance->x = cf2_stack_popFixed( opStack );
                    lsb_y = cf2_stack_popFixed( opStack );
                    lsb_x = cf2_stack_popFixed( opStack );
                    builder->left_bearing->x =
                      (FT_Int32)( (FT_UInt32)(builder->left_bearing->x) + (FT_UInt32)(lsb_x) );
                    builder->left_bearing->y =
                      (FT_Int32)( (FT_UInt32)(builder->left_bearing->y) + (FT_UInt32)(lsb_y) );
                    haveWidth = 1;
                    if ( builder->metrics_only )
                      goto exit;
                    if ( initial_map_ready )
                    {
                      curX = (FT_Int32)( (FT_UInt32)(curX) + (FT_UInt32)(lsb_x) );
                      curY = (FT_Int32)( (FT_UInt32)(curY) + (FT_UInt32)(lsb_y) );
                    }
                  }
                  break;
                case cf2_escABS:
                  {
                    CF2_F16Dot16 arg;
                    do { } while ( 0 );
                    arg = cf2_stack_popFixed( opStack );
                    if ( arg < -( (CF2_F16Dot16)0x7FFFFFFFL ) )
                      cf2_stack_pushFixed( opStack, ( (CF2_F16Dot16)0x7FFFFFFFL ) );
                    else
                      cf2_stack_pushFixed( opStack, ( (arg) < 0 ? -(arg) : (arg) ) );
                  }
                  continue;
                case cf2_escADD:
                  {
                    CF2_F16Dot16 summand1;
                    CF2_F16Dot16 summand2;
                    do { } while ( 0 );
                    summand2 = cf2_stack_popFixed( opStack );
                    summand1 = cf2_stack_popFixed( opStack );
                    cf2_stack_pushFixed( opStack,
                                         (FT_Int32)( (FT_UInt32)(summand1) + (FT_UInt32)(summand2) )
                                                               );
                  }
                  continue;
                case cf2_escSUB:
                  {
                    CF2_F16Dot16 minuend;
                    CF2_F16Dot16 subtrahend;
                    do { } while ( 0 );
                    subtrahend = cf2_stack_popFixed( opStack );
                    minuend = cf2_stack_popFixed( opStack );
                    cf2_stack_pushFixed( opStack,
                                         (FT_Int32)( (FT_UInt32)(minuend) - (FT_UInt32)(subtrahend) ) );
                  }
                  continue;
                case cf2_escDIV:
                  {
                    CF2_F16Dot16 dividend;
                    CF2_F16Dot16 divisor;
                    do { } while ( 0 );
                    if ( font->isT1 && large_int )
                    {
                      divisor = (CF2_F16Dot16)cf2_stack_popInt( opStack );
                      dividend = (CF2_F16Dot16)cf2_stack_popInt( opStack );
                      large_int = 0;
                    }
                    else
                    {
                      divisor = cf2_stack_popFixed( opStack );
                      dividend = cf2_stack_popFixed( opStack );
                    }
                    /* non-original: an empty loop that only steers which registers the compiler picks for the two operands */
                    { FT_Int k; for ( k = 0; k < 0; k++ ) ; }
                    cf2_stack_pushFixed( opStack,
                                         FT_DivFix( dividend, divisor ) );
                  }
                  continue;
                case cf2_escNEG:
                  {
                    CF2_F16Dot16 arg;
                    do { } while ( 0 );
                    arg = cf2_stack_popFixed( opStack );
                    if ( arg < -( (CF2_F16Dot16)0x7FFFFFFFL ) )
                      cf2_stack_pushFixed( opStack, ( (CF2_F16Dot16)0x7FFFFFFFL ) );
                    else
                      cf2_stack_pushFixed( opStack, -arg );
                  }
                  continue;
                case cf2_escEQ:
                  {
                    CF2_F16Dot16 arg1;
                    CF2_F16Dot16 arg2;
                    do { } while ( 0 );
                    arg2 = cf2_stack_popFixed( opStack );
                    arg1 = cf2_stack_popFixed( opStack );
                    cf2_stack_pushInt( opStack, arg1 == arg2 );
                  }
                  continue;
                case cf2_escCALLOTHERSUBR:
                  if ( !font->isT1 )
                    do { } while ( 0 );
                  else
                  {
                    FT_Fast subr_no;
                    FT_Fast arg_cnt;
                    FT_UFast count;
                    FT_UFast opIdx = 0;
                    do { } while ( 0 );
                    subr_no = cf2_stack_popInt( opStack );
                    arg_cnt = cf2_stack_popInt( opStack );
                    count = cf2_stack_count( opStack );
                    do { } while ( 0 );
                    opIdx += count - (FT_UFast)arg_cnt;
                    known_othersubr_result_cnt = 0;
                    result_cnt = 0;
                    switch ( subr_no )
                    {
                    case 0:
                      if ( arg_cnt != 3 )
                        goto Unexpected_OtherSubr;
                      if ( initial_map_ready &&
                           ( !decoder->flex_state ||
                             decoder->num_flex_vectors != 7 ) )
                      {
                        do { } while ( 0 )
                                                              ;
                        lastError = CF2_Err_Invalid_Glyph_Format;
                        goto exit;
                      }
                      cf2_stack_pushFixed( opStack, curX );
                      cf2_stack_pushFixed( opStack, curY );
                      known_othersubr_result_cnt = 2;
                      break;
                    case 1:
                      if ( arg_cnt != 0 )
                        goto Unexpected_OtherSubr;
                      if ( !initial_map_ready )
                        break;
                      if ( ps_builder_check_points( &decoder->builder, 6 ) )
                        goto exit;
                      decoder->flex_state = 1;
                      decoder->num_flex_vectors = 0;
                      break;
                    case 2:
                      {
                        FT_Int idx;
                        FT_Int idx2;
                        if ( arg_cnt != 0 )
                          goto Unexpected_OtherSubr;
                        if ( !initial_map_ready )
                          break;
                        if ( !decoder->flex_state )
                        {
                          do { } while ( 0 )
                                                               ;
                          lastError = CF2_Err_Invalid_Glyph_Format;
                          goto exit;
                        }
                        idx = decoder->num_flex_vectors++;
                        if ( idx > 0 && idx < 7 )
                        {
                          if ( ps_builder_check_points( &decoder->builder,
                                                        1 ) )
                          {
                            lastError = CF2_Err_Invalid_Glyph_Format;
                            goto exit;
                          }
                          idx2 = ( idx > 3 ? idx - 3 : idx ) * 2;
                          flexStore[idx2 - 2] = curX;
                          flexStore[idx2 - 1] = curY;
                          if ( idx == 3 || idx == 6 )
                            cf2_glyphpath_curveTo( &glyphPath,
                                                   flexStore[0],
                                                   flexStore[1],
                                                   flexStore[2],
                                                   flexStore[3],
                                                   flexStore[4],
                                                   flexStore[5] );
                        }
                      }
                      break;
                    case 3:
                      if ( arg_cnt != 1 )
                        goto Unexpected_OtherSubr;
                      if ( initial_map_ready )
                      {
                        cf2_arrstack_clear( &vStemHintArray );
                        cf2_arrstack_clear( &hStemHintArray );
                        cf2_hintmask_init( &hintMask, error );
                        hintMask.isValid = 0;
                        hintMask.isNew = 1;
                      }
                      known_othersubr_result_cnt = 1;
                      break;
                    case 12:
                    case 13:
                      cf2_stack_clear( opStack );
                      break;
                    case 14:
                    case 15:
                    case 16:
                    case 17:
                    case 18:
                      {
                        PS_Blend blend = decoder->blend;
                        FT_UInt num_points, nn, mm;
                        FT_UFast delta;
                        FT_UFast values;
                        if ( !blend )
                        {
                          do { } while ( 0 )
                                                                        ;
                          lastError = CF2_Err_Invalid_Glyph_Format;
                          goto exit;
                        }
                        num_points = (FT_UInt)subr_no - 13 +
                                       ( subr_no == 18 );
                        if ( arg_cnt != (FT_Int)( num_points *
                                                  blend->num_designs ) )
                        {
                          do { } while ( 0 )
                                                                                  ;
                          lastError = CF2_Err_Invalid_Glyph_Format;
                          goto exit;
                        }
                        delta = opIdx + num_points;
                        values = opIdx;
                        for ( nn = 0; nn < num_points; nn++ )
                        {
                          CF2_F16Dot16 tmp = cf2_stack_getReal( opStack,
                                                              values );
                          for ( mm = 1; mm < blend->num_designs; mm++ )
                            tmp = (FT_Int32)( (FT_UInt32)(tmp) + (FT_UInt32)(FT_MulFix( cf2_stack_getReal( opStack, delta++ ), blend->weight_vector[mm] )) )
                                                                           ;
                          cf2_stack_setReal( opStack, values++, tmp );
                        }
                        cf2_stack_pop( opStack,
                                       (FT_UFast)arg_cnt - num_points );
                        known_othersubr_result_cnt = (FT_Int)num_points;
                        break;
                      }
                    case 19:
                      {
                        FT_Int idx;
                        PS_Blend blend = decoder->blend;
                        if ( arg_cnt != 1 || !blend )
                          goto Unexpected_OtherSubr;
                        idx = cf2_stack_popInt( opStack );
                        if ( idx < 0 ||
                             (FT_UInt)idx + blend->num_designs >
                               decoder->len_buildchar )
                          goto Unexpected_OtherSubr;
                        memcpy( &decoder->buildchar[idx],
                                   blend->weight_vector,
                                   blend->num_designs *
                                   sizeof ( blend->weight_vector[0] ) );
                      }
                      break;
                    case 20:
                      {
                        CF2_F16Dot16 summand1;
                        CF2_F16Dot16 summand2;
                        if ( arg_cnt != 2 )
                          goto Unexpected_OtherSubr;
                        summand2 = cf2_stack_popFixed( opStack );
                        summand1 = cf2_stack_popFixed( opStack );
                        cf2_stack_pushFixed( opStack,
                                             (FT_Int32)( (FT_UInt32)(summand1) + (FT_UInt32)(summand2) )
                                                                   );
                        known_othersubr_result_cnt = 1;
                      }
                      break;
                    case 21:
                      {
                        CF2_F16Dot16 minuend;
                        CF2_F16Dot16 subtrahend;
                        if ( arg_cnt != 2 )
                          goto Unexpected_OtherSubr;
                        subtrahend = cf2_stack_popFixed( opStack );
                        minuend = cf2_stack_popFixed( opStack );
                        cf2_stack_pushFixed( opStack,
                                             (FT_Int32)( (FT_UInt32)(minuend) - (FT_UInt32)(subtrahend) )
                                                                     );
                        known_othersubr_result_cnt = 1;
                      }
                      break;
                    case 22:
                      {
                        CF2_F16Dot16 factor1;
                        CF2_F16Dot16 factor2;
                        if ( arg_cnt != 2 )
                          goto Unexpected_OtherSubr;
                        factor2 = cf2_stack_popFixed( opStack );
                        factor1 = cf2_stack_popFixed( opStack );
                        cf2_stack_pushFixed( opStack,
                                             FT_MulFix( factor1, factor2 ) );
                        known_othersubr_result_cnt = 1;
                      }
                      break;
                    case 23:
                      {
                        CF2_F16Dot16 dividend;
                        CF2_F16Dot16 divisor;
                        if ( arg_cnt != 2 )
                          goto Unexpected_OtherSubr;
                        divisor = cf2_stack_popFixed( opStack );
                        dividend = cf2_stack_popFixed( opStack );
                        if ( divisor == 0 )
                          goto Unexpected_OtherSubr;
                        cf2_stack_pushFixed( opStack,
                                             FT_DivFix( dividend,
                                                        divisor ) );
                        known_othersubr_result_cnt = 1;
                      }
                      break;
                    case 24:
                      {
                        FT_Fast idx;
                        PS_Blend blend = decoder->blend;
                        if ( arg_cnt != 2 || !blend )
                          goto Unexpected_OtherSubr;
                        idx = cf2_stack_popInt( opStack );
                        if ( idx < 0 ||
                             (FT_UInt)idx >= decoder->len_buildchar )
                          goto Unexpected_OtherSubr;
                        decoder->buildchar[idx] =
                          cf2_stack_popFixed( opStack );
                      }
                      break;
                    case 25:
                      {
                        FT_Fast idx;
                        PS_Blend blend = decoder->blend;
                        if ( arg_cnt != 1 || !blend )
                          goto Unexpected_OtherSubr;
                        idx = cf2_stack_popInt( opStack );
                        if ( idx < 0 ||
                             (FT_UInt)idx >= decoder->len_buildchar )
                          goto Unexpected_OtherSubr;
                        cf2_stack_pushFixed( opStack,
                                             decoder->buildchar[idx] );
                        known_othersubr_result_cnt = 1;
                      }
                      break;
                    case 27:
                      {
                        CF2_F16Dot16 arg1;
                        CF2_F16Dot16 arg2;
                        CF2_F16Dot16 cond1;
                        CF2_F16Dot16 cond2;
                        if ( arg_cnt != 4 )
                          goto Unexpected_OtherSubr;
                        cond2 = cf2_stack_popFixed( opStack );
                        cond1 = cf2_stack_popFixed( opStack );
                        arg2 = cf2_stack_popFixed( opStack );
                        arg1 = cf2_stack_popFixed( opStack );
                        cf2_stack_pushFixed( opStack,
                                             cond1 <= cond2 ? arg1 : arg2 );
                        known_othersubr_result_cnt = 1;
                      }
                      break;
                    case 28:
                      {
                        CF2_F16Dot16 r;
                        if ( arg_cnt != 0 )
                          goto Unexpected_OtherSubr;
                        r = (CF2_F16Dot16)
                              ( ( decoder->current_subfont->random & 0xFFFF ) + 1 );
                        decoder->current_subfont->random =
                          cff_random( decoder->current_subfont->random );
                        cf2_stack_pushFixed( opStack, r );
                        known_othersubr_result_cnt = 1;
                      }
                      break;
                    default:
                      if ( arg_cnt >= 0 && subr_no >= 0 )
                      {
                        FT_Int i;
                        do { } while ( 0 )
                                             ;
                        if ( arg_cnt > 3 )
                          arg_cnt = 3;
                        result_cnt = arg_cnt;
                        for ( i = 1; i <= arg_cnt; i++ )
                          results[result_cnt - i] =
                            cf2_stack_popFixed( opStack );
                        break;
                      }
                    Unexpected_OtherSubr:
                      do { } while ( 0 )
                                                    ;
                      lastError = CF2_Err_Invalid_Glyph_Format;
                      goto exit;
                    }
                  }
                  continue;
                case cf2_escPOP:
                  if ( !font->isT1 )
                    do { } while ( 0 );
                  else
                  {
                    do { } while ( 0 );
                    if ( known_othersubr_result_cnt > 0 )
                    {
                      known_othersubr_result_cnt--;
                      continue;
                    }
                    if ( result_cnt == 0 )
                    {
                      do { } while ( 0 )
                                                                       ;
                      lastError = CF2_Err_Invalid_Glyph_Format;
                      goto exit;
                    }
                    result_cnt--;
                    cf2_stack_pushFixed( opStack, results[result_cnt] );
                  }
                  continue;
                case cf2_escDROP:
                  do { } while ( 0 );
                  (void)cf2_stack_popFixed( opStack );
                  continue;
                case cf2_escPUT:
                  {
                    CF2_F16Dot16 val;
                    FT_Fast idx;
                    do { } while ( 0 );
                    idx = cf2_stack_popInt( opStack );
                    val = cf2_stack_popFixed( opStack );
                    if ( idx >= 0 && idx < 32 )
                      storage[idx] = val;
                  }
                  continue;
                case cf2_escGET:
                  {
                    FT_Fast idx;
                    do { } while ( 0 );
                    idx = cf2_stack_popInt( opStack );
                    if ( idx >= 0 && idx < 32 )
                      cf2_stack_pushFixed( opStack, storage[idx] );
                  }
                  continue;
                case cf2_escIFELSE:
                  {
                    CF2_F16Dot16 arg1;
                    CF2_F16Dot16 arg2;
                    CF2_F16Dot16 cond1;
                    CF2_F16Dot16 cond2;
                    do { } while ( 0 );
                    cond2 = cf2_stack_popFixed( opStack );
                    cond1 = cf2_stack_popFixed( opStack );
                    arg2 = cf2_stack_popFixed( opStack );
                    arg1 = cf2_stack_popFixed( opStack );
                    cf2_stack_pushFixed( opStack,
                                         cond1 <= cond2 ? arg1 : arg2 );
                  }
                  continue;
                case cf2_escRANDOM:
                  {
                    CF2_F16Dot16 r;
                    do { } while ( 0 );
                    r = (CF2_F16Dot16)
                          ( ( decoder->current_subfont->random & 0xFFFF ) + 1 );
                    decoder->current_subfont->random =
                      cff_random( decoder->current_subfont->random );
                    cf2_stack_pushFixed( opStack, r );
                  }
                  continue;
                case cf2_escMUL:
                  {
                    CF2_F16Dot16 factor1;
                    CF2_F16Dot16 factor2;
                    do { } while ( 0 );
                    factor2 = cf2_stack_popFixed( opStack );
                    factor1 = cf2_stack_popFixed( opStack );
                    cf2_stack_pushFixed( opStack,
                                         FT_MulFix( factor1, factor2 ) );
                  }
                  continue;
                case cf2_escSQRT:
                  {
                    CF2_F16Dot16 arg;
                    do { } while ( 0 );
                    arg = cf2_stack_popFixed( opStack );
                    if ( arg > 0 )
                    {
                      FT_Fixed root = arg < 10 ? arg : arg >> 1;
                      FT_Fixed new_root;
                      for (;;)
                      {
                        new_root = ( root + FT_DivFix( arg, root ) + 1 ) >> 1;
                        if ( new_root == root )
                          break;
                        root = new_root;
                      }
                      arg = new_root;
                    }
                    else
                      arg = 0;
                    cf2_stack_pushFixed( opStack, arg );
                  }
                  continue;
                case cf2_escDUP:
                  {
                    CF2_F16Dot16 arg;
                    do { } while ( 0 );
                    arg = cf2_stack_popFixed( opStack );
                    cf2_stack_pushFixed( opStack, arg );
                    cf2_stack_pushFixed( opStack, arg );
                  }
                  continue;
                case cf2_escEXCH:
                  {
                    CF2_F16Dot16 arg1;
                    CF2_F16Dot16 arg2;
                    do { } while ( 0 );
                    arg2 = cf2_stack_popFixed( opStack );
                    arg1 = cf2_stack_popFixed( opStack );
                    cf2_stack_pushFixed( opStack, arg2 );
                    cf2_stack_pushFixed( opStack, arg1 );
                  }
                  continue;
                case cf2_escINDEX:
                  {
                    FT_Fast idx;
                    FT_UFast size;
                    do { } while ( 0 );
                    idx = cf2_stack_popInt( opStack );
                    size = cf2_stack_count( opStack );
                    if ( size > 0 )
                    {
                      FT_UFast gr_idx;
                      if ( idx < 0 )
                        gr_idx = size - 1;
                      else if ( (FT_UFast)idx >= size )
                        gr_idx = 0;
                      else
                        gr_idx = size - 1 - (FT_UFast)idx;
                      cf2_stack_pushFixed( opStack,
                                           cf2_stack_getReal( opStack,
                                                              gr_idx ) );
                    }
                  }
                  continue;
                case cf2_escROLL:
                  {
                    FT_Fast idx;
                    FT_Fast count;
                    do { } while ( 0 );
                    idx = cf2_stack_popInt( opStack );
                    count = cf2_stack_popInt( opStack );
                    cf2_stack_roll( opStack, count, idx );
                  }
                  continue;
                case cf2_escSETCURRENTPT:
                  if ( !font->isT1 )
                    do { } while ( 0 );
                  else
                  {
                    do { } while ( 0 );
                    if ( !initial_map_ready )
                      break;
                    curY = cf2_stack_popFixed( opStack );
                    curX = cf2_stack_popFixed( opStack );
                    decoder->flex_state = 0;
                  }
                  break;
                }
              }
            }
          }
        }
        break;
      case cf2_cmdHSBW:
        if ( !font->isT1 )
          do { } while ( 0 );
        else
        {
          CF2_F16Dot16 lsb_x;
          PS_Builder* builder;
          do { } while ( 0 );
          builder = &decoder->builder;
          builder->advance->x = cf2_stack_popFixed( opStack );
          builder->advance->y = 0;
          lsb_x = cf2_stack_popFixed( opStack );
          builder->left_bearing->x = (FT_Int32)( (FT_UInt32)(builder->left_bearing->x) + (FT_UInt32)(lsb_x) )
                                                       ;
          haveWidth = 1;
          if ( builder->metrics_only )
            goto exit;
          if ( initial_map_ready )
            curX = (FT_Int32)( (FT_UInt32)(curX) + (FT_UInt32)(lsb_x) );
        }
        break;
      case cf2_cmdENDCHAR:
        do { } while ( 0 );
        if ( font->isT1 && !initial_map_ready )
        {
          do { } while ( 0 )
                                                                ;
          cf2_glyphpath_moveTo( &glyphPath, curX, curY );
          initial_map_ready = 1;
          cf2_arrstack_clear( &vStemHintArray );
          cf2_arrstack_clear( &hStemHintArray );
          cf2_hintmask_init( &hintMask, error );
          hintMask.isValid = 0;
          hintMask.isNew = 1;
          while ( charstringIndex > 0 )
          {
            do { } while ( 0 );
            charstring = (CF2_Buffer)
                           cf2_arrstack_getPointer(
                             &subrStack,
                             (FT_UFast)--charstringIndex );
          }
          charstring->ptr = charstring->start;
          break;
        }
        if ( cf2_stack_count( opStack ) == 1 ||
             cf2_stack_count( opStack ) == 5 )
        {
          if ( !haveWidth )
            *width = (FT_Int32)( (FT_UInt32)(cf2_stack_getReal( opStack, 0 )) + (FT_UInt32)(nominalWidthX) )
                                               ;
        }
        haveWidth = 1;
        if ( decoder->width_only )
          goto exit;
        cf2_glyphpath_closeOpenPath_inlined( &glyphPath );
        if ( !font->isCFF2 && !font->isT1 && cf2_stack_count( opStack ) > 1 )
        {
          FT_Fast achar;
          FT_Fast bchar;
          CF2_BufferRec component;
          CF2_F16Dot16 dummyWidth;
          FT_Error error2;
          if ( doingSeac )
          {
            lastError = CF2_Err_Invalid_Glyph_Format;
            goto exit;
          }
          achar = cf2_stack_popInt( opStack );
          bchar = cf2_stack_popInt( opStack );
          curY = cf2_stack_popFixed( opStack );
          curX = cf2_stack_popFixed( opStack );
          error2 = cf2_getSeacComponent( decoder, achar, &component );
          if ( error2 )
          {
            lastError = error2;
            goto exit;
          }
          sub_0000000140986360( font,
                                  &component,
                                  callbacks,
                                  translation,
                                  1,
                                  curX,
                                  curY,
                                  &dummyWidth );
          cf2_freeSeacComponent( decoder, &component );
          error2 = cf2_getSeacComponent( decoder, bchar, &component );
          if ( error2 )
          {
            lastError = error2;
            goto exit;
          }
          sub_0000000140986360( font,
                                  &component,
                                  callbacks,
                                  translation,
                                  1,
                                  0,
                                  0,
                                  &dummyWidth );
          cf2_freeSeacComponent( decoder, &component );
        }
        goto exit;
      case cf2_cmdCNTRMASK:
      case cf2_cmdHINTMASK:
        do { } while ( 0 );
        if ( cf2_stack_count( opStack ) > 1 &&
             cf2_hintmask_isValid( &hintMask ) )
        {
          do { } while ( 0 );
          break;
        }
        cf2_doStems( font,
                     opStack,
                     &vStemHintArray,
                     width,
                     &haveWidth,
                     0 );
        if ( decoder->width_only )
          goto exit;
        if ( op1 == cf2_cmdHINTMASK )
        {
          cf2_hintmask_read( &hintMask,
                             charstring,
                             cf2_arrstack_size( &hStemHintArray ) +
                               cf2_arrstack_size( &vStemHintArray ) );
        }
        else
        {
          CF2_HintMapRec counterHintMap;
          CF2_HintMaskRec counterMask;
          cf2_hintmap_init( &counterHintMap,
                            font,
                            &glyphPath.initialHintMap,
                            &glyphPath.hintMoves,
                            scaleY );
          cf2_hintmask_init( &counterMask, error );
          cf2_hintmask_read( &counterMask,
                             charstring,
                             cf2_arrstack_size( &hStemHintArray ) +
                               cf2_arrstack_size( &vStemHintArray ) );
          cf2_hintmap_build( &counterHintMap,
                             &hStemHintArray,
                             &vStemHintArray,
                             &counterMask,
                             0,
                             0 );
        }
        break;
      case cf2_cmdRMOVETO:
        do { } while ( 0 );
        if ( font->isT1 && !decoder->flex_state && !haveWidth )
          do { } while ( 0 )
                                                               ;
        if ( cf2_stack_count( opStack ) > 2 && !haveWidth )
          *width = (FT_Int32)( (FT_UInt32)(cf2_stack_getReal( opStack, 0 )) + (FT_UInt32)(nominalWidthX) )
                                             ;
        haveWidth = 1;
        if ( decoder->width_only )
          goto exit;
        curY = (FT_Int32)( (FT_UInt32)(curY) + (FT_UInt32)(cf2_stack_popFixed( opStack )) );
        curX = (FT_Int32)( (FT_UInt32)(curX) + (FT_UInt32)(cf2_stack_popFixed( opStack )) );
        if ( !decoder->flex_state )
          cf2_glyphpath_moveTo( &glyphPath, curX, curY );
        break;
      case cf2_cmdHMOVETO:
        do { } while ( 0 );
        if ( font->isT1 && !decoder->flex_state && !haveWidth )
          do { } while ( 0 )
                                                               ;
        if ( cf2_stack_count( opStack ) > 1 && !haveWidth )
          *width = (FT_Int32)( (FT_UInt32)(cf2_stack_getReal( opStack, 0 )) + (FT_UInt32)(nominalWidthX) )
                                             ;
        haveWidth = 1;
        if ( decoder->width_only )
          goto exit;
        curX = (FT_Int32)( (FT_UInt32)(curX) + (FT_UInt32)(cf2_stack_popFixed( opStack )) );
        if ( !decoder->flex_state )
          cf2_glyphpath_moveTo( &glyphPath, curX, curY );
        break;
      case cf2_cmdRLINECURVE:
        {
          FT_UFast count = cf2_stack_count( opStack );
          FT_UFast idx = 0;
          do { } while ( 0 );
          while ( idx + 6 < count )
          {
            curX = (FT_Int32)( (FT_UInt32)(curX) + (FT_UInt32)(cf2_stack_getReal( opStack, idx + 0 )) )
                                                                  ;
            curY = (FT_Int32)( (FT_UInt32)(curY) + (FT_UInt32)(cf2_stack_getReal( opStack, idx + 1 )) )
                                                                  ;
            cf2_glyphpath_lineTo( &glyphPath, curX, curY );
            idx += 2;
          }
          while ( idx < count )
          {
            CF2_F16Dot16 x1, y1, x2, y2, x3, y3;
            x1 = (FT_Int32)( (FT_UInt32)(cf2_stack_getReal( opStack, idx + 0 )) + (FT_UInt32)(curX) );
            y1 = (FT_Int32)( (FT_UInt32)(cf2_stack_getReal( opStack, idx + 1 )) + (FT_UInt32)(curY) );
            x2 = (FT_Int32)( (FT_UInt32)(cf2_stack_getReal( opStack, idx + 2 )) + (FT_UInt32)(x1) );
            y2 = (FT_Int32)( (FT_UInt32)(cf2_stack_getReal( opStack, idx + 3 )) + (FT_UInt32)(y1) );
            x3 = (FT_Int32)( (FT_UInt32)(cf2_stack_getReal( opStack, idx + 4 )) + (FT_UInt32)(x2) );
            y3 = (FT_Int32)( (FT_UInt32)(cf2_stack_getReal( opStack, idx + 5 )) + (FT_UInt32)(y2) );
            cf2_glyphpath_curveTo( &glyphPath, x1, y1, x2, y2, x3, y3 );
            curX = x3;
            curY = y3;
            idx += 6;
          }
          cf2_stack_clear( opStack );
        }
        continue;
      case cf2_cmdVVCURVETO:
        {
          FT_UFast count, count1 = cf2_stack_count( opStack );
          FT_UFast idx = 0;
          count = count1 & ~2U;
          idx += count1 - count;
          do { } while ( 0 );
          while ( idx < count )
          {
            CF2_F16Dot16 x1, y1, x2, y2, x3, y3;
            if ( ( count - idx ) & 1 )
            {
              x1 = (FT_Int32)( (FT_UInt32)(cf2_stack_getReal( opStack, idx )) + (FT_UInt32)(curX) );
              idx++;
            }
            else
              x1 = curX;
            y1 = (FT_Int32)( (FT_UInt32)(cf2_stack_getReal( opStack, idx + 0 )) + (FT_UInt32)(curY) );
            x2 = (FT_Int32)( (FT_UInt32)(cf2_stack_getReal( opStack, idx + 1 )) + (FT_UInt32)(x1) );
            y2 = (FT_Int32)( (FT_UInt32)(cf2_stack_getReal( opStack, idx + 2 )) + (FT_UInt32)(y1) );
            x3 = x2;
            y3 = (FT_Int32)( (FT_UInt32)(cf2_stack_getReal( opStack, idx + 3 )) + (FT_UInt32)(y2) );
            cf2_glyphpath_curveTo( &glyphPath, x1, y1, x2, y2, x3, y3 );
            curX = x3;
            curY = y3;
            idx += 4;
          }
          cf2_stack_clear( opStack );
        }
        continue;
      case cf2_cmdHHCURVETO:
        {
          FT_UFast count, count1 = cf2_stack_count( opStack );
          FT_UFast idx = 0;
          count = count1 & ~2U;
          idx += count1 - count;
          do { } while ( 0 );
          while ( idx < count )
          {
            CF2_F16Dot16 x1, y1, x2, y2, x3, y3;
            if ( ( count - idx ) & 1 )
            {
              y1 = (FT_Int32)( (FT_UInt32)(cf2_stack_getReal( opStack, idx )) + (FT_UInt32)(curY) );
              idx++;
            }
            else
              y1 = curY;
            x1 = (FT_Int32)( (FT_UInt32)(cf2_stack_getReal( opStack, idx + 0 )) + (FT_UInt32)(curX) );
            x2 = (FT_Int32)( (FT_UInt32)(cf2_stack_getReal( opStack, idx + 1 )) + (FT_UInt32)(x1) );
            y2 = (FT_Int32)( (FT_UInt32)(cf2_stack_getReal( opStack, idx + 2 )) + (FT_UInt32)(y1) );
            x3 = (FT_Int32)( (FT_UInt32)(cf2_stack_getReal( opStack, idx + 3 )) + (FT_UInt32)(x2) );
            y3 = y2;
            cf2_glyphpath_curveTo( &glyphPath, x1, y1, x2, y2, x3, y3 );
            curX = x3;
            curY = y3;
            idx += 4;
          }
          cf2_stack_clear( opStack );
        }
        continue;
      case cf2_cmdVHCURVETO:
      case cf2_cmdHVCURVETO:
        {
          FT_UFast count, count1 = cf2_stack_count( opStack );
          FT_UFast idx = 0;
          FT_Bool alternate = ( (FT_Bool)( op1 == cf2_cmdHVCURVETO ) );
          count = count1 & ~2U;
          idx += count1 - count;
          do { } while ( 0 );
          while ( idx < count )
          {
            CF2_F16Dot16 x1, x2, x3, y1, y2, y3;
            if ( alternate )
            {
              x1 = (FT_Int32)( (FT_UInt32)(cf2_stack_getReal( opStack, idx + 0 )) + (FT_UInt32)(curX) );
              y1 = curY;
              x2 = (FT_Int32)( (FT_UInt32)(cf2_stack_getReal( opStack, idx + 1 )) + (FT_UInt32)(x1) );
              y2 = (FT_Int32)( (FT_UInt32)(cf2_stack_getReal( opStack, idx + 2 )) + (FT_UInt32)(y1) );
              y3 = (FT_Int32)( (FT_UInt32)(cf2_stack_getReal( opStack, idx + 3 )) + (FT_UInt32)(y2) );
              if ( count - idx == 5 )
              {
                x3 = (FT_Int32)( (FT_UInt32)(cf2_stack_getReal( opStack, idx + 4 )) + (FT_UInt32)(x2) );
                idx++;
              }
              else
                x3 = x2;
              alternate = 0;
            }
            else
            {
              x1 = curX;
              y1 = (FT_Int32)( (FT_UInt32)(cf2_stack_getReal( opStack, idx + 0 )) + (FT_UInt32)(curY) );
              x2 = (FT_Int32)( (FT_UInt32)(cf2_stack_getReal( opStack, idx + 1 )) + (FT_UInt32)(x1) );
              y2 = (FT_Int32)( (FT_UInt32)(cf2_stack_getReal( opStack, idx + 2 )) + (FT_UInt32)(y1) );
              x3 = (FT_Int32)( (FT_UInt32)(cf2_stack_getReal( opStack, idx + 3 )) + (FT_UInt32)(x2) );
              if ( count - idx == 5 )
              {
                y3 = (FT_Int32)( (FT_UInt32)(cf2_stack_getReal( opStack, idx + 4 )) + (FT_UInt32)(y2) );
                idx++;
              }
              else
                y3 = y2;
              alternate = 1;
            }
            cf2_glyphpath_curveTo( &glyphPath, x1, y1, x2, y2, x3, y3 );
            curX = x3;
            curY = y3;
            idx += 4;
          }
          cf2_stack_clear( opStack );
        }
        continue;
      case cf2_cmdEXTENDEDNMBR:
        {
          FT_Fast v;
          FT_Fast byte1 = cf2_buf_readByte( charstring );
          FT_Fast byte2 = cf2_buf_readByte( charstring );
          v = (FT_Short)( ( byte1 << 8 ) |
                            byte2 );
          do { } while ( 0 );
          cf2_stack_pushInt( opStack, v );
        }
        continue;
      default:
        {
          if ( op1 <= 246 )
          {
            FT_Fast v;
            v = op1 - 139;
            do { } while ( 0 );
            cf2_stack_pushInt( opStack, v );
          }
          else if ( op1 <= 250 )
          {
            FT_Fast v;
            v = op1;
            v -= 247;
            v *= 256;
            v += cf2_buf_readByte( charstring );
            v += 108;
            do { } while ( 0 );
            cf2_stack_pushInt( opStack, v );
          }
          else if ( op1 <= 254 )
          {
            FT_Fast v;
            v = op1;
            v -= 251;
            v *= 256;
            v += cf2_buf_readByte( charstring );
            v = -v - 108;
            do { } while ( 0 );
            cf2_stack_pushInt( opStack, v );
          }
          else
          {
            CF2_F16Dot16 v;
            FT_UInt32 byte1 = (FT_UInt32)cf2_buf_readByte( charstring );
            FT_UInt32 byte2 = (FT_UInt32)cf2_buf_readByte( charstring );
            FT_UInt32 byte3 = (FT_UInt32)cf2_buf_readByte( charstring );
            FT_UInt32 byte4 = (FT_UInt32)cf2_buf_readByte( charstring );
            v = (CF2_F16Dot16)( ( byte1 << 24 ) |
                             ( byte2 << 16 ) |
                             ( byte3 << 8 ) |
                               byte4 );
            if ( font->isT1 )
            {
              if ( v > 32000 || v < -32000 )
              {
                if ( large_int )
                  do { } while ( 0 )
                                                                 ;
                else
                  large_int = 1;
              }
              do { } while ( 0 );
              cf2_stack_pushInt( opStack, (FT_Fast)v );
            }
            else
            {
              do { } while ( 0 );
              cf2_stack_pushFixed( opStack, v );
            }
          }
        }
        continue;
      }
      cf2_stack_clear( opStack );
    }
    do { } while ( 0 )
                                                        ;
  exit:
    cf2_setError( error, lastError );
    if ( *error )
      do { } while ( 0 );
    cf2_glyphpath_finalize( &glyphPath );
    cf2_arrstack_finalize( &vStemHintArray );
    cf2_arrstack_finalize( &hStemHintArray );
    cf2_arrstack_finalize( &subrStack );
    cf2_stack_free( opStack );
    do { } while ( 0 );
    return;
  }

