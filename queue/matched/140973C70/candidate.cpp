// iblis: lang:c
#define _CRT_SECURE_NO_WARNINGS
#include <stddef.h>
#include <limits.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <setjmp.h>
#include <stdarg.h>

typedef void* (*Fn_1431FCE20)(void*, int);
typedef struct Object_1431FCE20 Object_1431FCE20;
struct Object_1431FCE20;
struct Object_1431FCE20
{
    char _unk0x00[0x8];
    Fn_1431FCE20 p08;                       // 0x08
};
static __forceinline void* sub_00000001431FCE20(Object_1431FCE20* pArg1, int nArg2, int* pArg3)
{
    int nLocal1 = 0;
    void* pLocal2 = ((void*)0);
    if (nArg2 > 0)
    {
        pLocal2 = pArg1->p08(pArg1, nArg2);
        if (!pLocal2)
            nLocal1 = 64;
    }
    else if (nArg2 < 0)
        nLocal1 = 6;
    *pArg3 = nLocal1;
    return pLocal2;
}
typedef struct Object_1431FCDB0 Object_1431FCDB0;
struct Object_1431FCDB0;
struct Object_1431FCDB0
{
    int n00;                            // 0x00
};
extern void* memset(void*, int, unsigned long long);
static __forceinline void* sub_00000001431FCDB0(void* pArg1, int nArg2, Object_1431FCDB0* pArg3)
{
    int nLocal2;
    void* pLocal1 = sub_00000001431FCE20((Object_1431FCE20*)pArg1, nArg2, &nLocal2);
    if (!nLocal2 && nArg2 > 0)
    {
        memset(pLocal1, 0, (long long)nArg2);
    }
    pArg3->n00 = nLocal2;
    return pLocal1;
}
typedef void (*Fn_1431FD090)(void*, void*);
typedef struct Object_1431FD090 Object_1431FD090;
struct Object_1431FD090;
struct Object_1431FD090
{
    char _unk0x00[0x10];
    Fn_1431FD090 p10;                       // 0x10
};
static __forceinline void sub_00000001431FD090(Object_1431FD090* pArg1, void* pArg2)
{
    if (pArg2)
        pArg1->p10(pArg1, pArg2);
}
typedef void* (*Fn_1431FCF50)(void*, int);
typedef void* (*Fn_1431FCF50_1)(void*, int, int, void*);
typedef struct Object_1431FD090_2 Object_1431FD090_2;
struct Object_1431FD090_2;
struct Object_1431FD090_2
{
    char _unk0x00[0x8];
    Fn_1431FCF50 p08;                       // 0x08
    char _unk0x10[0x8];
    Fn_1431FCF50_1 p18;                     // 0x18
};
static __forceinline void* sub_00000001431FCF50(Object_1431FD090_2* pArg1, int nArg2, int nArg3, int nArg4, void* pArg5, int* pArg6)
{
    int nLocal1 = 0;
    if (nArg3 < 0 || nArg4 < 0 || nArg2 < 0)
        nLocal1 = 6;
    else if (nArg4 == 0 || nArg2 == 0)
    {
        sub_00000001431FD090(pArg1, pArg5);
        pArg5 = ((void*)0);
    }
    else if (nArg4 > 0x7FFFFFFF / nArg2)
        nLocal1 = 10;
    else if (nArg3 == 0)
    {
        pArg5 = pArg1->p08(pArg1, nArg4 * nArg2);
        if (!pArg5)
            nLocal1 = 64;
    }
    else
    {
        int nLocal2 = nArg3 * nArg2;
        int nLocal3 = nArg4 * nArg2;
        void* pLocal4 = pArg1->p18(pArg1, nLocal2, nLocal3, pArg5);
        if (!pLocal4)
            nLocal1 = 64;
        else
            pArg5 = pLocal4;
    }
    *pArg6 = nLocal1;
    return pArg5;
}
typedef struct FT_MemoryRec_FT FT_MemoryRec_FT;
struct FT_MemoryRec_FT;
static __forceinline void* sub_00000001431FCF50_c3(void* a0, int a1, int a2, int a3, void* a4, void* a5) { return (void*)sub_00000001431FCF50(a0, a1, a2, a3, a4, a5); }
static __forceinline void* ft_mem_realloc(FT_MemoryRec_FT* pArg1, long nArg2, long nArg3, long nArg4, void* pArg5, int* pArg6)
{
    int nLocal1 = 0;
    pArg5 = sub_00000001431FCF50_c3(pArg1, nArg2, nArg3, nArg4, pArg5, &nLocal1);
    if (nLocal1 == 0 && nArg4 > nArg3)
        memset((void*)((long long)pArg5 + (long long)(nArg3 * nArg2)), 0, (nArg4 - nArg3) * nArg2);
    *pArg6 = nLocal1;
    return pArg5;
}
typedef int (*Fn_143201310)(void*, int, int, int);
typedef struct Object_143201310 Object_143201310;
struct Object_143201310;
struct Object_143201310
{
    char _unk0x00[0x8];
    unsigned int n08;                       // 0x08
    unsigned int n0C;                       // 0x0C
    char _unk0x10[0x10];
    Fn_143201310 p20;                       // 0x20
};
static __forceinline int sub_0000000143201310(Object_143201310* pArg1, unsigned int nArg2)
{
    int nLocal1 = 0;
    if (pArg1->p20)
    {
        if (pArg1->p20(pArg1, nArg2, 0, 0))
        {
            nLocal1 = 85;
        }
    }
    else if (nArg2 > pArg1->n08)
    {
        nLocal1 = 85;
    }
    if (nLocal1 == 0)
        pArg1->n0C = nArg2;
    return nLocal1;
}
static __forceinline int sub_00000001432013E0(char* pThis)
{
    return *(int*)(pThis + 12);
}
typedef struct Object_1432017C0 Object_1432017C0;
struct Object_1432017C0;
struct Object_1432017C0
{
    void* p00;                          // 0x00
    char _unk0x08[0x18];
    void* p20;                          // 0x20
    char _unk0x28[0x8];
    void* p30;                          // 0x30
    void* p38;                          // 0x38
    void* p40;                          // 0x40
};
static __forceinline void FT_Stream_ExitFrame(Object_1432017C0* pArg1)
{
    if (pArg1->p20)
    {
        void* pLocal1 = pArg1->p30;
            sub_00000001431FD090((Object_1431FD090*)pLocal1, pArg1->p00);
            pArg1->p00 = 0;
    }
    pArg1->p38 = 0;
    pArg1->p40 = 0;
}
typedef struct Object_143201AC0 Object_143201AC0;
struct Object_143201AC0;
typedef struct Object_143201AC0_1 Object_143201AC0_1;
struct Object_143201AC0_1;
struct Object_143201AC0
{
    char _unk0x00[0x38];
    void* p38;                          // 0x38
    unsigned long long n40;             // 0x40
};
struct Object_143201AC0_1
{
    char _unk0x00[0x3];
    unsigned char n03;                  // 0x03
    unsigned char n04;                  // 0x04
};
static __forceinline unsigned long FT_Stream_GetULong(Object_143201AC0* pArg1)
{
    unsigned int nLocal1 = 0;
    Object_143201AC0_1* pLocal2 = (Object_143201AC0_1*)pArg1->p38;
    if (&pLocal2->n03 < (void*)pArg1->n40)
    {
        pLocal2 = (Object_143201AC0_1*)(&pLocal2->n04);
        nLocal1 = ((unsigned char*)((char*)pLocal2 - 4))[0] << 24 | ((unsigned char*)((char*)pLocal2 - 4))[1] << 16 | ((unsigned char*)((char*)pLocal2 - 4))[2] << 8 | ((unsigned char*)((char*)pLocal2 - 4))[3];
    }
    pArg1->p38 = pLocal2;
    return nLocal1;
}
typedef struct Object_143201FF0 Object_143201FF0;
typedef struct Object_143201FF0_1 Object_143201FF0_1;
typedef struct Object_143201FF0_2 Object_143201FF0_2;
struct Object_143201FF0
{
    int n00;                            // 0x00
};
struct Object_143201FF0_1
{
    void* p00;                          // 0x00
    unsigned int n08;                   // 0x08
    unsigned int n0C;                   // 0x0C
    char _unk0x10[0x10];
    void* p20;                          // 0x20
};
struct Object_143201FF0_2
{
    char _unk0x00[0x4];
    unsigned char n04;                  // 0x04
};
static __forceinline int sub_0000000143201FF0(Object_143201FF0_1* pArg1, Object_143201FF0* pArg2)
{
    Object_143201FF0_2* pLocal2 = 0;
    int nLocal1 = 0;
    pArg2->n00 = 0;
    if (pArg1->n0C + 3 < pArg1->n08)
    {
        if (pArg1->p20)
        {
            int nLocal3;
            if (((int (*)(void*, int, void*, int))pArg1->p20)(pArg1, pArg1->n0C, &nLocal3, 4) != 4)
            {
                goto L_3202122;
            }
            pLocal2 = (Object_143201FF0_2*)(&nLocal3);
        }
        else
        {
            pLocal2 = (Object_143201FF0_2*)((char*)pArg1->p00 + pArg1->n0C);
        }
        if (pLocal2)
        {
            pLocal2 = (Object_143201FF0_2*)(&pLocal2->n04);
            nLocal1 = ((unsigned char*)((char*)pLocal2 - 4))[0] << 24 | ((unsigned char*)((char*)pLocal2 - 4))[1] << 16 | ((unsigned char*)((char*)pLocal2 - 4))[2] << 8 | ((unsigned char*)((char*)pLocal2 - 4))[3];
        }
    }
    else
    {
        goto L_3202122;
    }
    pArg1->n0C += 4;
    return nLocal1;
L_3202122:;
    pArg2->n00 = 85;
    return 0;
}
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
typedef signed long FT_Fixed;
typedef int FT_Error;
typedef void* FT_Pointer;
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
  FT_Err_Cannot_Open_Resource = 0x01 + 0,
  FT_Err_Unknown_File_Format = 0x02 + 0,
  FT_Err_Invalid_File_Format = 0x03 + 0,
  FT_Err_Invalid_Version = 0x04 + 0,
  FT_Err_Lower_Module_Version = 0x05 + 0,
  FT_Err_Invalid_Argument = 0x06 + 0,
  FT_Err_Unimplemented_Feature = 0x07 + 0,
  FT_Err_Invalid_Table = 0x08 + 0,
  FT_Err_Invalid_Offset = 0x09 + 0,
  FT_Err_Array_Too_Large = 0x0A + 0,
  FT_Err_Missing_Module = 0x0B + 0,
  FT_Err_Missing_Property = 0x0C + 0,
  FT_Err_Invalid_Glyph_Index = 0x10 + 0,
  FT_Err_Invalid_Character_Code = 0x11 + 0,
  FT_Err_Invalid_Glyph_Format = 0x12 + 0,
  FT_Err_Cannot_Render_Glyph = 0x13 + 0,
  FT_Err_Invalid_Outline = 0x14 + 0,
  FT_Err_Invalid_Composite = 0x15 + 0,
  FT_Err_Too_Many_Hints = 0x16 + 0,
  FT_Err_Invalid_Pixel_Size = 0x17 + 0,
  FT_Err_Invalid_Handle = 0x20 + 0,
  FT_Err_Invalid_Library_Handle = 0x21 + 0,
  FT_Err_Invalid_Driver_Handle = 0x22 + 0,
  FT_Err_Invalid_Face_Handle = 0x23 + 0,
  FT_Err_Invalid_Size_Handle = 0x24 + 0,
  FT_Err_Invalid_Slot_Handle = 0x25 + 0,
  FT_Err_Invalid_CharMap_Handle = 0x26 + 0,
  FT_Err_Invalid_Cache_Handle = 0x27 + 0,
  FT_Err_Invalid_Stream_Handle = 0x28 + 0,
  FT_Err_Too_Many_Drivers = 0x30 + 0,
  FT_Err_Too_Many_Extensions = 0x31 + 0,
  FT_Err_Out_Of_Memory = 0x40 + 0,
  FT_Err_Unlisted_Object = 0x41 + 0,
  FT_Err_Cannot_Open_Stream = 0x51 + 0,
  FT_Err_Invalid_Stream_Seek = 0x52 + 0,
  FT_Err_Invalid_Stream_Skip = 0x53 + 0,
  FT_Err_Invalid_Stream_Read = 0x54 + 0,
  FT_Err_Invalid_Stream_Operation = 0x55 + 0,
  FT_Err_Invalid_Frame_Operation = 0x56 + 0,
  FT_Err_Nested_Frame_Access = 0x57 + 0,
  FT_Err_Invalid_Frame_Read = 0x58 + 0,
  FT_Err_Raster_Uninitialized = 0x60 + 0,
  FT_Err_Raster_Corrupted = 0x61 + 0,
  FT_Err_Raster_Overflow = 0x62 + 0,
  FT_Err_Raster_Negative_Height = 0x63 + 0,
  FT_Err_Too_Many_Caches = 0x70 + 0,
  FT_Err_Invalid_Opcode = 0x80 + 0,
  FT_Err_Too_Few_Arguments = 0x81 + 0,
  FT_Err_Stack_Overflow = 0x82 + 0,
  FT_Err_Code_Overflow = 0x83 + 0,
  FT_Err_Bad_Argument = 0x84 + 0,
  FT_Err_Divide_By_Zero = 0x85 + 0,
  FT_Err_Invalid_Reference = 0x86 + 0,
  FT_Err_Debug_OpCode = 0x87 + 0,
  FT_Err_ENDF_In_Exec_Stream = 0x88 + 0,
  FT_Err_Nested_DEFS = 0x89 + 0,
  FT_Err_Invalid_CodeRange = 0x8A + 0,
  FT_Err_Execution_Too_Long = 0x8B + 0,
  FT_Err_Too_Many_Function_Defs = 0x8C + 0,
  FT_Err_Too_Many_Instruction_Defs = 0x8D + 0,
  FT_Err_Table_Missing = 0x8E + 0,
  FT_Err_Horiz_Header_Missing = 0x8F + 0,
  FT_Err_Locations_Missing = 0x90 + 0,
  FT_Err_Name_Table_Missing = 0x91 + 0,
  FT_Err_CMap_Table_Missing = 0x92 + 0,
  FT_Err_Hmtx_Table_Missing = 0x93 + 0,
  FT_Err_Post_Table_Missing = 0x94 + 0,
  FT_Err_Invalid_Horiz_Metrics = 0x95 + 0,
  FT_Err_Invalid_CharMap_Format = 0x96 + 0,
  FT_Err_Invalid_PPem = 0x97 + 0,
  FT_Err_Invalid_Vert_Metrics = 0x98 + 0,
  FT_Err_Could_Not_Find_Context = 0x99 + 0,
  FT_Err_Invalid_Post_Table_Format = 0x9A + 0,
  FT_Err_Invalid_Post_Table = 0x9B + 0,
  FT_Err_DEF_In_Glyf_Bytecode = 0x9C + 0,
  FT_Err_Missing_Bitmap = 0x9D + 0,
  FT_Err_Syntax_Error = 0xA0 + 0,
  FT_Err_Stack_Underflow = 0xA1 + 0,
  FT_Err_Ignore = 0xA2 + 0,
  FT_Err_No_Unicode_Glyph_Name = 0xA3 + 0,
  FT_Err_Glyph_Too_Big = 0xA4 + 0,
  FT_Err_Missing_Startfont_Field = 0xB0 + 0,
  FT_Err_Missing_Font_Field = 0xB1 + 0,
  FT_Err_Missing_Size_Field = 0xB2 + 0,
  FT_Err_Missing_Fontboundingbox_Field = 0xB3 + 0,
  FT_Err_Missing_Chars_Field = 0xB4 + 0,
  FT_Err_Missing_Startchar_Field = 0xB5 + 0,
  FT_Err_Missing_Encoding_Field = 0xB6 + 0,
  FT_Err_Missing_Bbx_Field = 0xB7 + 0,
  FT_Err_Bbx_Too_Big = 0xB8 + 0,
  FT_Err_Corrupted_Font_Header = 0xB9 + 0,
  FT_Err_Corrupted_Font_Glyphs = 0xBA + 0,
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
static __forceinline FT_Pointer ft_mem_alloc_c1(FT_Memory a0, FT_Long a1, FT_Error * a2) { return (FT_Pointer)sub_00000001431FCDB0(a0, a1, a2); }
static __forceinline FT_Pointer ft_mem_realloc_c4(FT_Memory a0, FT_Long a1, FT_Long a2, FT_Long a3, void* a4, FT_Error * a5) { return (FT_Pointer)ft_mem_realloc(a0, a1, a2, a3, a4, a5); }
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
static __forceinline FT_Error FT_Stream_Seek_c5(FT_Stream a0, FT_ULong a1) { return (FT_Error)sub_0000000143201310(a0, a1); }
static __forceinline FT_ULong FT_Stream_Pos_c6(FT_Stream a0) { return (FT_ULong)sub_00000001432013E0(a0); }
FT_Error sub_0000000140966AE0( FT_Stream stream, FT_ULong count );   // 0x0000000140966AE0
// iblis: differs the debug build's source gives it this prototype
static __forceinline void FT_Stream_ExitFrame_c7(FT_Stream a0) { FT_Stream_ExitFrame(a0); }
static __forceinline FT_ULong FT_Stream_GetULong_c8(FT_Stream a0) { return (FT_ULong)FT_Stream_GetULong(a0); }
static __forceinline FT_ULong FT_Stream_ReadULong_c9(FT_Stream a0, FT_Error* a1) { return (FT_ULong)sub_0000000143201FF0(a0, a1); }
FT_Error sub_0000000140966C00( FT_Stream stream, const FT_Frame_Field* fields, void* structure );   // 0x0000000140966C00
// iblis: differs the debug build's source gives it this prototype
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
enum {
  SFNT_Err_Ok = 0x00,
  SFNT_Err_Cannot_Open_Resource = 0x01 + 0,
  SFNT_Err_Unknown_File_Format = 0x02 + 0,
  SFNT_Err_Invalid_File_Format = 0x03 + 0,
  SFNT_Err_Invalid_Version = 0x04 + 0,
  SFNT_Err_Lower_Module_Version = 0x05 + 0,
  SFNT_Err_Invalid_Argument = 0x06 + 0,
  SFNT_Err_Unimplemented_Feature = 0x07 + 0,
  SFNT_Err_Invalid_Table = 0x08 + 0,
  SFNT_Err_Invalid_Offset = 0x09 + 0,
  SFNT_Err_Array_Too_Large = 0x0A + 0,
  SFNT_Err_Missing_Module = 0x0B + 0,
  SFNT_Err_Missing_Property = 0x0C + 0,
  SFNT_Err_Invalid_Glyph_Index = 0x10 + 0,
  SFNT_Err_Invalid_Character_Code = 0x11 + 0,
  SFNT_Err_Invalid_Glyph_Format = 0x12 + 0,
  SFNT_Err_Cannot_Render_Glyph = 0x13 + 0,
  SFNT_Err_Invalid_Outline = 0x14 + 0,
  SFNT_Err_Invalid_Composite = 0x15 + 0,
  SFNT_Err_Too_Many_Hints = 0x16 + 0,
  SFNT_Err_Invalid_Pixel_Size = 0x17 + 0,
  SFNT_Err_Invalid_Handle = 0x20 + 0,
  SFNT_Err_Invalid_Library_Handle = 0x21 + 0,
  SFNT_Err_Invalid_Driver_Handle = 0x22 + 0,
  SFNT_Err_Invalid_Face_Handle = 0x23 + 0,
  SFNT_Err_Invalid_Size_Handle = 0x24 + 0,
  SFNT_Err_Invalid_Slot_Handle = 0x25 + 0,
  SFNT_Err_Invalid_CharMap_Handle = 0x26 + 0,
  SFNT_Err_Invalid_Cache_Handle = 0x27 + 0,
  SFNT_Err_Invalid_Stream_Handle = 0x28 + 0,
  SFNT_Err_Too_Many_Drivers = 0x30 + 0,
  SFNT_Err_Too_Many_Extensions = 0x31 + 0,
  SFNT_Err_Out_Of_Memory = 0x40 + 0,
  SFNT_Err_Unlisted_Object = 0x41 + 0,
  SFNT_Err_Cannot_Open_Stream = 0x51 + 0,
  SFNT_Err_Invalid_Stream_Seek = 0x52 + 0,
  SFNT_Err_Invalid_Stream_Skip = 0x53 + 0,
  SFNT_Err_Invalid_Stream_Read = 0x54 + 0,
  SFNT_Err_Invalid_Stream_Operation = 0x55 + 0,
  SFNT_Err_Invalid_Frame_Operation = 0x56 + 0,
  SFNT_Err_Nested_Frame_Access = 0x57 + 0,
  SFNT_Err_Invalid_Frame_Read = 0x58 + 0,
  SFNT_Err_Raster_Uninitialized = 0x60 + 0,
  SFNT_Err_Raster_Corrupted = 0x61 + 0,
  SFNT_Err_Raster_Overflow = 0x62 + 0,
  SFNT_Err_Raster_Negative_Height = 0x63 + 0,
  SFNT_Err_Too_Many_Caches = 0x70 + 0,
  SFNT_Err_Invalid_Opcode = 0x80 + 0,
  SFNT_Err_Too_Few_Arguments = 0x81 + 0,
  SFNT_Err_Stack_Overflow = 0x82 + 0,
  SFNT_Err_Code_Overflow = 0x83 + 0,
  SFNT_Err_Bad_Argument = 0x84 + 0,
  SFNT_Err_Divide_By_Zero = 0x85 + 0,
  SFNT_Err_Invalid_Reference = 0x86 + 0,
  SFNT_Err_Debug_OpCode = 0x87 + 0,
  SFNT_Err_ENDF_In_Exec_Stream = 0x88 + 0,
  SFNT_Err_Nested_DEFS = 0x89 + 0,
  SFNT_Err_Invalid_CodeRange = 0x8A + 0,
  SFNT_Err_Execution_Too_Long = 0x8B + 0,
  SFNT_Err_Too_Many_Function_Defs = 0x8C + 0,
  SFNT_Err_Too_Many_Instruction_Defs = 0x8D + 0,
  SFNT_Err_Table_Missing = 0x8E + 0,
  SFNT_Err_Horiz_Header_Missing = 0x8F + 0,
  SFNT_Err_Locations_Missing = 0x90 + 0,
  SFNT_Err_Name_Table_Missing = 0x91 + 0,
  SFNT_Err_CMap_Table_Missing = 0x92 + 0,
  SFNT_Err_Hmtx_Table_Missing = 0x93 + 0,
  SFNT_Err_Post_Table_Missing = 0x94 + 0,
  SFNT_Err_Invalid_Horiz_Metrics = 0x95 + 0,
  SFNT_Err_Invalid_CharMap_Format = 0x96 + 0,
  SFNT_Err_Invalid_PPem = 0x97 + 0,
  SFNT_Err_Invalid_Vert_Metrics = 0x98 + 0,
  SFNT_Err_Could_Not_Find_Context = 0x99 + 0,
  SFNT_Err_Invalid_Post_Table_Format = 0x9A + 0,
  SFNT_Err_Invalid_Post_Table = 0x9B + 0,
  SFNT_Err_DEF_In_Glyf_Bytecode = 0x9C + 0,
  SFNT_Err_Missing_Bitmap = 0x9D + 0,
  SFNT_Err_Syntax_Error = 0xA0 + 0,
  SFNT_Err_Stack_Underflow = 0xA1 + 0,
  SFNT_Err_Ignore = 0xA2 + 0,
  SFNT_Err_No_Unicode_Glyph_Name = 0xA3 + 0,
  SFNT_Err_Glyph_Too_Big = 0xA4 + 0,
  SFNT_Err_Missing_Startfont_Field = 0xB0 + 0,
  SFNT_Err_Missing_Font_Field = 0xB1 + 0,
  SFNT_Err_Missing_Size_Field = 0xB2 + 0,
  SFNT_Err_Missing_Fontboundingbox_Field = 0xB3 + 0,
  SFNT_Err_Missing_Chars_Field = 0xB4 + 0,
  SFNT_Err_Missing_Startchar_Field = 0xB5 + 0,
  SFNT_Err_Missing_Encoding_Field = 0xB6 + 0,
  SFNT_Err_Missing_Bbx_Field = 0xB7 + 0,
  SFNT_Err_Bbx_Too_Big = 0xB8 + 0,
  SFNT_Err_Corrupted_Font_Header = 0xB9 + 0,
  SFNT_Err_Corrupted_Font_Glyphs = 0xBA + 0,
  SFNT_Err_Max };
FT_Error sub_0000000140973340( FT_Stream stream, TT_Face face );   // 0x0000000140973340
// 0x0000000140973C70
FT_Error sub_0000000140973C70( FT_Stream stream, TT_Face face ) {
    FT_Memory memory = stream->memory;
    FT_Error error;
    FT_ULong tag, offset;
    static const FT_Frame_Field ttc_header_fields[] =
    {
      { ft_frame_start, 0, 8 },
        { ft_frame_long_be, (FT_Byte)sizeof ( ((TTC_HeaderRec*)0)->version ), (FT_UShort)( ((size_t)&(((TTC_HeaderRec*)0)->version)) ) },
        { ft_frame_long_be, (FT_Byte)sizeof ( ((TTC_HeaderRec*)0)->count ), (FT_UShort)( ((size_t)&(((TTC_HeaderRec*)0)->count)) ) },
      { ft_frame_end, 0, 0 }
    };
    face->ttc_header.tag = 0;
    face->ttc_header.version = 0;
    face->ttc_header.count = 0;
  retry:
    offset = FT_Stream_Pos_c6( stream );
    if ( ( tag = (FT_ULong)FT_Stream_ReadULong_c9( stream, &error ), error != FT_Err_Ok ) )
      return error;
    if ( tag == (FT_Tag) ( ( (FT_ULong)'w' << 24 ) | ( (FT_ULong)'O' << 16 ) | ( (FT_ULong)'F' << 8 ) | (FT_ULong)'F' ) )
    {
      do { } while ( 0 );
      if ( ( ( error = (FT_Stream_Seek_c5( stream, (FT_ULong)(offset) )) ) != 0 ) )
        return error;
      error = sub_0000000140973340( stream, face );
      if ( error )
        return error;
      stream = face->root.stream;
      goto retry;
    }
    if ( tag != 0x00010000UL &&
         tag != (FT_Tag) ( ( (FT_ULong)'t' << 24 ) | ( (FT_ULong)'t' << 16 ) | ( (FT_ULong)'c' << 8 ) | (FT_ULong)'f' ) &&
         tag != (FT_Tag) ( ( (FT_ULong)'O' << 24 ) | ( (FT_ULong)'T' << 16 ) | ( (FT_ULong)'T' << 8 ) | (FT_ULong)'O' ) &&
         tag != (FT_Tag) ( ( (FT_ULong)'t' << 24 ) | ( (FT_ULong)'r' << 16 ) | ( (FT_ULong)'u' << 8 ) | (FT_ULong)'e' ) &&
         tag != (FT_Tag) ( ( (FT_ULong)'t' << 24 ) | ( (FT_ULong)'y' << 16 ) | ( (FT_ULong)'p' << 8 ) | (FT_ULong)'1' ) &&
         tag != (FT_Tag) ( ( (FT_ULong)0xA5 << 24 ) | ( (FT_ULong)'k' << 16 ) | ( (FT_ULong)'b' << 8 ) | (FT_ULong)'d' ) &&
         tag != (FT_Tag) ( ( (FT_ULong)0xA5 << 24 ) | ( (FT_ULong)'l' << 16 ) | ( (FT_ULong)'s' << 8 ) | (FT_ULong)'t' ) &&
         tag != 0x00020000UL )
    {
      do { } while ( 0 );
      return SFNT_Err_Unknown_File_Format;
    }
    face->ttc_header.tag = (FT_Tag) ( ( (FT_ULong)'t' << 24 ) | ( (FT_ULong)'t' << 16 ) | ( (FT_ULong)'c' << 8 ) | (FT_ULong)'f' );
    if ( tag == (FT_Tag) ( ( (FT_ULong)'t' << 24 ) | ( (FT_ULong)'t' << 16 ) | ( (FT_ULong)'c' << 8 ) | (FT_ULong)'f' ) )
    {
      FT_Int n;
      do { } while ( 0 );
      if ( ( ( error = (sub_0000000140966C00( stream, ttc_header_fields, &face->ttc_header )) ) != 0 ) )
        return error;
      do { } while ( 0 );
      if ( face->ttc_header.count == 0 )
        return SFNT_Err_Invalid_Table;
      if ( (FT_ULong)face->ttc_header.count > stream->size / ( 28 + 4 ) )
        return SFNT_Err_Array_Too_Large;
      if ( ( ((face->ttc_header.offsets) = (ft_mem_realloc_c4( memory, sizeof ( *(face->ttc_header.offsets) ), 0, (FT_Long)(face->ttc_header.count), ((void *)0), &error ))), error != 0 ) )
        return error;
      if ( ( ( error = ((sub_0000000140966AE0( stream, (FT_ULong)(face->ttc_header.count * 4L) ))) ) != 0 ) )
        return error;
      for ( n = 0; n < face->ttc_header.count; n++ )
        face->ttc_header.offsets[n] = ( (FT_ULong)FT_Stream_GetULong_c8( stream ) );
      (FT_Stream_ExitFrame_c7( stream ));
    }
    else
    {
      do { } while ( 0 );
      face->ttc_header.version = 1 << 16;
      face->ttc_header.count = 1;
      if ( ( ((face->ttc_header.offsets) = (ft_mem_alloc_c1( memory, (FT_Long)(sizeof ( *(face->ttc_header.offsets) )), &error ))), error != 0 ) )
        return error;
      face->ttc_header.offsets[0] = offset;
    }
    return error;
  }
