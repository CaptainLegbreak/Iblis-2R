typedef unsigned char FT_Byte;
typedef unsigned char FT_Bool;
typedef signed char FT_Char;
typedef int FT_Error;
typedef unsigned int FT_UInt;
typedef unsigned long FT_ULong;
typedef unsigned long long FT_Offset;

// FreeType PS_ParserRec (psaux.h), only cursor and limit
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



// FreeType ft_char_table (psconv.c)
extern const FT_Char g_000000014157E3D0[128];   // 0x000000014157E3D0
#define ft_char_table g_000000014157E3D0

// FreeType PS_Conv_ASCIIHexDecode (psconv.c)
static __forceinline FT_UInt PS_Conv_ASCIIHexDecode(FT_Byte** cursor, FT_Byte* limit, FT_Byte* buffer, FT_Offset n)
{
    FT_Byte* p;
    FT_UInt r = 0;
    FT_UInt w = 0;
    FT_UInt pad = 0x01;

    n *= 2;

    p = *cursor;

    if (p >= limit)
        return 0;

    if (n > (FT_UInt)(limit - p))
        n = (FT_UInt)(limit - p);

    /* we try to process two nibbles at a time to be as fast as possible */
    for (; r < n; r++)
    {
        FT_UInt c = p[r];

        if (IS_PS_SPACE(c))
            continue;

        if (c >= 0x80)
            break;

        c = (FT_UInt)ft_char_table[c & 0x7F];
        if (c >= 16)
            break;

        pad = (pad << 4) | c;
        if (pad & 0x100)
        {
            buffer[w++] = (FT_Byte)pad;
            pad = 0x01;
        }
    }

    if (pad != 0x01)
        buffer[w++] = (FT_Byte)(pad << 4);

    *cursor = p + r;

    return w;
}

// FreeType ps_parser_to_bytes (psobjs.c)
// 0x0000000140980290
FT_Error sub_0000000140980290(PS_Parser parser, FT_Byte* bytes, FT_Offset max_bytes, FT_ULong* pnum_bytes, FT_Bool delimiters)
{
    FT_Error error = 0;
    FT_Byte* cur;

    ps_parser_skip_spaces(parser);
    cur = parser->cursor;

    if (cur >= parser->limit)
        goto Exit;

    if (delimiters)
    {
        if (*cur != '<')
        {
            error = 3; /* Invalid_File_Format */
            goto Exit;
        }

        cur++;
    }

    *pnum_bytes = PS_Conv_ASCIIHexDecode(&cur, parser->limit, bytes, max_bytes);

    if (delimiters)
    {
        if (cur < parser->limit && *cur != '>')
        {
            error = 3; /* Invalid_File_Format */
            goto Exit;
        }

        cur++;
    }

    parser->cursor = cur;

Exit:
    return error;
}
