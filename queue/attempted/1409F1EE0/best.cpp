typedef unsigned char FT_Byte;
typedef int FT_Int;
typedef int FT_Error;

// FreeType PS_ParserRec (psaux.h), only cursor and limit (for psskip.h)
struct PS_ParserRec_FT
{
    FT_Byte* cursor;                        // 0x00
    FT_Byte* base;                          // 0x08
    FT_Byte* limit;                         // 0x10
    FT_Error error;                         // 0x18
};
typedef PS_ParserRec_FT* PS_Parser;
#include "/home/claude/scripts/ft/psskip.h"

// this build tests hex digits as three ranges in the order 0-9, A-F, a-f
#define ft_isxdigit(x) (((x) >= '0' && (x) <= '9') || \
                        ((x) >= 'A' && (x) <= 'F') || \
                        ((x) >= 'a' && (x) <= 'f'))

// FreeType skip_literal_string (psobjs.c)
FT_Error sub_00000001409F1C40(FT_Byte** acur, FT_Byte* limit);   // 0x00000001409F1C40
// iblis: differs FreeType skip_literal_string walks FT_Byte pointers and returns an FT_Error

// FreeType skip_string (psobjs.c)
static __forceinline FT_Error skip_string(FT_Byte** acur, FT_Byte* limit)
{
    FT_Byte* cur = *acur;
    FT_Error err = 0;

    while (++cur < limit)
    {
        /* All whitespace characters are ignored. */
        skip_spaces(&cur, limit);
        if (cur >= limit)
            break;

        if (!ft_isxdigit(*cur))
            break;
    }

    if (cur < limit && *cur != '>')
    {
        err = 3; /* Invalid_File_Format */
    }
    else
        cur++;

    *acur = cur;
    return err;
}

// FreeType skip_procedure (psobjs.c)
FT_Error sub_00000001409F1D60(FT_Byte** acur, FT_Byte* limit);   // 0x00000001409F1D60

#define IS_PS_SPECIAL(ch) ((ch) == '/' || (ch) == '(' || (ch) == ')' || (ch) == '<' || (ch) == '>' || \
                           (ch) == '[' || (ch) == ']' || (ch) == '{' || (ch) == '}' || (ch) == '%')
#define IS_PS_DELIM(ch) (IS_PS_SPACE(ch) || IS_PS_SPECIAL(ch))

// FreeType ps_parser_skip_PS_token (psobjs.c)
// 0x00000001409F1EE0
void sub_00000001409F1EE0(PS_Parser parser)
{
    /* Note: PostScript allows any non-delimiting, non-whitespace        */
    /*       character in a name (PS Ref Manual, 3rd ed, p31).           */
    /*       PostScript delimiters are (, ), <, >, [, ], {, }, /, and %. */

    FT_Byte* cur = parser->cursor;
    FT_Byte* start = cur;
    FT_Byte* limit = parser->limit;
    FT_Error error = 0;
    FT_Byte* tmp;

    skip_spaces(&cur, limit); /* this also skips comments */
    if (cur >= limit)
        goto Exit;

    /* self-delimiting, single-character tokens */
    if (*cur == '[' || *cur == ']')
    {
        cur++;
        goto Exit;
    }

    /* skip balanced expressions (procedures and strings) */

    if (*cur == '{') /* {...} */
    {
        tmp = cur;
        error = sub_00000001409F1D60(&tmp, limit);
        cur = tmp;
        goto Exit;
    }

    if (*cur == '(') /* (...) */
    {
        tmp = cur;
        error = sub_00000001409F1C40(&tmp, limit);
        cur = tmp;
        goto Exit;
    }

    if (*cur == '<') /* <...> */
    {
        if (cur + 1 < limit && *(cur + 1) == '<') /* << */
        {
            cur++;
            cur++;
        }
        else
            error = skip_string(&cur, limit);

        goto Exit;
    }

    if (*cur == '>')
    {
        cur++;
        if (cur >= limit || *cur != '>') /* >> */
        {
            error = 3; /* Invalid_File_Format */
            goto Exit;
        }
        cur++;
        goto Exit;
    }

    if (*cur == '/')
        cur++;

    /* anything else */
    while (cur < limit)
    {
        /* *cur might be invalid (e.g., ')' or '}'), but this   */
        /* is handled by the test `cur == parser->cursor' below */
        if (IS_PS_DELIM(*cur))
            break;

        cur++;
    }

Exit:
    /* the build compares against the cursor it read on entry (LTCG knows the skips leave parser alone) */
    if (cur < limit && cur == start)
    {
        error = 3; /* Invalid_File_Format */
    }

    if (cur > limit)
        cur = limit;

    parser->error = error;
    parser->cursor = cur;
}
