typedef unsigned char FT_Byte;
typedef unsigned short FT_UShort;
typedef unsigned long FT_ULong;
typedef int FT_Error;
struct FT_StreamRec_FT;
typedef FT_StreamRec_FT* FT_Stream;

// FreeType FT_StreamRec (ftsystem.h), the fields used here
struct FT_StreamRec_FT
{
    FT_Byte* base;                          // 0x00
    FT_ULong size;                          // 0x08
    FT_ULong pos;                           // 0x0C
    void* descriptor;                       // 0x10
    void* pathname;                         // 0x18
    FT_ULong (*read)(FT_Stream stream, FT_ULong offset, FT_Byte* buffer, FT_ULong count);   // 0x20
};

// FreeType TT_TableRec (tttypes.h)
struct TT_TableRec_FT
{
    FT_ULong Tag;                           // 0x00
    FT_ULong CheckSum;                      // 0x04
    FT_ULong Offset;                        // 0x08
    FT_ULong Length;                        // 0x0C
};
typedef TT_TableRec_FT* TT_Table;

// FreeType TT_FaceRec, the fields used here
struct TT_FaceRec_FT
{
    FT_Byte pad_0[0xF4];
    FT_UShort num_tables;                   // 0xF4
    TT_Table dir_tables;                    // 0xF8
};
typedef TT_FaceRec_FT* TT_Face;

// FreeType FT_Stream_Seek (ftstream.c), inlined
static __forceinline FT_Error FT_Stream_Seek(FT_Stream stream, FT_ULong pos)
{
    FT_Error error = 0;

    if (stream->read)
    {
        if (stream->read(stream, pos, 0, 0))
            error = 0x55; /* Invalid_Stream_Operation */
    }
    else if (pos > stream->size)
    {
        error = 0x55; /* Invalid_Stream_Operation */
    }

    if (!error)
        stream->pos = pos;

    return error;
}
#define FT_SET_ERROR(expression) ((error = (expression)) != 0)
#define FT_STREAM_SEEK(position) FT_SET_ERROR(FT_Stream_Seek(stream, position))

// FreeType tt_face_lookup_table (ttload.c)
static __forceinline TT_Table tt_face_lookup_table(TT_Face face, FT_ULong tag)
{
    TT_Table entry;
    TT_Table limit;

    entry = face->dir_tables;
    limit = entry + face->num_tables;

    for (; entry < limit; entry++)
    {
        /* For compatibility with Windows, we consider    */
        /* zero-length tables the same as missing tables. */
        if (entry->Tag == tag)
        {
            if (entry->Length != 0)
            {
                return entry;
            }
        }
    }

    return 0;
}

// FreeType tt_face_goto_table (ttload.c)
// 0x0000000140979B90
FT_Error sub_0000000140979B90(TT_Face face, FT_ULong tag, FT_Stream stream, FT_ULong* length)
{
    TT_Table table;
    FT_Error error;

    table = tt_face_lookup_table(face, tag);
    if (table)
    {
        if (length)
            *length = table->Length;

        if (FT_STREAM_SEEK(table->Offset))
            goto Exit;
    }
    else
        error = 0x8E; /* Table_Missing */

Exit:
    return error;
}
