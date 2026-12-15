// FreeType's cff_parse_maxstack (src/cff/cffparse.c), with cff_parse_num inlined and the parser and font dict fields
// it touches.

typedef unsigned char FT_Byte;
typedef long FT_Long;
typedef unsigned int FT_UInt;
typedef unsigned int FT_UInt32;
typedef short FT_Short;
typedef int FT_Error;

struct CFF_ParserRec_
{
    void* library;                          // 0x00
    FT_Byte* start;                         // 0x08
    FT_Byte* limit;                         // 0x10
    FT_Byte* cursor;                        // 0x18
    FT_Byte** stack;                        // 0x20
    FT_Byte** top;                          // 0x28
    FT_UInt stackSize;                      // 0x30
    FT_UInt object_code;                    // 0x34
    void* object;                           // 0x38
};
typedef CFF_ParserRec_* CFF_Parser;

struct CFF_FontRecDictRec_
{
    unsigned char pad00[0xB8];
    FT_UInt maxstack;                       // 0xB8
};
typedef CFF_FontRecDictRec_* CFF_FontRecDict;

enum
{
    FT_Err_Ok = 0,
    FT_Err_Invalid_File_Format = 3,
    CFF2_MAX_STACK = 513,
    CFF2_DEFAULT_STACK = 513,
};

FT_Long sub_00000001409DD4F0(FT_Byte* start, FT_Byte* limit, FT_Long power_ten, FT_Long* scaling);   // 0x00000001409DD4F0
FT_Long sub_00000001409DD440(FT_Byte* start, FT_Byte* limit);   // 0x00000001409DD440

// cff_parse_num
static inline FT_Long cff_parse_num(CFF_Parser parser, FT_Byte** d)
{
    if (**d == 30)
    {
        // binary-coded decimal is truncated to integer
        return sub_00000001409DD4F0(*d, parser->limit, 0, nullptr) >> 16;
    }
    else if (**d == 255)
    {
        // 16.16 fixed point, rounded to an integer
        return (FT_Short)((((FT_UInt32) * (d[0] + 1) << 24) |
                           ((FT_UInt32) * (d[0] + 2) << 16) |
                           ((FT_UInt32) * (d[0] + 3) << 8) |
                           (FT_UInt32) * (d[0] + 4)) + 0x8000U) >> 16;
    }
    else
        return sub_00000001409DD440(*d, parser->limit);
}

// cff_parse_maxstack
// 0x00000001409DE600
FT_Error sub_00000001409DE600(CFF_Parser parser)
{
    FT_Byte** data = parser->stack;
    CFF_FontRecDict dict = (CFF_FontRecDict)parser->object;
    FT_Error error = FT_Err_Ok;

    if (!dict)
    {
        error = FT_Err_Invalid_File_Format;
        goto Exit;
    }

    dict->maxstack = (FT_UInt)cff_parse_num(parser, data++);
    if (dict->maxstack > CFF2_MAX_STACK)
        dict->maxstack = CFF2_MAX_STACK;
    if (dict->maxstack < CFF2_DEFAULT_STACK)
        dict->maxstack = CFF2_DEFAULT_STACK;

Exit:
    return error;
}
