typedef unsigned char FT_Byte;
typedef int FT_Int;
typedef long FT_Fixed;

// FreeType PS_ParserRec (psaux.h), only cursor and limit
struct PS_ParserRec_FT
{
    FT_Byte* cursor;                        // 0x00
    FT_Byte* base;                          // 0x08
    FT_Byte* limit;                         // 0x10
};
typedef PS_ParserRec_FT* PS_Parser;

// FreeType ps_tofixedarray (psobjs.c)
FT_Int sub_000000014097F850(FT_Byte** acur, FT_Byte* limit, FT_Int max_values, FT_Fixed* values, FT_Int power_ten);   // 0x000000014097F850

#define IS_PS_NEWLINE(ch) ((ch) == '\r' || (ch) == '\n')
#define IS_PS_SPACE(ch) ((ch) == ' ' || IS_PS_NEWLINE(ch) || (ch) == '\t' || (ch) == '\f' || (ch) == '\0')

// FreeType skip_comment (psobjs.c)
static __forceinline void skip_comment(FT_Byte** acur, FT_Byte* limit)
{
    FT_Byte* cur = *acur;

    while (cur < limit)
    {
        if (IS_PS_NEWLINE(*cur))
            break;
        cur++;
    }

    *acur = cur;
}

// FreeType skip_spaces (psobjs.c)
static __forceinline void skip_spaces(FT_Byte** acur, FT_Byte* limit)
{
    FT_Byte* cur = *acur;

    while (cur < limit)
    {
        if (!IS_PS_SPACE(*cur))
        {
            if (*cur == '%')
                /* According to the PLRM, a comment is equal to a space. */
                skip_comment(&cur, limit);
            else
                break;
        }
        cur++;
    }

    *acur = cur;
}

// FreeType ps_parser_skip_spaces (psobjs.c)
static __forceinline void ps_parser_skip_spaces(PS_Parser parser)
{
    skip_spaces(&parser->cursor, parser->limit);
}

// FreeType ps_parser_to_fixed_array (psobjs.c)
// 0x00000001409805F0
FT_Int sub_00000001409805F0(PS_Parser parser, FT_Int max_values, FT_Fixed* values, FT_Int power_ten)
{
    ps_parser_skip_spaces(parser);
    return sub_000000014097F850(&parser->cursor, parser->limit, max_values, values, power_ten);
}
