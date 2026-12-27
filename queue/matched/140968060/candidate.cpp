// The Debug build's source for this function (Iblis-2R-Debug 0x143277D70) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include <stddef.h>
#include <limits.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <setjmp.h>
#include <stdarg.h>
namespace dbg_143203BD0 {
struct Object_143203BD0;
struct Object_143203BD0_1;
struct Object_143203BD0_2;
struct Object_143203BD0
{
    char _unk0x00[0x2];
    short n02;                          // 0x02
    char _unk0x04[0x4];
    void* p08;                          // 0x08
};
struct Object_143203BD0_1
{
    int n00;                            // 0x00
    int n04;                            // 0x04
    unsigned char n08;                  // 0x08
};
struct Object_143203BD0_2
{
    int n00;                            // 0x00
    int n04;                            // 0x04
    int n08;                            // 0x08
    int n0C;                            // 0x0C
};

static __forceinline void sub_0000000143203BD0(Object_143203BD0* pArg1, Object_143203BD0_2* pArg2)
{
    if (pArg1 && pArg2)
    {
        int nLocal1;
        int nLocal2;
        int nLocal3;
        int nLocal4;
        if (!pArg1->n02)
        {
            nLocal1 = 0;
            nLocal2 = 0;
            nLocal3 = 0;
            nLocal4 = 0;
        }
        else
        {
            Object_143203BD0_1* pLocal5 = (Object_143203BD0_1*)pArg1->p08;
            void* pLocal6 = (void**)pLocal5 + (long long)pArg1->n02;
            nLocal3 = pLocal5->n00;
            nLocal1 = nLocal3;
            nLocal4 = pLocal5->n04;
            nLocal2 = nLocal4;
            pLocal5 = (Object_143203BD0_1*)(&pLocal5->n08);
            for (; pLocal5 < pLocal6; pLocal5 = (Object_143203BD0_1*)(&pLocal5->n08))
            {
                int nLocal7 = pLocal5->n00;
                if (nLocal7 < nLocal1)
                {
                    nLocal1 = nLocal7;
                }
                if (nLocal7 > nLocal3)
                {
                    nLocal3 = nLocal7;
                }
                int nLocal8 = pLocal5->n04;
                if (nLocal8 < nLocal2)
                {
                    nLocal2 = nLocal8;
                }
                if (nLocal8 > nLocal4)
                {
                    nLocal4 = nLocal8;
                }
            }
        }
        pArg2->n00 = nLocal1;
        pArg2->n08 = nLocal3;
        pArg2->n04 = nLocal2;
        pArg2->n0C = nLocal4;
    }
}

}
#define _CRT_SECURE_NO_WARNINGS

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
typedef ptrdiff_t FT_PtrDist;
static __forceinline void FT_Outline_Get_CBox(const FT_Outline* a0, FT_BBox * a1) { dbg_143203BD0::sub_0000000143203BD0((dbg_143203BD0::Object_143203BD0*)a0, (dbg_143203BD0::Object_143203BD0_2*)a1); }
enum {
  Smooth_Err_Ok = 0x00,
  Smooth_Err_Cannot_Open_Resource = 0x01 + 0,
  Smooth_Err_Unknown_File_Format = 0x02 + 0,
  Smooth_Err_Invalid_File_Format = 0x03 + 0,
  Smooth_Err_Invalid_Version = 0x04 + 0,
  Smooth_Err_Lower_Module_Version = 0x05 + 0,
  Smooth_Err_Invalid_Argument = 0x06 + 0,
  Smooth_Err_Unimplemented_Feature = 0x07 + 0,
  Smooth_Err_Invalid_Table = 0x08 + 0,
  Smooth_Err_Invalid_Offset = 0x09 + 0,
  Smooth_Err_Array_Too_Large = 0x0A + 0,
  Smooth_Err_Missing_Module = 0x0B + 0,
  Smooth_Err_Missing_Property = 0x0C + 0,
  Smooth_Err_Invalid_Glyph_Index = 0x10 + 0,
  Smooth_Err_Invalid_Character_Code = 0x11 + 0,
  Smooth_Err_Invalid_Glyph_Format = 0x12 + 0,
  Smooth_Err_Cannot_Render_Glyph = 0x13 + 0,
  Smooth_Err_Invalid_Outline = 0x14 + 0,
  Smooth_Err_Invalid_Composite = 0x15 + 0,
  Smooth_Err_Too_Many_Hints = 0x16 + 0,
  Smooth_Err_Invalid_Pixel_Size = 0x17 + 0,
  Smooth_Err_Invalid_Handle = 0x20 + 0,
  Smooth_Err_Invalid_Library_Handle = 0x21 + 0,
  Smooth_Err_Invalid_Driver_Handle = 0x22 + 0,
  Smooth_Err_Invalid_Face_Handle = 0x23 + 0,
  Smooth_Err_Invalid_Size_Handle = 0x24 + 0,
  Smooth_Err_Invalid_Slot_Handle = 0x25 + 0,
  Smooth_Err_Invalid_CharMap_Handle = 0x26 + 0,
  Smooth_Err_Invalid_Cache_Handle = 0x27 + 0,
  Smooth_Err_Invalid_Stream_Handle = 0x28 + 0,
  Smooth_Err_Too_Many_Drivers = 0x30 + 0,
  Smooth_Err_Too_Many_Extensions = 0x31 + 0,
  Smooth_Err_Out_Of_Memory = 0x40 + 0,
  Smooth_Err_Unlisted_Object = 0x41 + 0,
  Smooth_Err_Cannot_Open_Stream = 0x51 + 0,
  Smooth_Err_Invalid_Stream_Seek = 0x52 + 0,
  Smooth_Err_Invalid_Stream_Skip = 0x53 + 0,
  Smooth_Err_Invalid_Stream_Read = 0x54 + 0,
  Smooth_Err_Invalid_Stream_Operation = 0x55 + 0,
  Smooth_Err_Invalid_Frame_Operation = 0x56 + 0,
  Smooth_Err_Nested_Frame_Access = 0x57 + 0,
  Smooth_Err_Invalid_Frame_Read = 0x58 + 0,
  Smooth_Err_Raster_Uninitialized = 0x60 + 0,
  Smooth_Err_Raster_Corrupted = 0x61 + 0,
  Smooth_Err_Raster_Overflow = 0x62 + 0,
  Smooth_Err_Raster_Negative_Height = 0x63 + 0,
  Smooth_Err_Too_Many_Caches = 0x70 + 0,
  Smooth_Err_Invalid_Opcode = 0x80 + 0,
  Smooth_Err_Too_Few_Arguments = 0x81 + 0,
  Smooth_Err_Stack_Overflow = 0x82 + 0,
  Smooth_Err_Code_Overflow = 0x83 + 0,
  Smooth_Err_Bad_Argument = 0x84 + 0,
  Smooth_Err_Divide_By_Zero = 0x85 + 0,
  Smooth_Err_Invalid_Reference = 0x86 + 0,
  Smooth_Err_Debug_OpCode = 0x87 + 0,
  Smooth_Err_ENDF_In_Exec_Stream = 0x88 + 0,
  Smooth_Err_Nested_DEFS = 0x89 + 0,
  Smooth_Err_Invalid_CodeRange = 0x8A + 0,
  Smooth_Err_Execution_Too_Long = 0x8B + 0,
  Smooth_Err_Too_Many_Function_Defs = 0x8C + 0,
  Smooth_Err_Too_Many_Instruction_Defs = 0x8D + 0,
  Smooth_Err_Table_Missing = 0x8E + 0,
  Smooth_Err_Horiz_Header_Missing = 0x8F + 0,
  Smooth_Err_Locations_Missing = 0x90 + 0,
  Smooth_Err_Name_Table_Missing = 0x91 + 0,
  Smooth_Err_CMap_Table_Missing = 0x92 + 0,
  Smooth_Err_Hmtx_Table_Missing = 0x93 + 0,
  Smooth_Err_Post_Table_Missing = 0x94 + 0,
  Smooth_Err_Invalid_Horiz_Metrics = 0x95 + 0,
  Smooth_Err_Invalid_CharMap_Format = 0x96 + 0,
  Smooth_Err_Invalid_PPem = 0x97 + 0,
  Smooth_Err_Invalid_Vert_Metrics = 0x98 + 0,
  Smooth_Err_Could_Not_Find_Context = 0x99 + 0,
  Smooth_Err_Invalid_Post_Table_Format = 0x9A + 0,
  Smooth_Err_Invalid_Post_Table = 0x9B + 0,
  Smooth_Err_DEF_In_Glyf_Bytecode = 0x9C + 0,
  Smooth_Err_Missing_Bitmap = 0x9D + 0,
  Smooth_Err_Syntax_Error = 0xA0 + 0,
  Smooth_Err_Stack_Underflow = 0xA1 + 0,
  Smooth_Err_Ignore = 0xA2 + 0,
  Smooth_Err_No_Unicode_Glyph_Name = 0xA3 + 0,
  Smooth_Err_Glyph_Too_Big = 0xA4 + 0,
  Smooth_Err_Missing_Startfont_Field = 0xB0 + 0,
  Smooth_Err_Missing_Font_Field = 0xB1 + 0,
  Smooth_Err_Missing_Size_Field = 0xB2 + 0,
  Smooth_Err_Missing_Fontboundingbox_Field = 0xB3 + 0,
  Smooth_Err_Missing_Chars_Field = 0xB4 + 0,
  Smooth_Err_Missing_Startchar_Field = 0xB5 + 0,
  Smooth_Err_Missing_Encoding_Field = 0xB6 + 0,
  Smooth_Err_Missing_Bbx_Field = 0xB7 + 0,
  Smooth_Err_Bbx_Too_Big = 0xB8 + 0,
  Smooth_Err_Corrupted_Font_Header = 0xB9 + 0,
  Smooth_Err_Corrupted_Font_Glyphs = 0xBA + 0,
  Smooth_Err_Max };
typedef long TPos;
typedef int TCoord;
typedef int TArea;
typedef struct TCell_* PCell;
typedef struct TCell_
  {
    TCoord x;
    TCoord cover;
    TArea area;
    PCell next;
  } TCell;
typedef struct TPixmap_
  {
    unsigned char* origin;
    int pitch;
  } TPixmap;
typedef struct gray_TWorker_
  {
    jmp_buf jump_buffer;
    TCoord ex, ey;
    TCoord min_ex, max_ex;
    TCoord min_ey, max_ey;
    TArea area;
    TCoord cover;
    int invalid;
    PCell* ycells;
    PCell cells;
    FT_PtrDist max_cells;
    FT_PtrDist num_cells;
    TPos x, y;
    FT_Outline outline;
    TPixmap target;
    FT_SpanFunc render_span;
    void* render_span_data;
  } gray_TWorker, *gray_PWorker;
int sub_0000000140967E40( gray_PWorker worker );   // 0x0000000140967E40
// iblis: differs the debug build's source gives it this prototype

// 0x0000000140968060
int sub_0000000140968060( FT_Raster raster, const FT_Raster_Params* params ) {
    const FT_Outline* outline = (const FT_Outline*)params->source;
    const FT_Bitmap* target_map = params->target;
    FT_BBox cbox, clip;
    gray_TWorker worker[1];
    if ( !raster )
      return Smooth_Err_Invalid_Argument;
    if ( !( params->flags & 0x1 ) )
      return Smooth_Err_Cannot_Render_Glyph;
    if ( !outline )
      return Smooth_Err_Invalid_Outline;
    if ( outline->n_points == 0 || outline->n_contours <= 0 )
      return 0;
    if ( !outline->contours || !outline->points )
      return Smooth_Err_Invalid_Outline;
    if ( outline->n_points !=
           outline->contours[outline->n_contours - 1] + 1 )
      return Smooth_Err_Invalid_Outline;
    (*worker).outline = *outline;
    if ( params->flags & 0x2 )
    {
      if ( !params->gray_spans )
        return 0;
      (*worker).render_span = (FT_SpanFunc)params->gray_spans;
      (*worker).render_span_data = params->user;
    }
    else
    {
      if ( !target_map )
        return Smooth_Err_Invalid_Argument;
      if ( !target_map->width || !target_map->rows )
        return 0;
      if ( !target_map->buffer )
        return Smooth_Err_Invalid_Argument;
      if ( target_map->pitch < 0 )
        (*worker).target.origin = target_map->buffer;
      else
        (*worker).target.origin = target_map->buffer
              + ( target_map->rows - 1 ) * (unsigned int)target_map->pitch;
      (*worker).target.pitch = target_map->pitch;
      (*worker).render_span = (FT_SpanFunc)((void *)0);
      (*worker).render_span_data = ((void *)0);
    }
    FT_Outline_Get_CBox( outline, &cbox );
    if ( cbox.xMin < -0x1000000L || cbox.xMax > 0x1000000L ||
         cbox.yMin < -0x1000000L || cbox.yMax > 0x1000000L )
      return Smooth_Err_Invalid_Outline;
    cbox.xMin = cbox.xMin >> 6;
    cbox.yMin = cbox.yMin >> 6;
    cbox.xMax = ( cbox.xMax + 63 ) >> 6;
    cbox.yMax = ( cbox.yMax + 63 ) >> 6;
    if ( !( params->flags & 0x2 ) )
    {
      clip.xMin = 0;
      clip.yMin = 0;
      clip.xMax = (FT_Pos)target_map->width;
      clip.yMax = (FT_Pos)target_map->rows;
    }
    else if ( params->flags & 0x4 )
      clip = params->clip_box;
    else
    {
      clip.xMin = -32768L;
      clip.yMin = -32768L;
      clip.xMax = 32767L;
      clip.yMax = 32767L;
    }
    (*worker).min_ex = ( (cbox.xMin) > (clip.xMin) ? (cbox.xMin) : (clip.xMin) );
    (*worker).min_ey = ( (cbox.yMin) > (clip.yMin) ? (cbox.yMin) : (clip.yMin) );
    (*worker).max_ex = ( (cbox.xMax) < (clip.xMax) ? (cbox.xMax) : (clip.xMax) );
    (*worker).max_ey = ( (cbox.yMax) < (clip.yMax) ? (cbox.yMax) : (clip.yMax) );
    if ( (*worker).max_ex <= (*worker).min_ex || (*worker).max_ey <= (*worker).min_ey )
      return 0;
    return sub_0000000140967E40( worker );
  }
