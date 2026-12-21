typedef unsigned char FT_Byte;
typedef unsigned short FT_UShort;
typedef unsigned int FT_UInt;
typedef long FT_Long;
typedef unsigned long FT_ULong;
typedef int FT_Error;
#include "/home/claude/scripts/ft/ttstream.h"

// FreeType TT_GaspRangeRec / TT_GaspRec (tttypes.h)
struct TT_GaspRangeRec_FT
{
    FT_UShort maxPPEM;                      // 0x00
    FT_UShort gaspFlag;                     // 0x02
};
typedef TT_GaspRangeRec_FT* TT_GaspRange;
struct TT_GaspRec_FT
{
    FT_UShort version;                      // 0x00
    FT_UShort numRanges;                    // 0x02
    TT_GaspRange gaspRanges;                // 0x08
};

struct TT_FaceRec_FT;
typedef TT_FaceRec_FT* TT_Face;
typedef FT_Error (*TT_Loader_GotoTableFunc)(TT_Face face, FT_ULong tag, FT_Stream stream, FT_ULong* length);

// FreeType TT_FaceRec, the fields used here
struct TT_FaceRec_FT
{
    FT_Byte pad_0[0x2A0];
    TT_Loader_GotoTableFunc goto_table;     // 0x2A0
    FT_Byte pad_2A8[0x2F8 - 0x2A8];
    TT_GaspRec_FT gasp;                     // 0x2F8
};

#define TTAG_gasp 0x67617370UL

// FreeType tt_face_load_gasp (ttload.c)
// 0x00000001409ED7F0
FT_Error sub_00000001409ED7F0(TT_Face face, FT_Stream stream)
{
    FT_Error error;
    FT_Memory memory = stream->memory;

    FT_UInt j, num_ranges;
    TT_GaspRange gaspranges = 0;

    /* the gasp table is optional */
    error = face->goto_table(face, TTAG_gasp, stream, 0);
    if (error)
        goto Exit;

    if (FT_FRAME_ENTER(4L))
        goto Exit;

    face->gasp.version = FT_GET_USHORT();
    face->gasp.numRanges = FT_GET_USHORT();

    FT_FRAME_EXIT();

    /* only support versions 0 and 1 of the table */
    if (face->gasp.version >= 2)
    {
        face->gasp.numRanges = 0;
        error = 8; /* Invalid_Table */
        goto Exit;
    }

    num_ranges = face->gasp.numRanges;

    if (FT_NEW_ARRAY(face->gasp.gaspRanges, num_ranges) ||
        FT_FRAME_ENTER(num_ranges * 4L))
        goto Exit;

    gaspranges = face->gasp.gaspRanges;

    for (j = 0; j < num_ranges; j++)
    {
        gaspranges[j].maxPPEM = FT_GET_USHORT();
        gaspranges[j].gaspFlag = FT_GET_USHORT();
    }

    FT_FRAME_EXIT();

Exit:
    return error;
}
