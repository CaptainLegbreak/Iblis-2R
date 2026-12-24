struct Stream_140966A60;
typedef unsigned int (*ReadFn140966A60)(Stream_140966A60* pStream, unsigned int nPos, void* pDest, unsigned int nSize);
struct Stream_140966A60
{
    unsigned char* pData;                   // 0x00
    unsigned int nLength;                   // 0x08
    unsigned int nPos;                      // 0x0C
    char unk0x10[0x10];
    ReadFn140966A60 pfnRead;                // 0x20
};
int sub_0000000140966A60(Stream_140966A60* pStream, unsigned int nPos, void* pDest, unsigned int nSize);   // 0x0000000140966A60

typedef unsigned long FT_ULong;
typedef long FT_Long;
typedef int FT_Error;
typedef unsigned char FT_Byte;

typedef struct TT_TableRec_
{
    FT_ULong Tag;
    FT_ULong CheckSum;
    FT_ULong Offset;
    FT_ULong Length;
} TT_TableRec, *TT_Table;

// The TrueType face (only the fields this function uses).
typedef struct TT_FaceRec_
{
    char pad00[0xA0];
    Stream_140966A60* stream;               // 0xA0 (root.stream)
    char padA8[0x4C];
    unsigned short num_tables;              // 0xF4
    TT_Table dir_tables;                    // 0xF8
} TT_FaceRec, *TT_Face;

static __forceinline TT_Table tt_face_lookup_table(TT_Face face, FT_ULong tag)
{
    TT_Table entry = face->dir_tables;
    TT_Table limit = entry + face->num_tables;
    for (; entry < limit; entry++)
    {
        if (entry->Tag == tag)
        {
            if (entry->Length != 0)
                return entry;
        }
    }
    return 0;
}

// FreeType tt_face_load_any: reads a table (or, with tag 0, the font file) into buffer, or reports its length.
// 0x000000014097A210
FT_Error sub_000000014097A210(TT_Face face, FT_ULong tag, FT_Long offset, FT_Byte* buffer, FT_ULong* length)
{
    FT_Error error;
    Stream_140966A60* stream;
    TT_Table table;
    FT_ULong size;

    if (tag != 0)
    {
        table = tt_face_lookup_table(face, tag);
        if (!table)
        {
            error = 0x8E;
            goto Exit;
        }
        offset += table->Offset;
        size = table->Length;
    }
    else
        size = face->stream->nLength;

    if (length && *length == 0)
    {
        *length = size;
        return 0;
    }

    if (length)
        size = *length;

    stream = face->stream;
    if ((error = sub_0000000140966A60(stream, (FT_ULong)offset, buffer, size)) != 0)
        goto Exit;

Exit:
    return error;
}
