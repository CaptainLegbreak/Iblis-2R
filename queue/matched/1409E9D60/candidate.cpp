typedef unsigned char FT_Byte;
typedef unsigned char FT_Bool;
typedef unsigned int FT_UInt;
typedef unsigned int FT_UInt32;
typedef unsigned long FT_ULong;
typedef long FT_Long;
typedef int FT_Error;

#define FT_PEEK_USHORT(p) (FT_UInt)(((FT_UInt)(p)[0] << 8) | (FT_UInt)(p)[1])
#define FT_PEEK_ULONG(p) (FT_UInt32)(((FT_UInt32)(p)[0] << 24) | ((FT_UInt32)(p)[1] << 16) | ((FT_UInt32)(p)[2] << 8) | (FT_UInt32)(p)[3])
#define FT_NEXT_USHORT(p) ((p) += 2, FT_PEEK_USHORT((p) - 2))
#define FT_NEXT_ULONG(p) ((p) += 4, FT_PEEK_ULONG((p) - 4))

// FreeType FT_FaceRec, up to num_glyphs
struct FT_FaceRec_FT
{
    FT_Long num_faces;                      // 0x00
    FT_Long face_index;                     // 0x04
    FT_Long face_flags;                     // 0x08
    FT_Long style_flags;                    // 0x0C
    FT_Long num_glyphs;                     // 0x10
};
// FreeType TT_CMapRec: FT_CMapRec (charmap, clazz), then the table data
struct TT_CMapRec_FT
{
    FT_FaceRec_FT* face;                    // 0x00
    int encoding;                           // 0x08
    unsigned short platform_id;             // 0x0C
    unsigned short encoding_id;             // 0x0E
    void* clazz;                            // 0x10
    FT_Byte* data;                          // 0x18
    int flags;                              // 0x20
};
// FreeType TT_CMap12Rec (also used for format 13)
struct TT_CMap12Rec_FT
{
    TT_CMapRec_FT cmap;                     // 0x00
    FT_Bool valid;                          // 0x28
    FT_ULong cur_charcode;                  // 0x2C
    FT_UInt cur_gindex;                     // 0x30
    FT_ULong cur_group;                     // 0x34
    FT_ULong num_groups;                    // 0x38
};

// FreeType tt_cmap6_char_next
// 0x00000001409E9D60
FT_UInt32 sub_00000001409E9D60(TT_CMapRec_FT* cmap, FT_UInt32* pchar_code)
{
    FT_Byte* table = cmap->data;
    FT_UInt32 result = 0;
    FT_UInt32 char_code = *pchar_code + 1;
    FT_UInt gindex = 0;

    FT_Byte* p = table + 6;
    FT_UInt start = FT_NEXT_USHORT(p);
    FT_UInt count = FT_NEXT_USHORT(p);
    FT_UInt idx;

    if (char_code >= 0x10000UL)
        return 0;

    if (char_code < start)
        char_code = start;

    idx = char_code - start;
    p += 2 * idx;

    for (; idx < count; idx++)
    {
        gindex = FT_NEXT_USHORT(p);
        if (gindex != 0)
        {
            result = char_code;
            break;
        }

        if (char_code >= 0xFFFFU)
            return 0;

        char_code++;
    }

    *pchar_code = result;
    return gindex;
}
