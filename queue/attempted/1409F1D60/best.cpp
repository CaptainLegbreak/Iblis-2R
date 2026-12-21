typedef unsigned char FT_Byte;
typedef int FT_Int;
typedef int FT_Error;

// FreeType PS_ParserRec (psaux.h), only cursor and limit (for psskip.h)
struct PS_ParserRec_FT
{
    FT_Byte* cursor;                        // 0x00
    FT_Byte* base;                          // 0x08
    FT_Byte* limit;                         // 0x10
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
// 0x00000001409F1D60
FT_Error sub_00000001409F1D60(FT_Byte** acur, FT_Byte* limit)
{
    FT_Byte* cur;
    FT_Int embed = 0;
    FT_Error error = 0;

    for (cur = *acur; cur < limit && error == 0; cur++)
    {
        switch (*cur)
        {
        case '{':
            embed++;
            break;

        case '}':
            embed--;
            if (embed == 0)
            {
                cur++;
                goto end;
            }
            break;

        case '(':
            error = sub_00000001409F1C40(&cur, limit);
            break;

        case '<':
            error = skip_string(&cur, limit);
            break;

        case '%':
            skip_comment(&cur, limit);
            break;
        }
    }

end:
    if (embed != 0)
        error = 3; /* Invalid_File_Format */

    *acur = cur;

    return error;
}
