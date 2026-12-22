// iblis: lang:c
typedef struct TT_FaceRec_ TT_FaceRec;
typedef struct SFNT_Interface_
{
    char unk0x00[0xE0];
    void (*get_metrics)(TT_FaceRec* face, unsigned char vertical, unsigned int gindex, short* abearing, unsigned short* aadvance);   // 0xE0
} SFNT_Interface;

struct TT_FaceRec_
{
    char unk0x00[0x13C];
    short nHoriAscender;                    // 0x13C
    short nHoriDescender;                   // 0x13E
    char unk0x140[0x50];
    unsigned char vertical_info;            // 0x190
    char unk0x191[0x77];
    unsigned short nOs2Version;             // 0x208
    char unk0x20A[0x44];
    short sTypoAscender;                    // 0x24E
    short sTypoDescender;                   // 0x250
    char unk0x252[0x7E];
    void* sfnt;                             // 0x2D0
};

typedef struct FT_StreamRec_ FT_StreamRec;
struct FT_StreamRec_
{
    unsigned char* base;                    // 0x00
    unsigned long size;                     // 0x08
    unsigned long pos;                      // 0x0C
    void* descriptor;                       // 0x10
    void* pathname;                         // 0x18
    unsigned long (*read)(FT_StreamRec* stream, unsigned long offset, unsigned char* buffer, unsigned long count);   // 0x20
};

typedef struct TT_LoaderRec_
{
    TT_FaceRec* face;                       // 0x00
    char unk0x08[0x20];
    FT_StreamRec* stream;                   // 0x28
    char unk0x30[0x14];
    long yMax;                              // 0x44
    int left_bearing;                       // 0x48
    int advance;                            // 0x4C
    int linear;                             // 0x50
    unsigned char linear_def;               // 0x54
    char unk0x55[0xB3];
    int top_bearing;                        // 0x108
    int vadvance;                           // 0x10C
} TT_LoaderRec;

#define FT_ABS(a) ((a) < 0 ? -(a) : (a))

__forceinline void TT_Get_HMetrics(TT_FaceRec* face, unsigned int idx, short* lsb, unsigned short* aw)
{
    ((SFNT_Interface*)face->sfnt)->get_metrics(face, 0, idx, lsb, aw);
}

__forceinline void TT_Get_VMetrics(TT_FaceRec* face, unsigned int idx, long yMax, short* tsb, unsigned short* ah)
{
    if (face->vertical_info)
        ((SFNT_Interface*)face->sfnt)->get_metrics(face, 1, idx, tsb, ah);
    else if (face->nOs2Version != 0xFFFFU)
    {
        *tsb = (short)(face->sTypoAscender - yMax);
        *ah = (unsigned short)FT_ABS(face->sTypoAscender - face->sTypoDescender);
    }
    else
    {
        *tsb = (short)(face->nHoriAscender - yMax);
        *ah = (unsigned short)FT_ABS(face->nHoriAscender - face->nHoriDescender);
    }
}

__forceinline int FT_Stream_Seek(FT_StreamRec* stream, unsigned long pos)
{
    int error = 0;
    if (stream->read)
    {
        if (stream->read(stream, pos, 0, 0))
            error = 0x55;
    }
    else if (pos > stream->size)
        error = 0x55;
    if (!error)
        stream->pos = pos;
    return error;
}

// FreeType tt_get_metrics (ttgload.c): reads a glyph's bearings and advances, leaving the stream where it was.
// 0x0000000140A042A0
int sub_0000000140A042A0(TT_LoaderRec* loader, unsigned int glyph_index)
{
    TT_FaceRec* face = loader->face;
    int error;
    FT_StreamRec* stream = loader->stream;
    short left_bearing = 0, top_bearing = 0;
    unsigned short advance_width = 0, advance_height = 0;
    unsigned long pos = stream->pos;

    TT_Get_HMetrics(face, glyph_index, &left_bearing, &advance_width);
    TT_Get_VMetrics(face, glyph_index, loader->yMax, &top_bearing, &advance_height);

    if ((error = FT_Stream_Seek(stream, pos)) != 0)
        return error;

    loader->left_bearing = left_bearing;
    loader->advance = advance_width;
    loader->top_bearing = top_bearing;
    loader->vadvance = advance_height;

    if (!loader->linear_def)
    {
        loader->linear_def = 1;
        loader->linear = advance_width;
    }
    return 0;
}
