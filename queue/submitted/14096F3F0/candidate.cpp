// iblis: lang:c
// src/cff/cff.c of FreeType 2.9.1 (FreeType License, Copyright David Turner, Robert Wilhelm, Werner Lemberg and contributors), preprocessed and cut to what the function needs.
#define _CRT_SECURE_NO_WARNINGS
#include <stddef.h>
#include <limits.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <setjmp.h>
#include <stdarg.h>

typedef signed int FT_Int32;
typedef unsigned int FT_UInt32;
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
typedef struct FT_Data_
  {
    const FT_Byte* pointer;
    FT_Int length;
  } FT_Data;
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
typedef struct FT_ServiceCacheRec_
  {
    FT_Pointer service_POSTSCRIPT_FONT_NAME;
    FT_Pointer service_MULTI_MASTERS;
    FT_Pointer service_METRICS_VARIATIONS;
    FT_Pointer service_GLYPH_DICT;
    FT_Pointer service_PFR_METRICS;
    FT_Pointer service_WINFNT;
  } FT_ServiceCacheRec, *FT_ServiceCache;
typedef struct FT_IncrementalRec_* FT_Incremental;
typedef struct FT_Incremental_MetricsRec_
  {
    FT_Long bearing_x;
    FT_Long bearing_y;
    FT_Long advance;
    FT_Long advance_v;
  } FT_Incremental_MetricsRec;
typedef FT_Error
  (*FT_Incremental_GetGlyphDataFunc)( FT_Incremental incremental,
                                      FT_UInt glyph_index,
                                      FT_Data* adata );
typedef void
  (*FT_Incremental_FreeGlyphDataFunc)( FT_Incremental incremental,
                                       FT_Data* data );
typedef FT_Error
  (*FT_Incremental_GetGlyphMetricsFunc)
                      ( FT_Incremental incremental,
                        FT_UInt glyph_index,
                        FT_Bool vertical,
                        FT_Incremental_MetricsRec *ametrics );
typedef struct FT_Incremental_FuncsRec_
  {
    FT_Incremental_GetGlyphDataFunc get_glyph_data;
    FT_Incremental_FreeGlyphDataFunc free_glyph_data;
    FT_Incremental_GetGlyphMetricsFunc get_glyph_metrics;
  } FT_Incremental_FuncsRec;
typedef struct FT_Incremental_InterfaceRec_
  {
    const FT_Incremental_FuncsRec* funcs;
    FT_Incremental object;
  } FT_Incremental_InterfaceRec;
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
typedef PS_PrivateRec T1_Private;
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
typedef struct PS_FontExtraRec_
  {
    FT_UShort fs_type;
  } PS_FontExtraRec;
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
typedef TT_Face CFF_Face;
enum {
  CFF_Err_Unknown_File_Format = 0x02 + 0,
  CFF_Err_Invalid_File_Format = 0x03 + 0,
  CFF_Err_Invalid_Argument = 0x06 + 0,
  CFF_Err_Max };
typedef enum FT_Frame_Op_
  {
    ft_frame_end = 0,
    ft_frame_start = ( ( 1 << 2 ) | ( 0 << 1 ) | 0 ),
    ft_frame_byte = ( ( 2 << 2 ) | ( 0 << 1 ) | 0 ),
    ft_frame_schar = ( ( 2 << 2 ) | ( 0 << 1 ) | 1 ),
    ft_frame_ushort_be = ( ( 3 << 2 ) | ( 0 << 1 ) | 0 ),
    ft_frame_short_be = ( ( 3 << 2 ) | ( 0 << 1 ) | 1 ),
    ft_frame_ushort_le = ( ( 3 << 2 ) | ( 1 << 1 ) | 0 ),
    ft_frame_short_le = ( ( 3 << 2 ) | ( 1 << 1 ) | 1 ),
    ft_frame_ulong_be = ( ( 4 << 2 ) | ( 0 << 1 ) | 0 ),
    ft_frame_long_be = ( ( 4 << 2 ) | ( 0 << 1 ) | 1 ),
    ft_frame_ulong_le = ( ( 4 << 2 ) | ( 1 << 1 ) | 0 ),
    ft_frame_long_le = ( ( 4 << 2 ) | ( 1 << 1 ) | 1 ),
    ft_frame_uoff3_be = ( ( 5 << 2 ) | ( 0 << 1 ) | 0 ),
    ft_frame_off3_be = ( ( 5 << 2 ) | ( 0 << 1 ) | 1 ),
    ft_frame_uoff3_le = ( ( 5 << 2 ) | ( 1 << 1 ) | 0 ),
    ft_frame_off3_le = ( ( 5 << 2 ) | ( 1 << 1 ) | 1 ),
    ft_frame_bytes = ( ( 6 << 2 ) | ( 0 << 1 ) | 0 ),
    ft_frame_skip = ( ( 6 << 2 ) | ( 0 << 1 ) | 1 )
  } FT_Frame_Op;
typedef struct FT_Frame_Field_
  {
    FT_Byte value;
    FT_Byte size;
    FT_UShort offset;
  } FT_Frame_Field;
// noalias (non-original): link-time code generation knew that it keeps no pointer to the structure it fills
__declspec(noalias) FT_Error FT_Stream_ReadFields( FT_Stream stream, const FT_Frame_Field* fields, void* structure );   // 0x0000000140966C00
// iblis: differs this is the library's own prototype
// noalias (non-original): link-time code generation knew that it keeps no pointer to the locals it gets
__declspec(noalias) FT_Error cff_index_init( CFF_Index idx, FT_Stream stream, FT_Bool load, FT_Bool cff2 );   // 0x000000014096BE50
FT_String* cff_index_get_name( CFF_Font font, FT_UInt element );   // 0x000000014096C790
// iblis: differs this is the library's own prototype
FT_Error CFF_Load_FD_Select( CFF_FDSelect fdselect, FT_UInt num_glyphs, FT_Stream stream, FT_ULong offset );   // 0x000000014096C890
FT_Error cff_charset_load( CFF_Charset charset, FT_UInt num_glyphs, FT_Stream stream, FT_ULong base_offset, FT_ULong offset, FT_Bool invert );   // 0x000000014096CC30
FT_Error cff_vstore_load( CFF_VStoreRec* vstore, FT_Stream stream, FT_ULong base_offset, FT_ULong offset );   // 0x000000014096D2C0
FT_Error cff_encoding_load( CFF_Encoding encoding, CFF_Charset charset, FT_UInt num_glyphs, FT_Stream stream, FT_ULong base_offset, FT_ULong offset );   // 0x000000014096E5A0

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

FT_Error cff_index_load_offsets( CFF_Index idx );   // 0x000000014096C110
static __forceinline FT_Error
FT_Stream_Seek( FT_Stream  stream,
                FT_ULong   pos )
{
    FT_Error  error = FT_Err_Ok;

    if ( stream->read )
    {
      if ( stream->read( stream, pos, 0, 0 ) )
        error = FT_THROW( Invalid_Stream_Operation );
    }
    /* note that seeking to the first position after the file is valid */
    else if ( pos > stream->size )
      error = FT_THROW( Invalid_Stream_Operation );

    if ( !error )
      stream->pos = pos;

    return error;
}

static __forceinline FT_Error
FT_Stream_Skip( FT_Stream  stream,
                FT_Long    distance )
{
    if ( distance < 0 )
      return FT_THROW( Invalid_Stream_Operation );

    return FT_Stream_Seek( stream, stream->pos + (FT_ULong)distance );
}

static __forceinline FT_Char
FT_Stream_ReadChar( FT_Stream  stream,
                    FT_Error*  error )
{
    FT_Byte  result = 0;

    *error = FT_Err_Ok;

    if ( stream->read )
    {
      if ( stream->read( stream, stream->pos, &result, 1L ) != 1L )
        goto Fail;
    }
    else
    {
      if ( stream->pos < stream->size )
        result = stream->base[stream->pos];
      else
        goto Fail;
    }
    stream->pos++;

    return (FT_Char)result;

  Fail:
    *error = FT_THROW( Invalid_Stream_Operation );

    return 0;
}

static __forceinline FT_UShort
FT_Stream_ReadUShort( FT_Stream  stream,
                      FT_Error*  error )
{
    FT_Byte    reads[2];
    FT_Byte*   p      = 0;
    FT_UShort  result = 0;

    *error = FT_Err_Ok;

    if ( stream->pos + 1 < stream->size )
    {
      if ( stream->read )
      {
        if ( stream->read( stream, stream->pos, reads, 2L ) != 2L )
          goto Fail;

        p = reads;
      }
      else
        p = stream->base + stream->pos;

      if ( p )
        result = FT_NEXT_USHORT( p );
    }
    else
      goto Fail;

    stream->pos += 2;

    return result;

  Fail:
    *error = FT_THROW( Invalid_Stream_Operation );

    return 0;
}

static __forceinline void
ft_mem_free( FT_Memory    memory,
             const void*  P )
{
    if ( P )
      memory->free( memory, (void*)P );
}

static __forceinline FT_ULong
FT_Stream_Pos( FT_Stream  stream )
{
    return stream->pos;
}

static __forceinline void
FT_Stream_ReleaseFrame( FT_Stream stream,
                        FT_Byte** pbytes )
{
    if ( stream && stream->read )
    {
      FT_Memory memory = stream->memory;
      do { ft_mem_free( memory, (*pbytes) ); (*pbytes) = NULL; } while ( 0 );
    }
    *pbytes = NULL;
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

static __forceinline void
cff_index_done( CFF_Index idx )
{
    if ( idx->stream )
    {
      FT_Stream stream = idx->stream;
      FT_Memory memory = stream->memory;
      if ( idx->bytes )
        FT_Stream_ReleaseFrame( stream, &idx->bytes );
      do { ft_mem_free( memory, (idx->offsets) ); (idx->offsets) = NULL; } while ( 0 );
      memset( idx, 0, sizeof ( *(idx) ) );
    }
}

// noalias (non-original): link-time code generation knew that it keeps no pointer to the locals it gets
__declspec(noalias) FT_Error cff_index_get_pointers( CFF_Index idx, FT_Byte*** table, FT_Byte** pool, FT_ULong* pool_size );   // 0x000000014096C380

/* the same function, where link-time code generation put it into its caller */
static __forceinline FT_Error
cff_index_get_pointers_inlined( CFF_Index idx,
                        FT_Byte*** table,
                        FT_Byte** pool,
                        FT_ULong* pool_size )
{
    FT_Error error = FT_Err_Ok;
    FT_Memory memory = idx->stream->memory;
    FT_Byte** t = NULL;
    FT_Byte* new_bytes = NULL;
    FT_ULong new_size;
    *table = NULL;
    if ( !idx->offsets )
    {
      error = cff_index_load_offsets( idx );
      if ( error )
        goto Exit;
    }
    new_size = idx->data_size + idx->count;
    if ( idx->count > 0 &&
         !( ( t ) = ft_mem_realloc( memory, sizeof ( *( t ) ), 0, (FT_Long)( idx->count + 1 ), NULL, &error ), error != 0 ) &&
         ( !pool || !( ( new_bytes ) = ft_mem_alloc( memory, (FT_Long)( new_size ), &error ), error != 0 ) ) )
    {
      FT_ULong n, cur_offset;
      FT_ULong extra = 0;
      FT_Byte* org_bytes = idx->bytes;
      /* at this point, `idx->offsets' can't be NULL */
      cur_offset = idx->offsets[0] - 1;
      /* sanity check */
      if ( cur_offset != 0 )
      {
        cur_offset = 0;
      }
      if ( !pool )
        t[0] = org_bytes + cur_offset;
      else
        t[0] = new_bytes + cur_offset;
      for ( n = 1; n <= idx->count; n++ )
      {
        FT_ULong next_offset = idx->offsets[n] - 1;
        /* two sanity checks for invalid offset tables */
        if ( next_offset < cur_offset )
          next_offset = cur_offset;
        else if ( next_offset > idx->data_size )
          next_offset = idx->data_size;
        if ( !pool )
          t[n] = org_bytes + next_offset;
        else
        {
          t[n] = new_bytes + next_offset + extra;
          if ( next_offset != cur_offset )
          {
            memcpy( t[n - 1], org_bytes + cur_offset, t[n] - t[n - 1] );
            t[n][0] = '\0';
            t[n] += 1;
            extra++;
          }
        }
        cur_offset = next_offset;
      }
      *table = t;
      if ( pool )
        *pool = new_bytes;
      if ( pool_size )
        *pool_size = new_size;
    }
  Exit:
    return error;
}

typedef struct PS_FontInfoRec_* PS_FontInfo;
typedef struct PS_PrivateRec_* PS_Private;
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
typedef struct AFM_TrackKernRec_
  {
    FT_Int degree;
    FT_Fixed min_ptsize;
    FT_Fixed min_kern;
    FT_Fixed max_ptsize;
    FT_Fixed max_kern;
  } AFM_TrackKernRec, *AFM_TrackKern;
typedef struct AFM_KernPairRec_
  {
    FT_UInt index1;
    FT_UInt index2;
    FT_Int x;
    FT_Int y;
  } AFM_KernPairRec, *AFM_KernPair;
typedef struct AFM_FontInfoRec_
  {
    FT_Bool IsCIDFont;
    FT_BBox FontBBox;
    FT_Fixed Ascender;
    FT_Fixed Descender;
    AFM_TrackKern TrackKerns;
    FT_UInt NumTrackKern;
    AFM_KernPair KernPairs;
    FT_UInt NumKernPair;
  } AFM_FontInfoRec, *AFM_FontInfo;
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
typedef struct CFF_ParserRec_
  {
    FT_Library library;
    FT_Byte* start;
    FT_Byte* limit;
    FT_Byte* cursor;
    FT_Byte** stack;
    FT_Byte** top;
    FT_UInt stackSize;
    FT_UInt object_code;
    void* object;
    FT_UShort num_designs;
    FT_UShort num_axes;
  } CFF_ParserRec, *CFF_Parser;
typedef struct PS_DriverRec_
  {
    FT_DriverRec root;
    FT_UInt hinting_engine;
    FT_Bool no_stem_darkening;
    FT_Int darken_params[8];
    FT_Int32 random_seed;
  } PS_DriverRec, *PS_Driver;
typedef struct PS_TableRec_* PS_Table;
typedef struct PS_Table_FuncsRec_
  {
    FT_Error
    (*init)( PS_Table table,
             FT_Int count,
             FT_Memory memory );
    void
    (*done)( PS_Table table );
    FT_Error
    (*add)( PS_Table table,
            FT_Int idx,
            void* object,
            FT_UInt length );
    void
    (*release)( PS_Table table );
  } PS_Table_FuncsRec;
typedef struct PS_TableRec_
  {
    FT_Byte* block;
    FT_Offset cursor;
    FT_Offset capacity;
    FT_ULong init;
    FT_Int max_elems;
    FT_Int num_elems;
    FT_Byte** elements;
    FT_UInt* lengths;
    FT_Memory memory;
    PS_Table_FuncsRec funcs;
  } PS_TableRec;
typedef struct PS_ParserRec_* PS_Parser;
typedef struct T1_TokenRec_* T1_Token;
typedef struct T1_FieldRec_* T1_Field;
typedef enum T1_TokenType_
  {
    T1_TOKEN_TYPE_NONE = 0,
    T1_TOKEN_TYPE_ANY,
    T1_TOKEN_TYPE_STRING,
    T1_TOKEN_TYPE_ARRAY,
    T1_TOKEN_TYPE_KEY,
    T1_TOKEN_TYPE_MAX
  } T1_TokenType;
typedef struct T1_TokenRec_
  {
    FT_Byte* start;
    FT_Byte* limit;
    T1_TokenType type;
  } T1_TokenRec;
typedef enum T1_FieldType_
  {
    T1_FIELD_TYPE_NONE = 0,
    T1_FIELD_TYPE_BOOL,
    T1_FIELD_TYPE_INTEGER,
    T1_FIELD_TYPE_FIXED,
    T1_FIELD_TYPE_FIXED_1000,
    T1_FIELD_TYPE_STRING,
    T1_FIELD_TYPE_KEY,
    T1_FIELD_TYPE_BBOX,
    T1_FIELD_TYPE_MM_BBOX,
    T1_FIELD_TYPE_INTEGER_ARRAY,
    T1_FIELD_TYPE_FIXED_ARRAY,
    T1_FIELD_TYPE_CALLBACK,
    T1_FIELD_TYPE_MAX
  } T1_FieldType;
typedef enum T1_FieldLocation_
  {
    T1_FIELD_LOCATION_CID_INFO,
    T1_FIELD_LOCATION_FONT_DICT,
    T1_FIELD_LOCATION_FONT_EXTRA,
    T1_FIELD_LOCATION_FONT_INFO,
    T1_FIELD_LOCATION_PRIVATE,
    T1_FIELD_LOCATION_BBOX,
    T1_FIELD_LOCATION_LOADER,
    T1_FIELD_LOCATION_FACE,
    T1_FIELD_LOCATION_BLEND,
    T1_FIELD_LOCATION_MAX
  } T1_FieldLocation;
typedef void
  (*T1_Field_ParseFunc)( FT_Face face,
                         FT_Pointer parser );
typedef struct T1_FieldRec_
  {
    const char* ident;
    T1_FieldLocation location;
    T1_FieldType type;
    T1_Field_ParseFunc reader;
    FT_UInt offset;
    FT_Byte size;
    FT_UInt array_max;
    FT_UInt count_offset;
    FT_UInt dict;
  } T1_FieldRec;
typedef struct PS_Parser_FuncsRec_
  {
    void
    (*init)( PS_Parser parser,
             FT_Byte* base,
             FT_Byte* limit,
             FT_Memory memory );
    void
    (*done)( PS_Parser parser );
    void
    (*skip_spaces)( PS_Parser parser );
    void
    (*skip_PS_token)( PS_Parser parser );
    FT_Long
    (*to_int)( PS_Parser parser );
    FT_Fixed
    (*to_fixed)( PS_Parser parser,
                 FT_Int power_ten );
    FT_Error
    (*to_bytes)( PS_Parser parser,
                 FT_Byte* bytes,
                 FT_Offset max_bytes,
                 FT_ULong* pnum_bytes,
                 FT_Bool delimiters );
    FT_Int
    (*to_coord_array)( PS_Parser parser,
                       FT_Int max_coords,
                       FT_Short* coords );
    FT_Int
    (*to_fixed_array)( PS_Parser parser,
                       FT_Int max_values,
                       FT_Fixed* values,
                       FT_Int power_ten );
    void
    (*to_token)( PS_Parser parser,
                 T1_Token token );
    void
    (*to_token_array)( PS_Parser parser,
                       T1_Token tokens,
                       FT_UInt max_tokens,
                       FT_Int* pnum_tokens );
    FT_Error
    (*load_field)( PS_Parser parser,
                   const T1_Field field,
                   void** objects,
                   FT_UInt max_objects,
                   FT_ULong* pflags );
    FT_Error
    (*load_field_table)( PS_Parser parser,
                         const T1_Field field,
                         void** objects,
                         FT_UInt max_objects,
                         FT_ULong* pflags );
  } PS_Parser_FuncsRec;
typedef struct PS_ParserRec_
  {
    FT_Byte* cursor;
    FT_Byte* base;
    FT_Byte* limit;
    FT_Error error;
    FT_Memory memory;
    PS_Parser_FuncsRec funcs;
  } PS_ParserRec;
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
typedef struct CFF_Decoder_Zone_
  {
    FT_Byte* base;
    FT_Byte* limit;
    FT_Byte* cursor;
  } CFF_Decoder_Zone;
typedef struct CFF_Decoder_
  {
    CFF_Builder builder;
    CFF_Font cff;
    FT_Fixed stack[48 + 1];
    FT_Fixed* top;
    CFF_Decoder_Zone zones[16 + 1];
    CFF_Decoder_Zone* zone;
    FT_Int flex_state;
    FT_Int num_flex_vectors;
    FT_Vector flex_vectors[7];
    FT_Pos glyph_width;
    FT_Pos nominal_width;
    FT_Bool read_width;
    FT_Bool width_only;
    FT_Int num_hints;
    FT_Fixed buildchar[32];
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
    CFF_SubFont current_subfont;
    CFF_Decoder_Get_Glyph_Callback get_glyph_callback;
    CFF_Decoder_Free_Glyph_Callback free_glyph_callback;
  } CFF_Decoder;
typedef struct CFF_Decoder_FuncsRec_
  {
    void
    (*init)( CFF_Decoder* decoder,
             TT_Face face,
             CFF_Size size,
             CFF_GlyphSlot slot,
             FT_Bool hinting,
             FT_Render_Mode hint_mode,
             CFF_Decoder_Get_Glyph_Callback get_callback,
             CFF_Decoder_Free_Glyph_Callback free_callback );
    FT_Error
    (*prepare)( CFF_Decoder* decoder,
                CFF_Size size,
                FT_UInt glyph_index );
    FT_Error
    (*parse_charstrings)( PS_Decoder* decoder,
                          FT_Byte* charstring_base,
                          FT_ULong charstring_len );
  } CFF_Decoder_FuncsRec;
typedef struct AFM_ParserRec_* AFM_Parser;
typedef struct AFM_Parser_FuncsRec_
  {
    FT_Error
    (*init)( AFM_Parser parser,
             FT_Memory memory,
             FT_Byte* base,
             FT_Byte* limit );
    void
    (*done)( AFM_Parser parser );
    FT_Error
    (*parse)( AFM_Parser parser );
  } AFM_Parser_FuncsRec;
typedef struct AFM_StreamRec_* AFM_Stream;
typedef struct AFM_ParserRec_
  {
    FT_Memory memory;
    AFM_Stream stream;
    AFM_FontInfo FontInfo;
    FT_Int
    (*get_index)( const char* name,
                  FT_Offset len,
                  void* user_data );
    void* user_data;
  } AFM_ParserRec;
typedef const struct T1_CMap_ClassesRec_* T1_CMap_Classes;
typedef struct T1_CMap_ClassesRec_
  {
    FT_CMap_Class standard;
    FT_CMap_Class expert;
    FT_CMap_Class custom;
    FT_CMap_Class unicode;
  } T1_CMap_ClassesRec;
typedef struct PSAux_ServiceRec_
  {
    const PS_Table_FuncsRec* ps_table_funcs;
    const PS_Parser_FuncsRec* ps_parser_funcs;
    const T1_Builder_FuncsRec* t1_builder_funcs;
    const T1_Decoder_FuncsRec* t1_decoder_funcs;
    void
    (*t1_decrypt)( FT_Byte* buffer,
                   FT_Offset length,
                   FT_UShort seed );
    FT_UInt32
    (*cff_random)( FT_UInt32 r );
    void
    (*ps_decoder_init)( PS_Decoder* ps_decoder,
                        void* decoder,
                        FT_Bool is_t1 );
    void
    (*t1_make_subfont)( FT_Face face,
                        PS_Private priv,
                        CFF_SubFont subfont );
    T1_CMap_Classes t1_cmap_classes;
    const AFM_Parser_FuncsRec* afm_parser_funcs;
    const CFF_Decoder_FuncsRec* cff_decoder_funcs;
  } PSAux_ServiceRec, *PSAux_Service;
FT_Error cff_parser_run( CFF_Parser parser, FT_Byte* start, FT_Byte* limit );   // 0x000000014096BA90
// iblis: differs this is the library's own prototype
FT_Error cff_load_private_dict( CFF_Font font, CFF_SubFont subfont, FT_UInt lenNDV, FT_Fixed* NDV );   // 0x000000014096EBA0
// iblis: differs this is the library's own prototype
FT_Error sub_0000000140966AE0(FT_Stream stream, FT_ULong count);   // 0x0000000140966AE0
// iblis: differs this is the library's own prototype
#define FT_Stream_EnterFrame sub_0000000140966AE0
static __forceinline FT_Error
FT_Stream_ExtractFrame( FT_Stream  stream,
                        FT_ULong   count,
                        FT_Byte**  pbytes )
{
    FT_Error  error;

    error = FT_Stream_EnterFrame( stream, count );
    if ( !error )
    {
      *pbytes = (FT_Byte*)stream->cursor;

      /* equivalent to FT_Stream_ExitFrame(), with no memory block release */
      stream->cursor = 0;
      stream->limit  = 0;
    }

    return error;
}
static __forceinline void
FT_Stream_ExitFrame( FT_Stream  stream )
{
    if ( stream->read )
    {
      FT_Memory  memory = stream->memory;

      ft_mem_free( memory, stream->base );
      stream->base = NULL;
    }

    stream->cursor = 0;
    stream->limit  = 0;
}
static __forceinline void
cff_index_forget_element( CFF_Index idx,
                          FT_Byte** pbytes )
{
    if ( idx->bytes == 0 )
    {
      FT_Stream stream = idx->stream;
      FT_Stream_ReleaseFrame( stream, pbytes );
    }
}
static __forceinline FT_Error
cff_parser_init( CFF_Parser parser,
                 FT_UInt code,
                 void* object,
                 FT_Library library,
                 FT_UInt stackSize,
                 FT_UShort num_designs,
                 FT_UShort num_axes )
{
    FT_Memory memory = library->memory; /* for FT_NEW_ARRAY */
    FT_Error error; /* for FT_NEW_ARRAY */
    memset( parser, 0, sizeof ( *(parser) ) );
    parser->object_code = code;
    parser->object = object;
    parser->library = library;
    parser->num_designs = num_designs;
    parser->num_axes = num_axes;
    /* allocate the stack buffer */
    if ( ( ( parser->stack ) = ft_mem_realloc( memory, sizeof ( *( parser->stack ) ), 0, (FT_Long)( stackSize ), NULL, &error ), error != 0 ) )
    {
      do { ft_mem_free( memory, (parser->stack) ); (parser->stack) = NULL; } while ( 0 );
      goto Exit;
    }
    parser->stackSize = stackSize;
    parser->top = parser->stack; /* empty stack */
  Exit:
    return error;
}
static __forceinline void
cff_parser_done( CFF_Parser parser )
{
    FT_Memory memory = parser->library->memory; /* for FT_FREE */
    do { ft_mem_free( memory, (parser->stack) ); (parser->stack) = NULL; } while ( 0 );
}
FT_Error sub_0000000140966A60(FT_Stream stream, FT_ULong pos, FT_Byte* buffer, FT_ULong count);   // 0x0000000140966A60
// iblis: differs FreeType FT_Stream_ReadAt; this unit names the stream record FT_StreamRec_FT
#define FT_SET_ERROR(expression) ((error = (expression)) != 0)
static __forceinline FT_Error FT_Stream_Read(FT_Stream stream, FT_Byte* buffer, FT_ULong count)
{
    return sub_0000000140966A60(stream, stream->pos, buffer, count);
}
#define FT_STREAM_SEEK(position) FT_SET_ERROR(FT_Stream_Seek(stream, position))
#define FT_STREAM_READ(buffer, count) FT_SET_ERROR(FT_Stream_Read(stream, (FT_Byte*)(buffer), count))
#define FT_FRAME_EXTRACT(size, bytes) FT_SET_ERROR(FT_Stream_ExtractFrame(stream, (FT_ULong)(size), (FT_Byte**)(void*)&(bytes)))
static __forceinline FT_ULong cff_index_read_offset(CFF_Index idx, FT_Error* errorp)
{
    FT_Error error;
    FT_Stream stream = idx->stream;
    FT_Byte tmp[4];
    FT_ULong result = 0;

    if (!FT_STREAM_READ(tmp, idx->off_size))
    {
        FT_Int nn;

        for (nn = 0; nn < idx->off_size; nn++)
            result = (result << 8) | tmp[nn];
    }

    *errorp = error;
    return result;
}
// 0x000000014096C560
static __declspec(noinline) FT_Error cff_index_access_element(CFF_Index idx, FT_UInt element, FT_Byte** pbytes, FT_ULong* pbyte_len)
{
    FT_Error error = 0;

    if (idx && idx->count > element)
    {
        FT_Stream stream = idx->stream;
        FT_ULong off1, off2 = 0;

        if (!idx->offsets)
        {
            FT_ULong pos = element * idx->off_size;

            if (FT_STREAM_SEEK(idx->start + idx->hdr_size + pos))
                goto Exit;

            off1 = cff_index_read_offset(idx, &error);
            if (error)
                goto Exit;

            if (off1 != 0)
            {
                do
                {
                    element++;
                    off2 = cff_index_read_offset(idx, &error);

                } while (off2 == 0 && element < idx->count);
            }
        }
        else
        {
            off1 = idx->offsets[element];
            if (off1)
            {
                do
                {
                    element++;
                    off2 = idx->offsets[element];

                } while (off2 == 0 && element < idx->count);
            }
        }

        if (off2 > stream->size + 1 ||
            idx->data_offset > stream->size - off2 + 1)
        {
            off2 = stream->size - idx->data_offset + 1;
        }

        if (off1 && off2 > off1)
        {
            *pbyte_len = off2 - off1;

            if (idx->bytes)
            {
                *pbytes = idx->bytes + off1 - 1;
            }
            else
            {
                if (FT_STREAM_SEEK(idx->data_offset + off1 - 1) ||
                    FT_FRAME_EXTRACT(off2 - off1, *pbytes))
                    goto Exit;
            }
        }
        else
        {
            *pbytes = 0;
            *pbyte_len = 0;
        }
    }
    else
        error = 6;

Exit:
    return error;
}

// 0x000000014096EDE0
static __declspec(noinline) FT_Error cff_subfont_load( CFF_SubFont subfont, CFF_Index idx, FT_UInt font_index, FT_Stream stream, FT_ULong base_offset, FT_UInt code, CFF_Font font, CFF_Face face ) {
    FT_Error error;
    CFF_ParserRec parser;
    FT_Byte* dict = ((void *)0);
    FT_ULong dict_len;
    CFF_FontRecDict top = &subfont->font_dict;
    CFF_Private priv = &subfont->private_dict;
    PSAux_Service psaux = (PSAux_Service)face->psaux;
    FT_Bool cff2 = ( (FT_Bool)( code == 0x3000 || code == 0x4000 ) );
    FT_UInt stackSize = cff2 ? 513
                              : 96;
    error = cff_parser_init( &parser,
                             code,
                             &subfont->font_dict,
                             font->library,
                             stackSize,
                             0,
                             0 );
    if ( error )
      goto Exit;
    memset( top, 0, (FT_Offset)(sizeof ( *(top) )) );
    top->underline_position = -( 100L << 16 );
    top->underline_thickness = 50L << 16;
    top->charstring_type = 2;
    top->font_matrix.xx = 0x10000L;
    top->font_matrix.yy = 0x10000L;
    top->cid_count = 8720;
    top->version = 0xFFFFU;
    top->notice = 0xFFFFU;
    top->copyright = 0xFFFFU;
    top->full_name = 0xFFFFU;
    top->family_name = 0xFFFFU;
    top->weight = 0xFFFFU;
    top->embedded_postscript = 0xFFFFU;
    top->cid_registry = 0xFFFFU;
    top->cid_ordering = 0xFFFFU;
    top->cid_font_name = 0xFFFFU;
    top->maxstack = cff2 ? 513 : 48;
    if ( idx->count )
      error = cff_index_access_element( idx, font_index, &dict, &dict_len );
    else
    {
      if ( ( ( error = (FT_Stream_Seek( stream, (FT_ULong)(idx->data_offset) )) ) != 0 ) ||
           ( ( error = ((FT_Stream_ExtractFrame( stream, (FT_ULong)(idx->data_size), (FT_Byte**)&(dict) ))) ) != 0 ) )
        goto Exit;
      dict_len = idx->data_size;
    }
    if ( !error )
    {
      do { } while ( 0 );
      error = cff_parser_run( &parser, dict, dict + dict_len );
    }
    if ( idx->count )
      cff_index_forget_element( idx, &dict );
    else
      (FT_Stream_ReleaseFrame( stream, (FT_Byte**)&(dict) ));
    if ( error )
      goto Exit;
    if ( top->cid_registry != 0xFFFFU )
      goto Exit;
    error = cff_load_private_dict( font, subfont, 0, 0 );
    if ( error )
      goto Exit;
    if ( !cff2 )
    {
      if ( face->root.internal->random_seed == -1 )
      {
        PS_Driver driver = (PS_Driver)( (FT_Face)(face) )->driver;
        subfont->random = (FT_UInt32)driver->random_seed;
        if ( driver->random_seed )
        {
          do
          {
            driver->random_seed =
              (FT_Int32)psaux->cff_random( (FT_UInt32)driver->random_seed );
          } while ( driver->random_seed < 0 );
        }
      }
      else
      {
        subfont->random = (FT_UInt32)face->root.internal->random_seed;
        if ( face->root.internal->random_seed )
        {
          do
          {
            face->root.internal->random_seed =
              (FT_Int32)psaux->cff_random(
                (FT_UInt32)face->root.internal->random_seed );
          } while ( face->root.internal->random_seed < 0 );
        }
      }
      if ( !subfont->random )
        subfont->random = (FT_UInt32)priv->initial_random_seed;
    }
    if ( priv->local_subrs_offset )
    {
      if ( ( ( error = (FT_Stream_Seek( stream, (FT_ULong)(base_offset + top->private_offset + priv->local_subrs_offset) )) ) != 0 ) )
        goto Exit;
      error = cff_index_init( &subfont->local_subrs_index, stream, 1, cff2 );
      if ( error )
        goto Exit;
      error = cff_index_get_pointers_inlined( &subfont->local_subrs_index,
                                      &subfont->local_subrs, ((void *)0), ((void *)0) );
      if ( error )
        goto Exit;
    }
  Exit:
    cff_parser_done( &parser );
    return error;
  }

// 0x000000014096F3F0
FT_Error sub_000000014096F3F0( FT_Library library, FT_Stream stream, FT_Int face_index, CFF_Font font, CFF_Face face, FT_Bool pure_cff, FT_Bool cff2 ) {
    static const FT_Frame_Field cff_header_fields[] =
    {
      { ft_frame_start, 0, 3 },
        { ft_frame_byte, (FT_Byte)sizeof ( ((CFF_FontRec*)0)->version_major ), (FT_UShort)( ((size_t)&(((CFF_FontRec*)0)->version_major)) ) },
        { ft_frame_byte, (FT_Byte)sizeof ( ((CFF_FontRec*)0)->version_minor ), (FT_UShort)( ((size_t)&(((CFF_FontRec*)0)->version_minor)) ) },
        { ft_frame_byte, (FT_Byte)sizeof ( ((CFF_FontRec*)0)->header_size ), (FT_UShort)( ((size_t)&(((CFF_FontRec*)0)->header_size)) ) },
      { ft_frame_end, 0, 0 }
    };
    FT_Error error;
    FT_Memory memory = stream->memory;
    FT_ULong base_offset;
    CFF_FontRecDict dict;
    CFF_IndexRec string_index;
    FT_UInt subfont_index;
    memset( font, 0, (FT_Offset)(sizeof ( *(font) )) );
    memset( &string_index, 0, (FT_Offset)(sizeof ( *(&string_index) )) );
    dict = &font->top_font.font_dict;
    base_offset = FT_Stream_Pos( stream );
    font->library = library;
    font->stream = stream;
    font->memory = memory;
    font->cff2 = cff2;
    font->base_offset = base_offset;
    if ( ( ( error = (FT_Stream_ReadFields( stream, cff_header_fields, font )) ) != 0 ) )
      goto Exit;
    if ( cff2 )
    {
      if ( font->version_major != 2 ||
           font->header_size < 5 )
      {
        do { } while ( 0 );
        error = CFF_Err_Unknown_File_Format;
        goto Exit;
      }
      if ( ( font->top_dict_length = (FT_UShort)FT_Stream_ReadUShort( stream, &error ), error != FT_Err_Ok ) )
        goto Exit;
    }
    else
    {
      FT_Byte absolute_offset;
      if ( ( absolute_offset = (FT_Byte)FT_Stream_ReadChar( stream, &error ), error != FT_Err_Ok ) )
        goto Exit;
      if ( font->version_major != 1 ||
           font->header_size < 4 ||
           absolute_offset > 4 )
      {
        do { } while ( 0 );
        error = CFF_Err_Unknown_File_Format;
        goto Exit;
      }
    }
    if ( ( ( error = (FT_Stream_Seek( stream, (FT_ULong)(base_offset + font->header_size) )) ) != 0 ) )
    {
      if ( pure_cff )
      {
        do { } while ( 0 );
        error = CFF_Err_Unknown_File_Format;
      }
      goto Exit;
    }
    if ( cff2 )
    {
      memset( &font->font_dict_index, 0, (FT_Offset)(sizeof ( *(&font->font_dict_index) )) );
      font->font_dict_index.data_offset = FT_Stream_Pos( stream );
      font->font_dict_index.data_size = font->top_dict_length;
      if ( ( ( error = (FT_Stream_Skip( stream, (FT_Long)(font->top_dict_length) )) ) != 0 ) )
        goto Exit;
      if ( ( ( error = (cff_index_init( &font->global_subrs_index, stream, 1, cff2 )) ) != 0 ) )
        goto Exit;
    }
    else
    {
      if ( ( ( error = (cff_index_init( &font->name_index, stream, 0, cff2 )) ) != 0 ) )
      {
        if ( pure_cff )
        {
          do { } while ( 0 );
          error = CFF_Err_Unknown_File_Format;
        }
        goto Exit;
      }
      if ( font->name_index.count > 1 &&
           font->name_index.data_size < font->name_index.count )
      {
        error = pure_cff ? CFF_Err_Unknown_File_Format
                         : CFF_Err_Invalid_File_Format;
        goto Exit;
      }
      if ( ( ( error = (cff_index_init( &font->font_dict_index, stream, 0, cff2 )) ) != 0 ) ||
           ( ( error = (cff_index_init( &string_index, stream, 1, cff2 )) ) != 0 ) ||
           ( ( error = (cff_index_init( &font->global_subrs_index, stream, 1, cff2 )) ) != 0 ) ||
           ( ( error = (cff_index_get_pointers( &string_index, &font->strings, &font->string_pool, &font->string_pool_size )) ) != 0 ) )
        goto Exit;
      if ( font->name_index.count > font->font_dict_index.count )
      {
        do { } while ( 0 );
        error = CFF_Err_Invalid_File_Format;
        goto Exit;
      }
    }
    font->num_strings = string_index.count;
    if ( pure_cff )
    {
      subfont_index = (FT_UInt)( face_index & 0xFFFF );
      if ( face_index > 0 && subfont_index >= font->name_index.count )
      {
        do { } while ( 0 );
        error = CFF_Err_Invalid_Argument;
        goto Exit;
      }
      font->num_faces = font->name_index.count;
    }
    else
    {
      subfont_index = 0;
      if ( font->name_index.count > 1 )
      {
        do { } while ( 0 );
        error = CFF_Err_Invalid_File_Format;
        goto Exit;
      }
    }
    if ( face_index < 0 )
      goto Exit;
    do { } while ( 0 );
    error = cff_subfont_load( &font->top_font,
                              &font->font_dict_index,
                              subfont_index,
                              stream,
                              base_offset,
                              cff2 ? 0x3000 : 0x1000,
                              font,
                              face );
    if ( error )
      goto Exit;
    if ( ( ( error = (FT_Stream_Seek( stream, (FT_ULong)(base_offset + dict->charstrings_offset) )) ) != 0 ) )
      goto Exit;
    error = cff_index_init( &font->charstrings_index, stream, 0, cff2 );
    if ( error )
      goto Exit;
    if ( dict->cid_registry != 0xFFFFU ||
         cff2 )
    {
      CFF_IndexRec fd_index;
      CFF_SubFont sub = ((void *)0);
      FT_UInt idx;
      error = cff_vstore_load( &font->vstore,
                               stream,
                               base_offset,
                               dict->vstore_offset );
      if ( error )
        goto Exit;
      if ( ( ( error = (FT_Stream_Seek( stream, (FT_ULong)(base_offset + dict->cid_fd_array_offset) )) ) != 0 ) )
        goto Exit;
      error = cff_index_init( &fd_index, stream, 0, cff2 );
      if ( error )
        goto Exit;
      if ( fd_index.count > 256 )
      {
        do { } while ( 0 );
        goto Fail_CID;
      }
      font->num_subfonts = fd_index.count;
      if ( ( ((sub) = (ft_mem_realloc( memory, sizeof ( *(sub) ), 0, (FT_Long)(fd_index.count), ((void *)0), &error ))), error != 0 ) )
        goto Fail_CID;
      for ( idx = 0; idx < fd_index.count; idx++ )
        font->subfonts[idx] = sub + idx;
      for ( idx = 0; idx < fd_index.count; idx++ )
      {
        sub = font->subfonts[idx];
        do { } while ( 0 );
        error = cff_subfont_load( sub,
                                  &fd_index,
                                  idx,
                                  stream,
                                  base_offset,
                                  cff2 ? 0x4000
                                       : 0x1000,
                                  font,
                                  face );
        if ( error )
          goto Fail_CID;
      }
      if ( !cff2 || fd_index.count > 1 )
        error = CFF_Load_FD_Select( &font->fd_select,
                                    font->charstrings_index.count,
                                    stream,
                                    base_offset + dict->cid_fd_select_offset );
    Fail_CID:
      cff_index_done( &fd_index );
      if ( error )
        goto Exit;
    }
    else
      font->num_subfonts = 0;
    if ( dict->charstrings_offset == 0 )
    {
      do { } while ( 0 );
      error = CFF_Err_Invalid_File_Format;
      goto Exit;
    }
    font->num_glyphs = font->charstrings_index.count;
    error = cff_index_get_pointers_inlined( &font->global_subrs_index,
                                    &font->global_subrs, ((void *)0), ((void *)0) );
    if ( error )
      goto Exit;
    if ( !cff2 && font->num_glyphs > 0 )
    {
      FT_Bool invert = ( (FT_Bool)( dict->cid_registry != 0xFFFFU && pure_cff ) );
      error = cff_charset_load( &font->charset, font->num_glyphs, stream,
                                base_offset, dict->charset_offset, invert );
      if ( error )
        goto Exit;
      if ( dict->cid_registry == 0xFFFFU )
      {
        error = cff_encoding_load( &font->encoding,
                                   &font->charset,
                                   font->num_glyphs,
                                   stream,
                                   base_offset,
                                   dict->encoding_offset );
        if ( error )
          goto Exit;
      }
    }
    font->font_name = cff_index_get_name( font, subfont_index );
  Exit:
    cff_index_done( &string_index );
    return error;
  }

