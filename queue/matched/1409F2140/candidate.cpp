// ps_parser_to_token from the published source of FreeType 2.9.1 (src/psaux/psobjs.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 1996-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

#define NULL  0
#define IS_PS_NEWLINE( ch ) \
  ( (ch) == '\r' ||         \
    (ch) == '\n' )
#define IS_PS_SPACE( ch )  \
  ( (ch) == ' '         || \
    IS_PS_NEWLINE( ch ) || \
    (ch) == '\t'        || \
    (ch) == '\f'        || \
    (ch) == '\0' )
#define IS_OCTAL_DIGIT( c ) ( '0' <= (c) && (c) <= '7' )
#define IS_PS_DIGIT( ch )        \
  ( (ch) >= '0' && (ch) <= '9' )
#define IS_PS_XDIGIT( ch )            \
  ( IS_PS_DIGIT( ch )              || \
    ( (ch) >= 'A' && (ch) <= 'F' ) || \
    ( (ch) >= 'a' && (ch) <= 'f' ) )
#define IS_PS_SPECIAL( ch )       \
  ( (ch) == '/'                || \
    (ch) == '(' || (ch) == ')' || \
    (ch) == '<' || (ch) == '>' || \
    (ch) == '[' || (ch) == ']' || \
    (ch) == '{' || (ch) == '}' || \
    (ch) == '%'                )
#define IS_PS_DELIM( ch )  \
  ( IS_PS_SPACE( ch )   || \
    IS_PS_SPECIAL( ch ) )

enum
{
  FT_Err_Ok = 0,
  FT_Err_Invalid_File_Format = 3
};

typedef unsigned char FT_Byte;
typedef signed int FT_Int;
typedef int FT_Error;
typedef struct PS_ParserRec_* PS_Parser;
typedef struct T1_TokenRec_* T1_Token;
typedef enum T1_TokenType_
  {
    T1_TOKEN_TYPE_NONE = 0,
    T1_TOKEN_TYPE_ANY,
    T1_TOKEN_TYPE_STRING,
    T1_TOKEN_TYPE_ARRAY,
    T1_TOKEN_TYPE_KEY,
    T1_TOKEN_TYPE_MAX
  } T1_TokenType;
typedef struct T1_TokenRec_
{
  FT_Byte* start;               /* 0x000 */
  FT_Byte* limit;               /* 0x008 */
  T1_TokenType type;            /* 0x010 */
  unsigned char  unk0x014[0x4]; /* 0x014 */
} T1_TokenRec;
typedef struct PS_ParserRec_
{
  FT_Byte* cursor;               /* 0x000 */
  unsigned char  unk0x008[0x8];  /* 0x008 */
  FT_Byte* limit;                /* 0x010 */
  FT_Error error;                /* 0x018 */
  unsigned char  unk0x01C[0x74]; /* 0x01C */
} PS_ParserRec;

static __forceinline void skip_comment(FT_Byte* *acur, FT_Byte* limit)
{
  FT_Byte*  cur = *acur;

  while ( cur < limit )
  {
    if ( IS_PS_NEWLINE( *cur ) )
      break;
    cur++;
  }

  *acur = cur;
}

static __forceinline void skip_spaces(FT_Byte* *acur, FT_Byte* limit)
{
  FT_Byte*  cur = *acur;

  while ( cur < limit )
  {
    if ( !IS_PS_SPACE( *cur ) )
    {
      if ( *cur == '%' )
        /* According to the PLRM, a comment is equal to a space. */
        skip_comment( &cur, limit );
      else
        break;
    }
    cur++;
  }

  *acur = cur;
}

static __forceinline void ps_parser_skip_spaces(PS_Parser parser)
{
  skip_spaces( &parser->cursor, parser->limit );
}

// skip_literal_string
// 0x00000001409F1C40
static __declspec(noinline) FT_Error sub_00000001409F1C40(FT_Byte* *acur, FT_Byte* limit)
{
  FT_Byte*      cur   = *acur;
  FT_Int        embed = 0;
  FT_Error      error = FT_Err_Invalid_File_Format;
  unsigned int  i;

  while ( cur < limit )
  {
    FT_Byte  c = *cur;

    cur++;

    if ( c == '\\' )
    {
      /* Red Book 3rd ed., section `Literal Text Strings', p. 29:     */
      /* A backslash can introduce three different types              */
      /* of escape sequences:                                         */
      /*   - a special escaped char like \r, \n, etc.                 */
      /*   - a one-, two-, or three-digit octal number                */
      /*   - none of the above in which case the backslash is ignored */

      if ( cur == limit )
        /* error (or to be ignored?) */
        break;

      switch ( *cur )
      {
        /* skip `special' escape */
      case 'n':
      case 'r':
      case 't':
      case 'b':
      case 'f':
      case '\\':
      case '(':
      case ')':
        cur++;
        break;

      default:
        /* skip octal escape or ignore backslash */
        for ( i = 0; i < 3 && cur < limit; i++ )
        {
          if ( !IS_OCTAL_DIGIT( *cur ) )
            break;

          cur++;
        }
      }
    }
    else if ( c == '(' )
      embed++;
    else if ( c == ')' )
    {
      embed--;
      if ( embed == 0 )
      {
        error = FT_Err_Ok;
        break;
      }
    }
  }

  *acur = cur;

  return error;
}

static __forceinline FT_Error skip_string(FT_Byte* *acur, FT_Byte* limit)
{
  FT_Byte*  cur = *acur;
  FT_Error  err =  FT_Err_Ok;

  while ( ++cur < limit )
  {
    /* All whitespace characters are ignored. */
    skip_spaces( &cur, limit );
    if ( cur >= limit )
      break;

    if ( !IS_PS_XDIGIT( *cur ) )
      break;
  }

  if ( cur < limit && *cur != '>' )
  {
    err = FT_Err_Invalid_File_Format;
  }
  else
    cur++;

  *acur = cur;
  return err;
}

// skip_procedure
// 0x00000001409F1D60
static __declspec(noinline) FT_Error sub_00000001409F1D60(FT_Byte* *acur, FT_Byte* limit)
{
  FT_Byte*  cur;
  FT_Int    embed = 0;
  FT_Error  error = FT_Err_Ok;

  for ( cur = *acur; cur < limit && error == FT_Err_Ok; cur++ )
  {
    switch ( *cur )
    {
    case '{':
      embed++;
      break;

    case '}':
      embed--;
      if ( embed == 0 )
      {
        cur++;
        goto end;
      }
      break;

    case '(':
      error = sub_00000001409F1C40( &cur, limit );
      break;

    case '<':
      error = skip_string( &cur, limit );
      break;

    case '%':
      skip_comment( &cur, limit );
      break;
    }
  }

end:
  if ( embed != 0 )
    error = FT_Err_Invalid_File_Format;

  *acur = cur;

  return error;
}

// ps_parser_skip_PS_token
// 0x00000001409F1EE0
static __declspec(noinline) void sub_00000001409F1EE0(PS_Parser parser)
{
  /* Note: PostScript allows any non-delimiting, non-whitespace        */
  /*       character in a name (PS Ref Manual, 3rd ed, p31).           */
  /*       PostScript delimiters are (, ), <, >, [, ], {, }, /, and %. */

  FT_Byte*  cur   = parser->cursor;
  FT_Byte*  limit = parser->limit;
  FT_Error  error = FT_Err_Ok;

  skip_spaces( &cur, limit );             /* this also skips comments */
  if ( cur >= limit )
    goto Exit;

  /* self-delimiting, single-character tokens */
  if ( *cur == '[' || *cur == ']' )
  {
    cur++;
    goto Exit;
  }

  /* skip balanced expressions (procedures and strings) */

  if ( *cur == '{' )                              /* {...} */
  {
    error = sub_00000001409F1D60( &cur, limit );
    goto Exit;
  }

  if ( *cur == '(' )                              /* (...) */
  {
    error = sub_00000001409F1C40( &cur, limit );
    goto Exit;
  }

  if ( *cur == '<' )                              /* <...> */
  {
    if ( cur + 1 < limit && *(cur + 1) == '<' )   /* << */
    {
      cur++;
      cur++;
    }
    else
      error = skip_string( &cur, limit );

    goto Exit;
  }

  if ( *cur == '>' )
  {
    cur++;
    if ( cur >= limit || *cur != '>' )             /* >> */
    {
      error = FT_Err_Invalid_File_Format;
      goto Exit;
    }
    cur++;
    goto Exit;
  }

  if ( *cur == '/' )
    cur++;

  /* anything else */
  while ( cur < limit )
  {
    /* *cur might be invalid (e.g., ')' or '}'), but this   */
    /* is handled by the test `cur == parser->cursor' below */
    if ( IS_PS_DELIM( *cur ) )
      break;

    cur++;
  }

Exit:
  if ( cur < limit && cur == parser->cursor )
  {

    error = FT_Err_Invalid_File_Format;
  }

  if ( cur > limit )
    cur = limit;

  parser->error  = error;
  parser->cursor = cur;
}

// 0x00000001409F2140
void sub_00000001409F2140(PS_Parser parser, T1_Token token)
{
  FT_Byte*  cur;
  FT_Byte*  limit;
  FT_Int    embed;

  token->type  = T1_TOKEN_TYPE_NONE;
  token->start = NULL;
  token->limit = NULL;

  /* first of all, skip leading whitespace */
  ps_parser_skip_spaces( parser );

  cur   = parser->cursor;
  limit = parser->limit;

  if ( cur >= limit )
    return;

  switch ( *cur )
  {
    /************* check for literal string *****************/
  case '(':
    token->type  = T1_TOKEN_TYPE_STRING;
    token->start = cur;

    if ( sub_00000001409F1C40( &cur, limit ) == FT_Err_Ok )
      token->limit = cur;
    break;

    /************* check for programs/array *****************/
  case '{':
    token->type  = T1_TOKEN_TYPE_ARRAY;
    token->start = cur;

    if ( sub_00000001409F1D60( &cur, limit ) == FT_Err_Ok )
      token->limit = cur;
    break;

    /************* check for table/array ********************/
    /* XXX: in theory we should also look for "<<"          */
    /*      since this is semantically equivalent to "[";   */
    /*      in practice it doesn't matter (?)               */
  case '[':
    token->type  = T1_TOKEN_TYPE_ARRAY;
    embed        = 1;
    token->start = cur++;

    /* we need this to catch `[ ]' */
    parser->cursor = cur;
    ps_parser_skip_spaces( parser );
    cur = parser->cursor;

    while ( cur < limit && !parser->error )
    {
      /* XXX: this is wrong because it does not      */
      /*      skip comments, procedures, and strings */
      if ( *cur == '[' )
        embed++;
      else if ( *cur == ']' )
      {
        embed--;
        if ( embed <= 0 )
        {
          token->limit = ++cur;
          break;
        }
      }

      parser->cursor = cur;
      sub_00000001409F1EE0( parser );
      /* we need this to catch `[XXX ]' */
      ps_parser_skip_spaces  ( parser );
      cur = parser->cursor;
    }
    break;

    /* ************ otherwise, it is any token **************/
  default:
    token->start = cur;
    token->type  = ( *cur == '/' ) ? T1_TOKEN_TYPE_KEY : T1_TOKEN_TYPE_ANY;
    sub_00000001409F1EE0( parser );
    cur = parser->cursor;
    if ( !parser->error )
      token->limit = cur;
  }

  if ( !token->limit )
  {
    token->start = NULL;
    token->type  = T1_TOKEN_TYPE_NONE;
  }

  parser->cursor = cur;
}
