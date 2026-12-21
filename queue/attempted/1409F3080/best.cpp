typedef unsigned char FT_Byte;
typedef short FT_Short;
typedef int FT_Int;
typedef long FT_Long;
typedef long FT_Fixed;

// FreeType PS_ParserRec (psaux.h), only cursor and limit
struct PS_ParserRec_FT
{
    FT_Byte* cursor;                        // 0x00
    FT_Byte* base;                          // 0x08
    FT_Byte* limit;                         // 0x10
};
typedef PS_ParserRec_FT* PS_Parser;
#include "/home/claude/scripts/ft/psskip.h"

// FreeType PS_Conv_ToFixed (psconv.c)
FT_Fixed sub_00000001409F1460(FT_Byte** cursor, FT_Byte* limit, FT_Long power_ten);   // 0x00000001409F1460

// FreeType ps_tocoordarray (psobjs.c)
static __forceinline FT_Int ps_tocoordarray(FT_Byte** acur, FT_Byte* limit, FT_Int max_coords, FT_Short* coords)
{
    FT_Byte* cur = *acur;
    FT_Int count = 0;
    FT_Byte c, ender;

    if (cur >= limit)
        goto Exit;

    /* check for the beginning of an array; otherwise, only one number */
    /* will be read                                                     */
    c = *cur;
    ender = 0;

    if (c == '[')
        ender = ']';
    else if (c == '{')
        ender = '}';

    if (ender)
        cur++;

    /* now, read the coordinates */
    while (cur < limit)
    {
        FT_Short dummy;
        FT_Byte* old_cur;

        /* skip whitespace in front of data */
        skip_spaces(&cur, limit);
        if (cur >= limit)
            goto Exit;

        if (*cur == ender)
        {
            cur++;
            break;
        }

        old_cur = cur;

        if (coords && count >= max_coords)
            break;

        /* call PS_Conv_ToFixed() even if coords == NULL */
        /* to properly parse number at `cur'             */
        *(coords ? &coords[count] : &dummy) =
            (FT_Short)(sub_00000001409F1460(&cur, limit, 0) >> 16);

        if (old_cur == cur)
        {
            count = -1;
            goto Exit;
        }
        else
            count++;

        if (!ender)
            break;
    }

Exit:
    *acur = cur;
    return count;
}

// FreeType ps_parser_to_coord_array (psobjs.c)
// 0x00000001409F3080
FT_Int sub_00000001409F3080(PS_Parser parser, FT_Int max_coords, FT_Short* coords)
{
    ps_parser_skip_spaces(parser);
    return ps_tocoordarray(&parser->cursor, parser->limit, max_coords, coords);
}
