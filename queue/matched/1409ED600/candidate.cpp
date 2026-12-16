typedef int FT_Error;

struct FT_StreamRec
{
    unsigned char _unk0x00[0x38];
    unsigned char* cursor;          // 0x38
    unsigned char* limit;           // 0x40
};

struct TT_FaceRec;
typedef FT_Error (*TT_Loader_GotoTableFunc)(TT_FaceRec* face, unsigned long tag, FT_StreamRec* stream, unsigned long* length);

struct TT_FaceRec
{
    unsigned char _unk0x000[0x290];
    unsigned char* cmap_table;      // 0x290
    unsigned long cmap_size;        // 0x298
    TT_Loader_GotoTableFunc goto_table;   // 0x2A0
};

FT_Error sub_00000001409D96F0(FT_StreamRec* stream, unsigned long count);   // 0x00000001409D96F0

inline FT_Error FT_Stream_ExtractFrame_1409ED600(FT_StreamRec* stream, unsigned long count, unsigned char** pbytes)
{
    FT_Error error = sub_00000001409D96F0(stream, count);
    if (!error)
    {
        *pbytes = stream->cursor;
        stream->cursor = 0;
        stream->limit = 0;
    }
    return error;
}

// FreeType's tt_face_load_cmap: finds the 'cmap' table and keeps its bytes.
// 0x00000001409ED600
FT_Error sub_00000001409ED600(TT_FaceRec* face, FT_StreamRec* stream)
{
    FT_Error error;

    error = face->goto_table(face, 0x636D6170, stream, &face->cmap_size);
    if (error)
        goto Exit;

    if ((error = FT_Stream_ExtractFrame_1409ED600(stream, face->cmap_size, &face->cmap_table)) != 0)
        face->cmap_size = 0;

Exit:
    return error;
}
