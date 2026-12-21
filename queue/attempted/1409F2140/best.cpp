typedef unsigned char FT_Byte;
typedef int FT_Int;
typedef int FT_Error;

// FreeType PS_ParserRec (psaux.h)
struct PS_ParserRec_FT
{
    FT_Byte* cursor;                        // 0x00
    FT_Byte* base;                          // 0x08
    FT_Byte* limit;                         // 0x10
    FT_Error error;                         // 0x18
};
typedef PS_ParserRec_FT* PS_Parser;
#include "/home/claude/scripts/ft/psskip.h"

// FreeType T1_TokenRec (psaux.h)
struct T1_TokenRec_FT
{
    FT_Byte* start;                         // 0x00
    FT_Byte* limit;                         // 0x08
    int type;                               // 0x10 T1_TokenType
};
typedef T1_TokenRec_FT* T1_Token;

// FreeType skip_literal_string (psobjs.c)
FT_Error sub_00000001409F1C40(FT_Byte** acur, FT_Byte* limit);   // 0x00000001409F1C40
// iblis: differs FreeType skip_literal_string walks FT_Byte pointers and returns an FT_Error
// FreeType skip_procedure (psobjs.c)
FT_Error sub_00000001409F1D60(FT_Byte** acur, FT_Byte* limit);   // 0x00000001409F1D60
// FreeType ps_parser_skip_PS_token (psobjs.c)
void sub_00000001409F1EE0(PS_Parser parser);   // 0x00000001409F1EE0

// FreeType ps_parser_to_token (psobjs.c)
// 0x00000001409F2140
void sub_00000001409F2140(PS_Parser parser, T1_Token token)
{
    FT_Byte* cur;
    FT_Byte* limit;
    FT_Int embed;

    token->type = 0; /* T1_TOKEN_TYPE_NONE */
    token->start = 0;
    token->limit = 0;

    /* first of all, skip leading whitespace */
    ps_parser_skip_spaces(parser);

    cur = parser->cursor;
    limit = parser->limit;

    if (cur >= limit)
        return;

    switch (*cur)
    {
        /************* check for literal string *****************/
    case '(':
        token->type = 2; /* T1_TOKEN_TYPE_STRING */
        token->start = cur;

        {
            /* the build keeps cur in a register outside the two skip calls */
            FT_Byte* p = cur;

            if (sub_00000001409F1C40(&p, limit) == 0)
                token->limit = p;
            cur = p;
        }
        break;

        /************* check for programs/array *****************/
    case '{':
        token->type = 3; /* T1_TOKEN_TYPE_ARRAY */
        token->start = cur;

        {
            FT_Byte* p = cur;

            if (sub_00000001409F1D60(&p, limit) == 0)
                token->limit = p;
            cur = p;
        }
        break;

        /************* check for table/array ********************/
    case '[':
        token->type = 3; /* T1_TOKEN_TYPE_ARRAY */
        embed = 1;
        token->start = cur++;

        /* we need this to catch `[ ]' */
        parser->cursor = cur;
        ps_parser_skip_spaces(parser);
        cur = parser->cursor;

        while (cur < limit && !parser->error)
        {
            /* XXX: this is wrong because it does not      */
            /*      skip comments, procedures, and strings */
            if (*cur == '[')
                embed++;
            else if (*cur == ']')
            {
                embed--;
                if (embed <= 0)
                {
                    token->limit = ++cur;
                    break;
                }
            }

            parser->cursor = cur;
            sub_00000001409F1EE0(parser);
            /* we need this to catch `[XXX ]' */
            ps_parser_skip_spaces(parser);
            cur = parser->cursor;
        }
        break;

        /* ************ otherwise, it is any token **************/
    default:
        token->start = cur;
        token->type = (*cur == '/') ? 4 : 1; /* T1_TOKEN_TYPE_KEY : T1_TOKEN_TYPE_ANY */
        sub_00000001409F1EE0(parser);
        cur = parser->cursor;
        if (!parser->error)
            token->limit = cur;
    }

    if (!token->limit)
    {
        token->start = 0;
        token->type = 0; /* T1_TOKEN_TYPE_NONE */
    }

    parser->cursor = cur;
}
