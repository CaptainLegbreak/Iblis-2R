typedef unsigned char FT_Byte;
typedef int FT_Int;
typedef unsigned int FT_UInt;

// FreeType PS_ParserRec (psaux.h), only cursor and limit
struct PS_ParserRec_FT
{
    FT_Byte* cursor;                        // 0x00
    FT_Byte* base;                          // 0x08
    FT_Byte* limit;                         // 0x10
};
typedef PS_ParserRec_FT* PS_Parser;

// FreeType T1_TokenRec (psaux.h)
struct T1_TokenRec_FT
{
    FT_Byte* start;                         // 0x00
    FT_Byte* limit;                         // 0x08
    int type;                               // 0x10 T1_TokenType
};
typedef T1_TokenRec_FT* T1_Token;

// FreeType ps_parser_to_token (psobjs.c)
void sub_000000014097F530(PS_Parser parser, T1_Token token);   // 0x000000014097F530

// FreeType ps_parser_to_token_array (psobjs.c)
// 0x000000014097F740
void sub_000000014097F740(PS_Parser parser, T1_Token tokens, FT_UInt max_tokens, FT_Int* pnum_tokens)
{
    T1_TokenRec_FT master;

    *pnum_tokens = -1;

    /* this also handles leading whitespace */
    sub_000000014097F530(parser, &master);

    if (master.type == 3) /* T1_TOKEN_TYPE_ARRAY */
    {
        FT_Byte* old_cursor = parser->cursor;
        FT_Byte* old_limit = parser->limit;
        T1_Token cur = tokens;
        T1_Token limit = cur + max_tokens;

        /* don't include outermost delimiters */
        parser->cursor = master.start + 1;
        parser->limit = master.limit - 1;

        while (parser->cursor < parser->limit)
        {
            /* the build reuses master's stack slot for the loop token */
            sub_000000014097F530(parser, &master);
            if (!master.type)
                break;

            if (tokens && cur < limit)
                *cur = master;

            cur++;
        }

        *pnum_tokens = (FT_Int)(cur - tokens);

        parser->cursor = old_cursor;
        parser->limit = old_limit;
    }
}
