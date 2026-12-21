extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
typedef unsigned char FT_Byte;
typedef unsigned char FT_Bool;
typedef short FT_Short;
typedef int FT_Int;
typedef int FT_Int32;
typedef unsigned int FT_UInt;
typedef unsigned int FT_UInt32;
typedef long FT_Long;
typedef unsigned long FT_ULong;
typedef long FT_Fixed;
typedef long long FT_PtrDist;
typedef int FT_Error;
#include "/home/claude/scripts/ft/ftmem.h"
#include "/home/claude/scripts/ft/ftrealloc.h"
#define FT_REALLOC(ptr, cursz, newsz) FT_MEM_SET_ERROR((ptr) = (decltype(ptr))ft_mem_realloc(memory, 1, (FT_Long)(cursz), (FT_Long)(newsz), (ptr), &error))

// FreeType CFF_FontRec, up to memory
struct CFF_FontRec_Mem_FT
{
    void* library;                          // 0x00
    void* stream;                           // 0x08
    FT_Memory memory;                       // 0x10
};
// FreeType CFF_BlendRec
struct CFF_BlendRec_FT
{
    FT_Bool builtBV;                        // 0x00
    FT_Bool usedBV;                         // 0x01
    CFF_FontRec_Mem_FT* font;               // 0x08
    FT_UInt lastVsindex;                    // 0x10
    FT_UInt lenNDV;                         // 0x14
    FT_Fixed* lastNDV;                      // 0x18
    FT_UInt lenBV;                          // 0x20
    FT_Int32* BV;                           // 0x28
};
typedef CFF_BlendRec_FT* CFF_Blend;
// FreeType CFF_SubFontRec, only what this function uses
struct CFF_SubFontRec_Blend_FT
{
    char unk0x000[0x238];
    CFF_BlendRec_FT blend;                  // 0x238
    char unk0x268[0x278 - 0x268];
    FT_Byte* blend_stack;                   // 0x278
    FT_Byte* blend_top;                     // 0x280
    FT_UInt blend_used;                     // 0x288
    FT_UInt blend_alloc;                    // 0x28C
};
typedef CFF_SubFontRec_Blend_FT* CFF_SubFont;
// FreeType CFF_ParserRec, up to top
struct CFF_ParserRec_FT
{
    void* library;                          // 0x00
    FT_Byte* start;                         // 0x08
    FT_Byte* limit;                         // 0x10
    FT_Byte* cursor;                        // 0x18
    FT_Byte** stack;                        // 0x20
    FT_Byte** top;                          // 0x28
};
typedef CFF_ParserRec_FT* CFF_Parser;

int sub_00000001409DD440(const unsigned char* pData, const unsigned char* pEnd);   // 0x00000001409DD440
FT_Fixed sub_00000001409DD4F0(FT_Byte* start, FT_Byte* limit, FT_Long power_ten, FT_Long* scaling);   // 0x00000001409DD4F0

// FreeType cff_parse_num (cffparse.c)
static inline FT_Long cff_parse_num(CFF_Parser parser, FT_Byte** d)
{
    if (**d == 30)
    {
        return sub_00000001409DD4F0(*d, parser->limit, 0, 0) >> 16;
    }
    else if (**d == 255)
    {
        return (FT_Short)(
                 ((((FT_UInt32) * (d[0] + 1) << 16) |
                   ((FT_UInt32) * (d[0] + 2) << 8) |
                   (FT_UInt32) * (d[0] + 3)) + 0x80U) >> 8);
    }
    else
        return sub_00000001409DD440(*d, parser->limit);
}

// FreeType cff_blend_doBlend (cffload.c)
// 0x00000001409E08D0
FT_Error sub_00000001409E08D0(CFF_SubFont subFont, CFF_Parser parser, FT_UInt numBlends)
{
    FT_UInt delta;
    FT_UInt base;
    FT_UInt i, j;
    FT_UInt size;

    CFF_Blend blend = &subFont->blend;

    FT_Memory memory = subFont->blend.font->memory;
    FT_Error error = 0;

    FT_UInt numOperands = (FT_UInt)(numBlends * blend->lenBV);
    FT_UInt count = (FT_UInt)(parser->top - 1 - parser->stack);

    if (numOperands > count)
    {
        error = 0xA1;
        goto Exit;
    }

    size = 5 * numBlends;
    if (subFont->blend_used + size > subFont->blend_alloc)
    {
        FT_Byte* blend_stack_old = subFont->blend_stack;
        FT_Byte* blend_top_old = subFont->blend_top;

        if (FT_REALLOC(subFont->blend_stack, subFont->blend_alloc, subFont->blend_alloc + size))
            goto Exit;

        subFont->blend_top = subFont->blend_stack + subFont->blend_used;
        subFont->blend_alloc += size;

        if (blend_stack_old && subFont->blend_stack != blend_stack_old)
        {
            FT_PtrDist offset = subFont->blend_stack - blend_stack_old;
            FT_Byte** p;

            for (p = parser->stack; p < parser->top; p++)
            {
                if (*p >= blend_stack_old && *p < blend_top_old)
                    *p += offset;
            }
        }
    }
    subFont->blend_used += size;

    base = count - numOperands;
    delta = base + numBlends;

    for (i = 0; i < numBlends; i++)
    {
        const FT_Int32* weight = &blend->BV[1];
        FT_UInt32 sum;

        sum = cff_parse_num(parser, &parser->stack[i + base]) * 0x10000;

        for (j = 1; j < blend->lenBV; j++)
            sum += cff_parse_num(parser, &parser->stack[delta++]) * *weight++;

        parser->stack[i + base] = subFont->blend_top;

        *subFont->blend_top++ = 255;
        *subFont->blend_top++ = (FT_Byte)(sum >> 24);
        *subFont->blend_top++ = (FT_Byte)(sum >> 16);
        *subFont->blend_top++ = (FT_Byte)(sum >> 8);
        *subFont->blend_top++ = (FT_Byte)sum;
    }

    parser->top = &parser->stack[base + numBlends];

Exit:
    return error;
}
