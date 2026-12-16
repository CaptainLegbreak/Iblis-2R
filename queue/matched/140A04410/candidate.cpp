// Seeks the face's stream to a position and enters a frame of the given size there, keeping the frame's cursor
// and limit on the face.
typedef int FT_Error;

struct FT_StreamRec;
typedef unsigned long (*FT_Stream_IoFunc)(FT_StreamRec* stream, unsigned long offset, unsigned char* buffer, unsigned long count);

struct FT_StreamRec
{
    unsigned char* base;            // 0x00
    unsigned long size;             // 0x08
    unsigned long pos;              // 0x0C
    void* descriptor;               // 0x10
    void* pathname;                 // 0x18
    FT_Stream_IoFunc read;          // 0x20
    void* close;                    // 0x28
    void* memory;                   // 0x30
    unsigned char* cursor;          // 0x38
    unsigned char* limit;           // 0x40
};

FT_Error sub_00000001409D96F0(FT_StreamRec* stream, unsigned long count);   // 0x00000001409D96F0

struct Face_0000000140A04410
{
    unsigned char _unk0x000[0x28];
    FT_StreamRec* stream;           // 0x28
    unsigned char _unk0x030[0x120 - 0x30];
    unsigned char* cursor;          // 0x120
    unsigned char* limit;           // 0x128
};

inline FT_Error Seek_0000000140A04410(FT_StreamRec* stream, unsigned long pos)
{
    FT_Error error = 0;
    if (stream->read)
    {
        if (stream->read(stream, pos, 0, 0))
            error = 0x55;
    }
    else if (pos > stream->size)
    {
        error = 0x55;
    }
    if (!error)
        stream->pos = pos;
    return error;
}

// 0x0000000140A04410
FT_Error sub_0000000140A04410(Face_0000000140A04410* face, void* pUnused, unsigned long pos, unsigned long count)
{
    (void)pUnused;
    FT_StreamRec* stream = face->stream;
    FT_Error error;
    if ((error = Seek_0000000140A04410(stream, pos)) != 0 || (error = sub_00000001409D96F0(stream, count)) != 0)
        goto Exit;
    face->cursor = stream->cursor;
    face->limit = stream->limit;
    error = 0;
Exit:
    return error;
}
