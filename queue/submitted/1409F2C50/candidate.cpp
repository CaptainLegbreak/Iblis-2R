// ps_parser_load_field_table from the published source of FreeType 2.9.1 (src/psaux/psobjs.c), with
// ps_parser_to_token_array inlined as the build did, and the record types cut down to the fields used here. It is
// FreeType's own code, not a reconstruction.
// Copyright 1996-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

#define NULL  0
#define FT_UNUSED( arg )  ( (arg) = (arg) )

enum
{
  FT_Err_Ok = 0,
  FT_Err_Ignore = 0xA2
};

typedef unsigned char FT_Byte;
typedef signed int FT_Int;
typedef unsigned int FT_UInt;
typedef unsigned long FT_ULong;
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
} T1_TokenRec;
typedef struct PS_ParserRec_
{
  FT_Byte* cursor;               /* 0x000 */
  unsigned char  unk0x008[0x8];  /* 0x008 */
  FT_Byte* limit;                /* 0x010 */
  FT_Error error;                /* 0x018 */
  unsigned char  unk0x01C[0x74]; /* 0x01C */
} PS_ParserRec;

typedef enum  T1_FieldType_
  {
    T1_FIELD_TYPE_NONE = 0,
    T1_FIELD_TYPE_BOOL,
    T1_FIELD_TYPE_INTEGER,
    T1_FIELD_TYPE_FIXED,
    T1_FIELD_TYPE_FIXED_1000,
    T1_FIELD_TYPE_STRING,
    T1_FIELD_TYPE_KEY,
    T1_FIELD_TYPE_BBOX,
    T1_FIELD_TYPE_MM_BBOX,
    T1_FIELD_TYPE_INTEGER_ARRAY,
    T1_FIELD_TYPE_FIXED_ARRAY,
    T1_FIELD_TYPE_CALLBACK,
    T1_FIELD_TYPE_MAX
  } T1_FieldType;

typedef struct T1_FieldRec_*  T1_Field;
typedef struct  T1_FieldRec_
  {
    const char*         ident;        /* 0x00 */
    int                 location;     /* 0x08 */
    T1_FieldType        type;         /* 0x0C */
    void*               reader;       /* 0x10 */
    FT_UInt             offset;       /* 0x18 */
    FT_Byte             size;         /* 0x1C */
    FT_UInt             array_max;    /* 0x20 */
    FT_UInt             count_offset; /* 0x24 */
    FT_UInt             dict;         /* 0x28 */
  } T1_FieldRec;

#define T1_MAX_TABLE_ELEMENTS  32

// non-original: noalias, link-time code generation knew what this callee does with the memory it is given
__declspec(noalias) void sub_00000001409F2140(PS_Parser parser, T1_Token token);   // 0x00000001409F2140
#define ps_parser_to_token  sub_00000001409F2140
FT_Error sub_00000001409F25B0(PS_Parser parser, const T1_FieldRec* field, void** objects, FT_UInt max_objects, FT_ULong* pflags);   // 0x00000001409F25B0
#define ps_parser_load_field  sub_00000001409F25B0

static __forceinline void
  ps_parser_to_token_array( PS_Parser  parser,
                            T1_Token   tokens,
                            FT_UInt    max_tokens,
                            FT_Int*    pnum_tokens )
  {
    T1_TokenRec  master;


    *pnum_tokens = -1;

    /* this also handles leading whitespace */
    ps_parser_to_token( parser, &master );

    if ( master.type == T1_TOKEN_TYPE_ARRAY )
    {
      FT_Byte*  old_cursor = parser->cursor;
      FT_Byte*  old_limit  = parser->limit;
      T1_Token  cur        = tokens;
      T1_Token  limit      = cur + max_tokens;


      /* don't include outermost delimiters */
      parser->cursor = master.start + 1;
      parser->limit  = master.limit - 1;

      while ( parser->cursor < parser->limit )
      {
        T1_TokenRec  token;


        ps_parser_to_token( parser, &token );
        if ( !token.type )
          break;

        if ( tokens && cur < limit )
          *cur = token;

        cur++;
      }

      *pnum_tokens = (FT_Int)( cur - tokens );

      parser->cursor = old_cursor;
      parser->limit  = old_limit;
    }
  }

// 0x00000001409F2C50
FT_Error sub_00000001409F2C50( PS_Parser parser, const T1_Field field, void** objects, FT_UInt max_objects, FT_ULong* pflags )
  {
    T1_TokenRec  elements[T1_MAX_TABLE_ELEMENTS];
    T1_Token     token;
    FT_Int       num_elements;
    FT_Error     error = FT_Err_Ok;
    FT_Byte*     old_cursor;
    FT_Byte*     old_limit;
    T1_FieldRec  fieldrec = *(T1_Field)field;


    fieldrec.type = T1_FIELD_TYPE_INTEGER;
    if ( field->type == T1_FIELD_TYPE_FIXED_ARRAY ||
         field->type == T1_FIELD_TYPE_BBOX        )
      fieldrec.type = T1_FIELD_TYPE_FIXED;

    ps_parser_to_token_array( parser, elements,
                              T1_MAX_TABLE_ELEMENTS, &num_elements );
    if ( num_elements < 0 )
    {
      error = FT_Err_Ignore;
      goto Exit;
    }
    if ( (FT_UInt)num_elements > field->array_max )
      num_elements = (FT_Int)field->array_max;

    old_cursor = parser->cursor;
    old_limit  = parser->limit;

    /* we store the elements count if necessary;           */
    /* we further assume that `count_offset' can't be zero */
    if ( field->type != T1_FIELD_TYPE_BBOX && field->count_offset != 0 )
      *(FT_Byte*)( (FT_Byte*)objects[0] + field->count_offset ) =
        (FT_Byte)num_elements;

    /* we now load each element, adjusting the field.offset on each one */
    token = elements;
    for ( ; num_elements > 0; num_elements--, token++ )
    {
      parser->cursor = token->start;
      parser->limit  = token->limit;

      error = ps_parser_load_field( parser,
                                    &fieldrec,
                                    objects,
                                    max_objects,
                                    0 );
      if ( error )
        break;

      fieldrec.offset += fieldrec.size;
    }

    FT_UNUSED( pflags );

    parser->cursor = old_cursor;
    parser->limit  = old_limit;

  Exit:
    return error;
  }
