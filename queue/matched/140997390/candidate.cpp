// iblis: lang:c
// src/truetype/truetype.c of FreeType 2.9.1 (FreeType License, Copyright David Turner, Robert Wilhelm, Werner Lemberg and contributors), preprocessed and cut to what the function needs.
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
typedef FT_UInt32 FT_Tag;
typedef char FT_String;
typedef signed short FT_Short;
typedef unsigned short FT_UShort;
typedef signed int FT_Int;
typedef unsigned int FT_UInt;
typedef signed long FT_Long;
typedef unsigned long FT_ULong;
typedef signed short FT_F2Dot14;
typedef signed long FT_F26Dot6;
typedef signed long FT_Fixed;
typedef int FT_Error;
typedef void* FT_Pointer;
typedef size_t FT_Offset;
typedef struct FT_UnitVector_
  {
    FT_F2Dot14 x;
    FT_F2Dot14 y;
  } FT_UnitVector;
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
typedef struct FT_Face_InternalRec_
  {
    FT_Matrix transform_matrix;
    FT_Vector transform_delta;
    FT_Int transform_flags;
    FT_ServiceCacheRec services;
    FT_Incremental_InterfaceRec* incremental_interface;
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
typedef struct TT_SBit_MetricsRec_
  {
    FT_UShort height;
    FT_UShort width;
    FT_Short horiBearingX;
    FT_Short horiBearingY;
    FT_UShort horiAdvance;
    FT_Short vertBearingX;
    FT_Short vertBearingY;
    FT_UShort vertAdvance;
  } TT_SBit_MetricsRec, *TT_SBit_Metrics;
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
typedef FT_Error
  (*TT_Init_Face_Func)( FT_Stream stream,
                        TT_Face face,
                        FT_Int face_index,
                        FT_Int num_params,
                        FT_Parameter* params );
typedef FT_Error
  (*TT_Load_Face_Func)( FT_Stream stream,
                        TT_Face face,
                        FT_Int face_index,
                        FT_Int num_params,
                        FT_Parameter* params );
typedef void
  (*TT_Done_Face_Func)( TT_Face face );
typedef FT_Error
  (*TT_Load_Any_Func)( TT_Face face,
                       FT_ULong tag,
                       FT_Long offset,
                       FT_Byte *buffer,
                       FT_ULong* length );
typedef FT_Error
  (*TT_Load_SBit_Image_Func)( TT_Face face,
                              FT_ULong strike_index,
                              FT_UInt glyph_index,
                              FT_UInt load_flags,
                              FT_Stream stream,
                              FT_Bitmap *amap,
                              TT_SBit_MetricsRec *ametrics );
typedef FT_Error
  (*TT_Set_SBit_Strike_Func)( TT_Face face,
                              FT_Size_Request req,
                              FT_ULong* astrike_index );
typedef FT_Error
  (*TT_Load_Strike_Metrics_Func)( TT_Face face,
                                  FT_ULong strike_index,
                                  FT_Size_Metrics* metrics );
typedef FT_Error
  (*TT_Get_PS_Name_Func)( TT_Face face,
                          FT_UInt idx,
                          FT_String** PSname );
typedef FT_Error
  (*TT_Load_Metrics_Func)( TT_Face face,
                           FT_Stream stream,
                           FT_Bool vertical );
typedef void
  (*TT_Get_Metrics_Func)( TT_Face face,
                          FT_Bool vertical,
                          FT_UInt gindex,
                          FT_Short* abearing,
                          FT_UShort* aadvance );
typedef FT_Error
  (*TT_Get_Name_Func)( TT_Face face,
                       FT_UShort nameid,
                       FT_String** name );
typedef FT_Bool
  (*TT_Get_Name_ID_Func)( TT_Face face,
                          FT_UShort nameid,
                          FT_Int *win,
                          FT_Int *apple );
typedef FT_Error
  (*TT_Load_Table_Func)( TT_Face face,
                         FT_Stream stream );
typedef void
  (*TT_Free_Table_Func)( TT_Face face );
typedef FT_Int
  (*TT_Face_GetKerningFunc)( TT_Face face,
                             FT_UInt left_glyph,
                             FT_UInt right_glyph );
typedef struct SFNT_Interface_
  {
    TT_Loader_GotoTableFunc goto_table;
    TT_Init_Face_Func init_face;
    TT_Load_Face_Func load_face;
    TT_Done_Face_Func done_face;
    FT_Module_Requester get_interface;
    TT_Load_Any_Func load_any;
    TT_Load_Table_Func load_head;
    TT_Load_Metrics_Func load_hhea;
    TT_Load_Table_Func load_cmap;
    TT_Load_Table_Func load_maxp;
    TT_Load_Table_Func load_os2;
    TT_Load_Table_Func load_post;
    TT_Load_Table_Func load_name;
    TT_Free_Table_Func free_name;
    TT_Load_Table_Func load_kern;
    TT_Load_Table_Func load_gasp;
    TT_Load_Table_Func load_pclt;
    TT_Load_Table_Func load_bhed;
    TT_Load_SBit_Image_Func load_sbit_image;
    TT_Get_PS_Name_Func get_psname;
    TT_Free_Table_Func free_psnames;
    TT_Face_GetKerningFunc get_kerning;
    TT_Load_Table_Func load_font_dir;
    TT_Load_Metrics_Func load_hmtx;
    TT_Load_Table_Func load_eblc;
    TT_Free_Table_Func free_eblc;
    TT_Set_SBit_Strike_Func set_sbit_strike;
    TT_Load_Strike_Metrics_Func load_strike_metrics;
    TT_Get_Metrics_Func get_metrics;
    TT_Get_Name_Func get_name;
    TT_Get_Name_ID_Func get_name_id;
  } SFNT_Interface;
typedef SFNT_Interface* SFNT_Service;
typedef FT_GlyphSlot TT_GlyphSlot;
typedef struct TT_GraphicsState_
  {
    FT_UShort rp0;
    FT_UShort rp1;
    FT_UShort rp2;
    FT_UnitVector dualVector;
    FT_UnitVector projVector;
    FT_UnitVector freeVector;
    FT_Long loop;
    FT_F26Dot6 minimum_distance;
    FT_Int round_state;
    FT_Bool auto_flip;
    FT_F26Dot6 control_value_cutin;
    FT_F26Dot6 single_width_cutin;
    FT_F26Dot6 single_width_value;
    FT_UShort delta_base;
    FT_UShort delta_shift;
    FT_Byte instruct_control;
    FT_Bool scan_control;
    FT_Int scan_type;
    FT_UShort gep0;
    FT_UShort gep1;
    FT_UShort gep2;
  } TT_GraphicsState;
typedef struct TT_CodeRange_
  {
    FT_Byte* base;
    FT_Long size;
  } TT_CodeRange;
typedef TT_CodeRange TT_CodeRangeTable[3];
typedef struct TT_DefRecord_
  {
    FT_Int range;
    FT_Long start;
    FT_Long end;
    FT_UInt opc;
    FT_Bool active;
    FT_Bool inline_delta;
    FT_ULong sph_fdef_flags;
  } TT_DefRecord, *TT_DefArray;
typedef struct TT_Size_Metrics_
  {
    FT_Long x_ratio;
    FT_Long y_ratio;
    FT_UShort ppem;
    FT_Long ratio;
    FT_Fixed scale;
    FT_F26Dot6 compensations[4];
    FT_Bool valid;
    FT_Bool rotated;
    FT_Bool stretched;
  } TT_Size_Metrics;
typedef struct TT_SizeRec_
  {
    FT_SizeRec root;
    FT_Size_Metrics* metrics;
    FT_Size_Metrics hinted_metrics;
    TT_Size_Metrics ttmetrics;
    FT_ULong strike_index;
    FT_Long point_size;
    FT_UInt num_function_defs;
    FT_UInt max_function_defs;
    TT_DefArray function_defs;
    FT_UInt num_instruction_defs;
    FT_UInt max_instruction_defs;
    TT_DefArray instruction_defs;
    FT_UInt max_func;
    FT_UInt max_ins;
    TT_CodeRangeTable codeRangeTable;
    TT_GraphicsState GS;
    FT_ULong cvt_size;
    FT_Long* cvt;
    FT_UShort storage_size;
    FT_Long* storage;
    TT_GlyphZoneRec twilight;
    TT_ExecContext context;
    FT_Error bytecode_ready;
    FT_Error cvt_ready;
  } TT_SizeRec;
typedef FT_F26Dot6
  (*TT_Round_Func)( TT_ExecContext exc,
                    FT_F26Dot6 distance,
                    FT_F26Dot6 compensation );
typedef void
  (*TT_Move_Func)( TT_ExecContext exc,
                   TT_GlyphZone zone,
                   FT_UShort point,
                   FT_F26Dot6 distance );
typedef FT_F26Dot6
  (*TT_Project_Func)( TT_ExecContext exc,
                      FT_Pos dx,
                      FT_Pos dy );
typedef FT_Long
  (*TT_Cur_Ppem_Func)( TT_ExecContext exc );
typedef FT_F26Dot6
  (*TT_Get_CVT_Func)( TT_ExecContext exc,
                      FT_ULong idx );
typedef void
  (*TT_Set_CVT_Func)( TT_ExecContext exc,
                      FT_ULong idx,
                      FT_F26Dot6 value );
typedef struct TT_CallRec_
  {
    FT_Int Caller_Range;
    FT_Long Caller_IP;
    FT_Long Cur_Count;
    TT_DefRecord *Def;
  } TT_CallRec, *TT_CallStack;
typedef struct TT_ExecContextRec_
  {
    TT_Face face;
    TT_Size size;
    FT_Memory memory;
    FT_Error error;
    FT_Long top;
    FT_Long stackSize;
    FT_Long* stack;
    FT_Long args;
    FT_Long new_top;
    TT_GlyphZoneRec zp0,
                       zp1,
                       zp2,
                       pts,
                       twilight;
    FT_Long pointSize;
    FT_Size_Metrics metrics;
    TT_Size_Metrics tt_metrics;
    TT_GraphicsState GS;
    FT_Int curRange;
    FT_Byte* code;
    FT_Long IP;
    FT_Long codeSize;
    FT_Byte opcode;
    FT_Int length;
    FT_Bool step_ins;
    FT_ULong cvtSize;
    FT_Long* cvt;
    FT_UInt glyphSize;
    FT_Byte* glyphIns;
    FT_UInt numFDefs;
    FT_UInt maxFDefs;
    TT_DefArray FDefs;
    FT_UInt numIDefs;
    FT_UInt maxIDefs;
    TT_DefArray IDefs;
    FT_UInt maxFunc;
    FT_UInt maxIns;
    FT_Int callTop,
                       callSize;
    TT_CallStack callStack;
    FT_UShort maxPoints;
    FT_Short maxContours;
    TT_CodeRangeTable codeRangeTable;
    FT_UShort storeSize;
    FT_Long* storage;
    FT_F26Dot6 period;
    FT_F26Dot6 phase;
    FT_F26Dot6 threshold;
    FT_Bool instruction_trap;
    TT_GraphicsState default_GS;
    FT_Bool is_composite;
    FT_Bool pedantic_hinting;
    FT_Long F_dot_P;
    TT_Round_Func func_round;
    TT_Project_Func func_project,
                       func_dualproj,
                       func_freeProj;
    TT_Move_Func func_move;
    TT_Move_Func func_move_orig;
    TT_Cur_Ppem_Func func_cur_ppem;
    TT_Get_CVT_Func func_read_cvt;
    TT_Set_CVT_Func func_write_cvt;
    TT_Set_CVT_Func func_move_cvt;
    FT_Bool grayscale;
    FT_Bool subpixel_hinting_lean;
    FT_Bool vertical_lcd_lean;
    FT_Bool backward_compatibility;
    FT_Bool iupx_called;
    FT_Bool iupy_called;
    FT_Bool grayscale_cleartype;
    FT_ULong loopcall_counter;
    FT_ULong loopcall_counter_max;
    FT_ULong neg_jump_counter;
    FT_ULong neg_jump_counter_max;
  } TT_ExecContextRec;
typedef struct GX_AVarCorrespondenceRec_
  {
    FT_Fixed fromCoord;
    FT_Fixed toCoord;
  } GX_AVarCorrespondenceRec_, *GX_AVarCorrespondence;
typedef struct GX_AVarSegmentRec_
  {
    FT_UShort pairCount;
    GX_AVarCorrespondence correspondence;
  } GX_AVarSegmentRec, *GX_AVarSegment;
typedef struct GX_ItemVarDataRec_
  {
    FT_UInt itemCount;
    FT_UInt regionIdxCount;
    FT_UInt* regionIndices;
    FT_Short* deltaSet;
  } GX_ItemVarDataRec, *GX_ItemVarData;
typedef struct GX_AxisCoordsRec_
  {
    FT_Fixed startCoord;
    FT_Fixed peakCoord;
    FT_Fixed endCoord;
  } GX_AxisCoordsRec, *GX_AxisCoords;
typedef struct GX_VarRegionRec_
  {
    GX_AxisCoords axisList;
  } GX_VarRegionRec, *GX_VarRegion;
typedef struct GX_ItemVarStoreRec_
  {
    FT_UInt dataCount;
    GX_ItemVarData varData;
    FT_UShort axisCount;
    FT_UInt regionCount;
    GX_VarRegion varRegionList;
  } GX_ItemVarStoreRec, *GX_ItemVarStore;
typedef struct GX_DeltaSetIdxMapRec_
  {
    FT_UInt mapCount;
    FT_UInt* outerIndex;
    FT_UInt* innerIndex;
  } GX_DeltaSetIdxMapRec, *GX_DeltaSetIdxMap;
typedef struct GX_HVVarTableRec_
  {
    GX_ItemVarStoreRec itemStore;
    GX_DeltaSetIdxMapRec widthMap;
  } GX_HVVarTableRec, *GX_HVVarTable;
typedef struct GX_ValueRec_
  {
    FT_ULong tag;
    FT_UShort outerIndex;
    FT_UShort innerIndex;
    FT_Short unmodified;
  } GX_ValueRec, *GX_Value;
typedef struct GX_MVarTableRec_
  {
    FT_UShort valueCount;
    GX_ItemVarStoreRec itemStore;
    GX_Value values;
  } GX_MVarTableRec, *GX_MVarTable;
typedef struct GX_BlendRec_
  {
    FT_UInt num_axis;
    FT_Fixed* coords;
    FT_Fixed* normalizedcoords;
    FT_MM_Var* mmvar;
    FT_Offset mmvar_len;
    FT_Fixed* normalized_stylecoords;
    FT_Bool avar_loaded;
    GX_AVarSegment avar_segment;
    FT_Bool hvar_loaded;
    FT_Bool hvar_checked;
    FT_Error hvar_error;
    GX_HVVarTable hvar_table;
    FT_Bool vvar_loaded;
    FT_Bool vvar_checked;
    FT_Error vvar_error;
    GX_HVVarTable vvar_table;
    GX_MVarTable mvar_table;
    FT_UInt tuplecount;
    FT_Fixed* tuplecoords;
    FT_UInt gv_glyphcnt;
    FT_ULong* glyphoffsets;
    FT_ULong gvar_size;
  } GX_BlendRec;
FT_Error load_sbit_image( TT_Size size, TT_GlyphSlot glyph, FT_UInt glyph_index, FT_Int32 load_flags );
void ft_var_load_avar( TT_Face face );   // 0x0000000140994950
// iblis: differs this is the library's own prototype
void ft_var_load_mvar( TT_Face face );   // 0x0000000140996510
// iblis: differs this is the library's own prototype
void ft_var_to_normalized( TT_Face face, FT_UInt num_coords, FT_Fixed* coords, FT_Fixed* normalized );   // 0x0000000140996FA0
// iblis: differs this is the library's own prototype
typedef struct GX_FVar_Head_
  {
    FT_Long version;
    FT_UShort offsetToData;
    FT_UShort axisCount;
    FT_UShort axisSize;
    FT_UShort instanceCount;
    FT_UShort instanceSize;
  } GX_FVar_Head;
typedef struct fvar_axis_
  {
    FT_ULong axisTag;
    FT_Fixed minValue;
    FT_Fixed defaultValue;
    FT_Fixed maxValue;
    FT_UShort flags;
    FT_UShort nameID;
  } GX_FVar_Axis;

#undef FT_THROW
#undef FT_SET_ERROR
#define FT_THROW( e ) FT_ERR_ ## e
#define FT_ERR_Invalid_Argument 0x06
#define FT_ERR_Array_Too_Large 0x0A
#define FT_ERR_Out_Of_Memory 0x40
#define FT_ERR_Invalid_Stream_Operation 0x55
FT_Error sub_0000000140966AE0(FT_Stream stream, FT_ULong count);   // 0x0000000140966AE0
// iblis: differs this is the library's own prototype
#define FT_Stream_EnterFrame sub_0000000140966AE0
#undef FT_NEXT_USHORT
#define FT_NEXT_USHORT( p ) ( p += 2, (FT_UShort)( ( (FT_UInt)(p)[-2] << 8 ) | (p)[-1] ) )
#undef FT_NEXT_ULONG
#define FT_NEXT_ULONG( p ) ( p += 4, ( (FT_UInt32)(p)[-4] << 24 ) | ( (FT_UInt32)(p)[-3] << 16 ) | ( (FT_UInt32)(p)[-2] << 8 ) | (p)[-1] )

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

static __forceinline FT_UShort
FT_Stream_GetUShort( FT_Stream  stream )
{
    FT_Byte*   p;
    FT_UShort  result;

    result         = 0;
    p              = stream->cursor;
    if ( p + 1 < stream->limit )
      result       = FT_NEXT_USHORT( p );
    stream->cursor = p;

    return result;
}

static __forceinline FT_ULong
FT_Stream_GetULong( FT_Stream  stream )
{
    FT_Byte*  p;
    FT_ULong  result;

    result         = 0;
    p              = stream->cursor;
    if ( p + 3 < stream->limit )
      result       = FT_NEXT_ULONG( p );
    stream->cursor = p;

    return result;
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

    if ( !error && block && size > 0 )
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
    if ( !error && block && new_count > cur_count )
      memset( (char*)block + cur_count * item_size, 0, (size_t)( ( new_count - cur_count ) * item_size ) );

    *p_error = error;
    return block;
}

// 0x0000000140997390
FT_Error sub_0000000140997390( TT_Face face, FT_MM_Var* *master ) {
    FT_Stream stream = face->root.stream;
    FT_Memory memory = face->root.memory;
    FT_ULong table_len;
    FT_Error error = FT_Err_Ok;
    FT_ULong fvar_start = 0;
    FT_UInt i, j;
    FT_MM_Var* mmvar = ((void *)0);
    FT_Fixed* next_coords;
    FT_Fixed* nsc;
    FT_String* next_name;
    FT_Var_Axis* a;
    FT_Fixed* c;
    FT_Var_Named_Style* ns;
    GX_FVar_Head fvar_head;
    FT_Bool usePsName = 0;
    FT_UInt num_instances;
    FT_UInt num_axes;
    FT_UShort* axis_flags;
    FT_Offset mmvar_size;
    FT_Offset axis_flags_size;
    FT_Offset axis_size;
    FT_Offset namedstyle_size;
    FT_Offset next_coords_size;
    FT_Offset next_name_size;
    FT_Bool need_init;
    static const FT_Frame_Field fvaraxis_fields[] =
    {
      { ft_frame_start, 0, 20 },
        { ft_frame_ulong_be, (FT_Byte)sizeof ( ((GX_FVar_Axis*)0)->axisTag ), (FT_UShort)( ((size_t)&(((GX_FVar_Axis*)0)->axisTag)) ) },
        { ft_frame_long_be, (FT_Byte)sizeof ( ((GX_FVar_Axis*)0)->minValue ), (FT_UShort)( ((size_t)&(((GX_FVar_Axis*)0)->minValue)) ) },
        { ft_frame_long_be, (FT_Byte)sizeof ( ((GX_FVar_Axis*)0)->defaultValue ), (FT_UShort)( ((size_t)&(((GX_FVar_Axis*)0)->defaultValue)) ) },
        { ft_frame_long_be, (FT_Byte)sizeof ( ((GX_FVar_Axis*)0)->maxValue ), (FT_UShort)( ((size_t)&(((GX_FVar_Axis*)0)->maxValue)) ) },
        { ft_frame_ushort_be, (FT_Byte)sizeof ( ((GX_FVar_Axis*)0)->flags ), (FT_UShort)( ((size_t)&(((GX_FVar_Axis*)0)->flags)) ) },
        { ft_frame_ushort_be, (FT_Byte)sizeof ( ((GX_FVar_Axis*)0)->nameID ), (FT_UShort)( ((size_t)&(((GX_FVar_Axis*)0)->nameID)) ) },
      { ft_frame_end, 0, 0 }
    };
    static const FT_Frame_Field fvar_fields[] =
    {
      { ft_frame_start, 0, 16 },
        { ft_frame_long_be, (FT_Byte)sizeof ( ((GX_FVar_Head*)0)->version ), (FT_UShort)( ((size_t)&(((GX_FVar_Head*)0)->version)) ) },
        { ft_frame_ushort_be, (FT_Byte)sizeof ( ((GX_FVar_Head*)0)->offsetToData ), (FT_UShort)( ((size_t)&(((GX_FVar_Head*)0)->offsetToData)) ) },
        { ft_frame_short_be, 0, 0 },
        { ft_frame_ushort_be, (FT_Byte)sizeof ( ((GX_FVar_Head*)0)->axisCount ), (FT_UShort)( ((size_t)&(((GX_FVar_Head*)0)->axisCount)) ) },
        { ft_frame_ushort_be, (FT_Byte)sizeof ( ((GX_FVar_Head*)0)->axisSize ), (FT_UShort)( ((size_t)&(((GX_FVar_Head*)0)->axisSize)) ) },
        { ft_frame_ushort_be, (FT_Byte)sizeof ( ((GX_FVar_Head*)0)->instanceCount ), (FT_UShort)( ((size_t)&(((GX_FVar_Head*)0)->instanceCount)) ) },
        { ft_frame_ushort_be, (FT_Byte)sizeof ( ((GX_FVar_Head*)0)->instanceSize ), (FT_UShort)( ((size_t)&(((GX_FVar_Head*)0)->instanceSize)) ) },
      { ft_frame_end, 0, 0 }
    };
    need_init = !face->blend;
    if ( need_init )
    {
      do { } while ( 0 );
      if ( ( ( error = (face->goto_table( face, (FT_Tag) ( ( (FT_ULong)'g' << 24 ) | ( (FT_ULong)'v' << 16 ) | ( (FT_ULong)'a' << 8 ) | (FT_ULong)'r' ), stream, &table_len )) ) != 0 ) )
      {
        if ( ( ( error = (face->goto_table( face, (FT_Tag) ( ( (FT_ULong)'C' << 24 ) | ( (FT_ULong)'F' << 16 ) | ( (FT_ULong)'F' << 8 ) | (FT_ULong)'2' ), stream, &table_len )) ) != 0 ) )
        {
          do { } while ( 0 );
          goto Exit;
        }
      }
      if ( ( ( error = (face->goto_table( face, (FT_Tag) ( ( (FT_ULong)'f' << 24 ) | ( (FT_ULong)'v' << 16 ) | ( (FT_ULong)'a' << 8 ) | (FT_ULong)'r' ), stream, &table_len )) ) != 0 ) )
      {
        do { } while ( 0 );
        goto Exit;
      }
      fvar_start = FT_Stream_Pos( stream );
      if ( ( ( error = (FT_Stream_ReadFields( stream, fvar_fields, &fvar_head )) ) != 0 ) )
        goto Exit;
      usePsName = ( (FT_Bool)( fvar_head.instanceSize == 6 + 4 * fvar_head.axisCount ) );
      do { } while ( 0 );
      do { } while ( 0 );
      if ( ( ((face->blend) = (ft_mem_alloc( memory, (FT_Long)(sizeof ( *(face->blend) )), &error ))), error != 0 ) )
        goto Exit;
      num_axes = fvar_head.axisCount;
      face->blend->num_axis = num_axes;
    }
    else
      num_axes = face->blend->num_axis;
    num_instances = (FT_UInt)face->root.style_flags >> 16;
    mmvar_size = ( ( (sizeof ( FT_MM_Var )) + sizeof (void*) - 1 ) & ~( sizeof (void*) - 1 ) );
    axis_flags_size = ( ( (num_axes * sizeof ( FT_UShort )) + sizeof (void*) - 1 ) & ~( sizeof (void*) - 1 ) );
    axis_size = ( ( (num_axes * sizeof ( FT_Var_Axis )) + sizeof (void*) - 1 ) & ~( sizeof (void*) - 1 ) );
    namedstyle_size = ( ( (num_instances * sizeof ( FT_Var_Named_Style )) + sizeof (void*) - 1 ) & ~( sizeof (void*) - 1 ) );
    next_coords_size = ( ( (num_instances * num_axes * sizeof ( FT_Fixed )) + sizeof (void*) - 1 ) & ~( sizeof (void*) - 1 ) );
    next_name_size = num_axes * 5;
    if ( need_init )
    {
      face->blend->mmvar_len = mmvar_size +
                               axis_flags_size +
                               axis_size +
                               namedstyle_size +
                               next_coords_size +
                               next_name_size;
      if ( ( ((mmvar) = (ft_mem_alloc( memory, (FT_Long)(face->blend->mmvar_len), &error ))), error != 0 ) )
        goto Exit;
      face->blend->mmvar = mmvar;
      mmvar->num_axis =
        num_axes;
      mmvar->num_designs =
        ~0U;
      mmvar->num_namedstyles =
        num_instances;
      axis_flags =
        (FT_UShort*)( (char*)mmvar + mmvar_size );
      mmvar->axis =
        (FT_Var_Axis*)( (char*)axis_flags + axis_flags_size );
      mmvar->namedstyle =
        (FT_Var_Named_Style*)( (char*)mmvar->axis + axis_size );
      next_coords = (FT_Fixed*)( (char*)mmvar->namedstyle +
                                 namedstyle_size );
      for ( i = 0; i < num_instances; i++ )
      {
        mmvar->namedstyle[i].coords = next_coords;
        next_coords += num_axes;
      }
      next_name = (FT_String*)( (char*)mmvar->namedstyle +
                                namedstyle_size + next_coords_size );
      for ( i = 0; i < num_axes; i++ )
      {
        mmvar->axis[i].name = next_name;
        next_name += 5;
      }
      if ( ( ( error = (FT_Stream_Seek( stream, (FT_ULong)(fvar_start + fvar_head.offsetToData) )) ) != 0 ) )
        goto Exit;
      a = mmvar->axis;
      for ( i = 0; i < num_axes; i++ )
      {
        GX_FVar_Axis axis_rec;
        if ( ( ( error = (FT_Stream_ReadFields( stream, fvaraxis_fields, &axis_rec )) ) != 0 ) )
          goto Exit;
        a->tag = axis_rec.axisTag;
        a->minimum = axis_rec.minValue;
        a->def = axis_rec.defaultValue;
        a->maximum = axis_rec.maxValue;
        a->strid = axis_rec.nameID;
        a->name[0] = (FT_String)( a->tag >> 24 );
        a->name[1] = (FT_String)( ( a->tag >> 16 ) & 0xFF );
        a->name[2] = (FT_String)( ( a->tag >> 8 ) & 0xFF );
        a->name[3] = (FT_String)( ( a->tag ) & 0xFF );
        a->name[4] = '\0';
        *axis_flags = axis_rec.flags;
        if ( a->minimum > a->def ||
             a->def > a->maximum )
        {
          a->minimum = a->def;
          a->maximum = a->def;
        }
        a++;
        axis_flags++;
      }
      do { } while ( 0 );
      if ( ( ((face->blend->normalized_stylecoords) = (ft_mem_realloc( memory, sizeof ( *(face->blend->normalized_stylecoords) ), 0, (FT_Long)(num_axes * num_instances), ((void *)0), &error ))), error != 0 ) )
        goto Exit;
      if ( fvar_head.instanceCount && !face->blend->avar_loaded )
      {
        FT_ULong offset = FT_Stream_Pos( stream );
        ft_var_load_avar( face );
        if ( ( ( error = (FT_Stream_Seek( stream, (FT_ULong)(offset) )) ) != 0 ) )
          goto Exit;
      }
      do { } while ( 0 );
      ns = mmvar->namedstyle;
      nsc = face->blend->normalized_stylecoords;
      for ( i = 0; i < fvar_head.instanceCount; i++, ns++ )
      {
        if ( ( ( error = ((FT_Stream_EnterFrame( stream, (FT_ULong)(( usePsName ? 6L : 4L ) + 4L * num_axes) ))) ) != 0 ) )
          goto Exit;
        ns->strid = ( (FT_UShort)FT_Stream_GetUShort( stream ) );
        (void) ( (FT_UShort)FT_Stream_GetUShort( stream ) );
        c = ns->coords;
        for ( j = 0; j < num_axes; j++, c++ )
          *c = ( (FT_Long)FT_Stream_GetULong( stream ) );
        if ( usePsName )
          ns->psid = ( (FT_UShort)FT_Stream_GetUShort( stream ) );
        else
          ns->psid = 0xFFFF;
        ft_var_to_normalized( face, num_axes, ns->coords, nsc );
        nsc += num_axes;
        (FT_Stream_ExitFrame( stream ));
      }
      if ( num_instances != fvar_head.instanceCount )
      {
        SFNT_Service sfnt = (SFNT_Service)face->sfnt;
        FT_Int found, dummy1, dummy2;
        FT_UInt strid = ~0U;
        found = sfnt->get_name_id( face,
                                   17,
                                   &dummy1,
                                   &dummy2 );
        if ( found )
          strid = 17;
        else
        {
          found = sfnt->get_name_id( face,
                                     2,
                                     &dummy1,
                                     &dummy2 );
          if ( found )
            strid = 2;
        }
        if ( found )
        {
          found = sfnt->get_name_id( face,
                                     6,
                                     &dummy1,
                                     &dummy2 );
          if ( found )
          {
            do { } while ( 0 );
            ns = &mmvar->namedstyle[fvar_head.instanceCount];
            ns->strid = strid;
            ns->psid = 6;
            a = mmvar->axis;
            c = ns->coords;
            for ( j = 0; j < num_axes; j++, a++, c++ )
              *c = a->def;
          }
        }
      }
      ft_var_load_mvar( face );
    }
    if ( master )
    {
      FT_UInt n;
      if ( ( ((mmvar) = (ft_mem_alloc( memory, (FT_Long)(face->blend->mmvar_len), &error ))), error != 0 ) )
        goto Exit;
      memcpy( mmvar, face->blend->mmvar, (FT_Offset)(face->blend->mmvar_len) );
      axis_flags =
        (FT_UShort*)( (char*)mmvar + mmvar_size );
      mmvar->axis =
        (FT_Var_Axis*)( (char*)axis_flags + axis_flags_size );
      mmvar->namedstyle =
        (FT_Var_Named_Style*)( (char*)mmvar->axis+ axis_size );
      next_coords = (FT_Fixed*)( (char*)mmvar->namedstyle +
                                 namedstyle_size );
      for ( n = 0; n < mmvar->num_namedstyles; n++ )
      {
        mmvar->namedstyle[n].coords = next_coords;
        next_coords += num_axes;
      }
      a = mmvar->axis;
      next_name = (FT_String*)( (char*)mmvar->namedstyle +
                                namedstyle_size + next_coords_size );
      for ( n = 0; n < num_axes; n++ )
      {
        a->name = next_name;
        if ( a->tag == (FT_Tag) ( ( (FT_ULong)'w' << 24 ) | ( (FT_ULong)'g' << 16 ) | ( (FT_ULong)'h' << 8 ) | (FT_ULong)'t' ) )
          a->name = (char*)"Weight";
        else if ( a->tag == (FT_Tag) ( ( (FT_ULong)'w' << 24 ) | ( (FT_ULong)'d' << 16 ) | ( (FT_ULong)'t' << 8 ) | (FT_ULong)'h' ) )
          a->name = (char*)"Width";
        else if ( a->tag == (FT_Tag) ( ( (FT_ULong)'o' << 24 ) | ( (FT_ULong)'p' << 16 ) | ( (FT_ULong)'s' << 8 ) | (FT_ULong)'z' ) )
          a->name = (char*)"OpticalSize";
        else if ( a->tag == (FT_Tag) ( ( (FT_ULong)'s' << 24 ) | ( (FT_ULong)'l' << 16 ) | ( (FT_ULong)'n' << 8 ) | (FT_ULong)'t' ) )
          a->name = (char*)"Slant";
        next_name += 5;
        a++;
      }
      *master = mmvar;
    }
  Exit:
    return error;
  }

