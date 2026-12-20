typedef unsigned char FT_Byte;
typedef unsigned short FT_UShort;
typedef unsigned int FT_UInt;
typedef unsigned int FT_UInt32;
typedef unsigned long FT_ULong;

#define FT_PEEK_USHORT(p) (FT_UInt)(((FT_UInt)(p)[0] << 8) | (FT_UInt)(p)[1])
#define FT_PEEK_ULONG(p) (FT_UInt32)(((FT_UInt32)(p)[0] << 24) | ((FT_UInt32)(p)[1] << 16) | ((FT_UInt32)(p)[2] << 8) | (FT_UInt32)(p)[3])
#define FT_NEXT_USHORT(p) ((p) += 2, FT_PEEK_USHORT((p) - 2))
#define FT_NEXT_ULONG(p) ((p) += 4, FT_PEEK_ULONG((p) - 4))

// FreeType TT_FaceRec view: header.Index_To_Loc_Format, glyf_len, num_locations, glyph_locations
struct TT_FaceRec_140A14230
{
    char unk0x000[0x132];
    short Index_To_Loc_Format;              // 0x132
    char unk0x134[0x28C];
    FT_ULong glyf_len;                      // 0x3C0
    char unk0x3C4[0x30];
    FT_UInt num_locations;                  // 0x3F4
    FT_Byte* glyph_locations;               // 0x3F8
};

// FreeType tt_face_get_location: the offset of a glyph in `glyf' and an upper bound for its size.
// 0x0000000140A14230
FT_ULong sub_0000000140A14230(TT_FaceRec_140A14230* face, FT_UInt gindex, FT_UInt* asize)
{
    FT_ULong pos1, pos2;
    FT_Byte* p;
    FT_Byte* p_limit;

    pos1 = pos2 = 0;

    if (gindex < face->num_locations)
    {
        if (face->Index_To_Loc_Format != 0)
        {
            p = face->glyph_locations + gindex * 4;
            p_limit = face->glyph_locations + face->num_locations * 4;

            pos1 = FT_NEXT_ULONG(p);
            pos2 = pos1;

            if (p + 4 <= p_limit)
                pos2 = FT_NEXT_ULONG(p);
        }
        else
        {
            p = face->glyph_locations + gindex * 2;
            p_limit = face->glyph_locations + face->num_locations * 2;

            pos1 = FT_NEXT_USHORT(p);
            pos2 = pos1;

            if (p + 2 <= p_limit)
                pos2 = FT_NEXT_USHORT(p);

            pos1 <<= 1;
            pos2 <<= 1;
        }
    }

    if (pos1 > face->glyf_len)
    {
        *asize = 0;
        return 0;
    }

    if (pos2 > face->glyf_len)
    {
        if (gindex == face->num_locations - 2)
            pos2 = face->glyf_len;
        else
        {
            *asize = 0;
            return 0;
        }
    }

    if (pos2 >= pos1)
        *asize = (FT_UInt)(pos2 - pos1);
    else
        *asize = (FT_UInt)(face->glyf_len - pos1);

    return pos1;
}
