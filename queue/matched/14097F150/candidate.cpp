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
// needs FT_Byte and PS_Parser (PS_ParserRec_FT: cursor 0, base 8, limit 0x10)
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



// this build tests hex digits as three ranges in the order 0-9, A-F, a-f
#define ft_isxdigit(x) (((x) >= '0' && (x) <= '9') || \
                        ((x) >= 'A' && (x) <= 'F') || \
                        ((x) >= 'a' && (x) <= 'f'))

// FreeType skip_literal_string (psobjs.c)
FT_Error sub_000000014097F030(FT_Byte** acur, FT_Byte* limit);   // 0x000000014097F030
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
// 0x000000014097F150
FT_Error sub_000000014097F150(FT_Byte** acur, FT_Byte* limit)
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
            error = sub_000000014097F030(&cur, limit);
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
