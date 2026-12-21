typedef unsigned char FT_Byte;
typedef unsigned char FT_Bool;
typedef char FT_Char;
typedef unsigned short FT_UShort;
typedef int FT_Int;
typedef unsigned int FT_UInt;
typedef unsigned int FT_UInt32;
typedef long FT_Long;
typedef unsigned long FT_ULong;
typedef long FT_Fixed;
typedef int FT_Error;
#include "/home/claude/scripts/ft/ftmem.h"
#include "/home/claude/scripts/ft/ftrealloc.h"
#include "/home/claude/scripts/ft/cffindex.h"

FT_Error sub_00000001409D9670(FT_Stream stream, FT_ULong pos, FT_Byte* buffer, FT_ULong count);   // 0x00000001409D9670
// iblis: differs FreeType FT_Stream_ReadAt; this unit names the stream record FT_StreamRec_FT
FT_Error sub_00000001409D96F0(FT_Stream stream, FT_ULong count);   // 0x00000001409D96F0
// iblis: differs FreeType FT_Stream_EnterFrame; this unit names the stream record FT_StreamRec_FT
#include "/home/claude/scripts/ft/ftstream_inl.h"

#define FT_BYTE_U16(p, i, s) ((unsigned short)(((const FT_Byte*)(p))[(i)]) << (s))
#define FT_PEEK_USHORT(p) ((unsigned short)(FT_BYTE_U16(p, 0, 8) | FT_BYTE_U16(p, 1, 0)))
#define FT_NEXT_USHORT(buffer) ((unsigned short)(buffer += 2, FT_PEEK_USHORT(buffer - 2)))

// FreeType FT_Stream_ReadUShort (ftstream.c), inlined
static __forceinline FT_UShort FT_Stream_ReadUShort(FT_Stream stream, FT_Error* error)
{
    FT_Byte reads[2];
    FT_Byte* p = 0;
    FT_UShort result = 0;

    *error = 0;

    if (stream->pos + 1 < stream->size)
    {
        if (stream->read)
        {
            if (stream->read(stream, stream->pos, reads, 2L) != 2L)
                goto Fail;

            p = reads;
        }
        else
            p = stream->base + stream->pos;

        if (p)
            result = FT_NEXT_USHORT(p);
    }
    else
        goto Fail;

    stream->pos += 2;

    return result;

Fail:
    *error = 0x55; /* Invalid_Stream_Operation */

    return 0;
}
#define FT_READ_USHORT(var) (var = FT_Stream_ReadUShort(stream, &error), error != 0)
#define FT_STREAM_POS() (stream->pos)
// FreeType FT_Stream_Skip (ftstream.c), inlined
static __forceinline FT_Error FT_Stream_Skip(FT_Stream stream, FT_Long distance)
{
    if (distance < 0)
        return 0x55;

    return FT_Stream_Seek(stream, (FT_ULong)(stream->pos + distance));
}
#define FT_STREAM_SKIP(distance) FT_SET_ERROR(FT_Stream_Skip(stream, distance))

struct TT_FaceRec_FT;
typedef TT_FaceRec_FT* TT_Face;
typedef FT_Error (*TT_Loader_GotoTableFunc)(TT_Face face, FT_ULong tag, FT_Stream stream, FT_ULong* length);

// FreeType TT_Post_25Rec / TT_Post_NamesRec (tttypes.h)
struct TT_Post_25Rec_FT
{
    FT_UShort num_glyphs;                   // 0x00
    FT_Char* offsets;                       // 0x08
};
typedef TT_Post_25Rec_FT* TT_Post_25;
struct TT_Post_NamesRec_FT
{
    FT_Bool loaded;                         // 0x00
    union
    {
        TT_Post_25Rec_FT format_25;
        FT_Byte format_20[0x18];
    } names;                                // 0x08
};

// FreeType TT_FaceRec, the fields used here
struct TT_FaceRec_FT
{
    FT_Byte pad_0[0xA0];
    FT_Stream stream;                       // 0xA0 root.stream
    FT_Byte pad_A8[0x174 - 0xA8];
    FT_UShort numGlyphs;                    // 0x174 max_profile.numGlyphs
    FT_Byte pad_176[0x270 - 0x176];
    FT_Fixed FormatType;                    // 0x270 postscript.FormatType
    FT_Byte pad_274[0x2A0 - 0x274];
    TT_Loader_GotoTableFunc goto_table;     // 0x2A0
    FT_Byte pad_2A8[0x350 - 0x2A8];
    TT_Post_NamesRec_FT postscript_names;   // 0x350
};

#define TTAG_post 0x706F7374UL

// FreeType load_format_20 (ttpost.c)
FT_Error sub_00000001409EDE70(TT_Face face, FT_Stream stream, FT_ULong post_limit);   // 0x00000001409EDE70

// FreeType load_format_25 (ttpost.c)
static __forceinline FT_Error load_format_25(TT_Face face, FT_Stream stream, FT_ULong post_limit)
{
    FT_Memory memory = stream->memory;
    FT_Error error;

    FT_Int num_glyphs;
    FT_Char* offset_table = 0;

    (void)post_limit;

    /* UNDOCUMENTED!  This value appears only in the Apple TT specs. */
    if (FT_READ_USHORT(num_glyphs))
        goto Exit;

    /* check the number of glyphs */
    if (num_glyphs > face->numGlyphs ||
        num_glyphs > 258 ||
        num_glyphs < 1)
    {
        error = 3; /* Invalid_File_Format */
        goto Exit;
    }

    if (FT_NEW_ARRAY(offset_table, num_glyphs) ||
        FT_STREAM_READ(offset_table, num_glyphs))
        goto Fail;

    /* now check the offset table */
    {
        FT_Int n;

        for (n = 0; n < num_glyphs; n++)
        {
            FT_Long idx = (FT_Long)n + offset_table[n];

            if (idx < 0 || idx > num_glyphs)
            {
                error = 3; /* Invalid_File_Format */
                goto Fail;
            }
        }
    }

    /* OK, set table fields and exit successfully */
    {
        TT_Post_25 table = &face->postscript_names.names.format_25;

        table->num_glyphs = (FT_UShort)num_glyphs;
        table->offsets = offset_table;
    }

    return 0;

Fail:
    FT_FREE(offset_table);

Exit:
    return error;
}

// FreeType load_post_names (ttpost.c)
// 0x00000001409EE2D0
FT_Error sub_00000001409EE2D0(TT_Face face)
{
    FT_Stream stream;
    FT_Error error;
    FT_Fixed format;
    FT_ULong post_len;
    FT_ULong post_limit;

    /* get a stream for the face's resource */
    stream = face->stream;

    /* seek to the beginning of the PS names table */
    error = face->goto_table(face, TTAG_post, stream, &post_len);
    if (error)
        goto Exit;

    post_limit = FT_STREAM_POS() + post_len;

    format = face->FormatType;

    /* go to beginning of subtable */
    if (FT_STREAM_SKIP(32))
        goto Exit;

    /* now read postscript table */
    if (format == 0x00020000L)
        error = sub_00000001409EDE70(face, stream, post_limit);
    else if (format == 0x00025000L)
        error = load_format_25(face, stream, post_limit);
    else
        error = 3; /* Invalid_File_Format */

    face->postscript_names.loaded = 1;

Exit:
    return error;
}
