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

void sub_00000001409EA7E0(TT_CMap12Rec_FT* cmap);   // 0x00000001409EA7E0
// iblis: differs this is FreeType tt_cmap12_next, which takes the TT_CMap12Rec that the other unit models as sub_00000001409EAAF0Strc

// FreeType tt_cmap12_char_map_binary
// 0x00000001409EA910
FT_UInt sub_00000001409EA910(TT_CMapRec_FT* cmap, FT_UInt32* pchar_code, FT_Bool next)
{
    FT_UInt gindex = 0;
    FT_Byte* p = cmap->data + 12;
    FT_UInt32 num_groups = FT_PEEK_ULONG(p);
    FT_UInt32 char_code = *pchar_code;
    FT_UInt32 start, end, start_id;
    FT_UInt32 max, min, mid;

    if (!num_groups)
        return 0;

    mid = num_groups;
    end = 0xFFFFFFFFUL;

    if (next)
    {
        if (char_code >= 0xFFFFFFFFUL)
            return 0;

        char_code++;
    }

    min = 0;
    max = num_groups;

    while (min < max)
    {
        mid = (min + max) >> 1;
        p = cmap->data + 16 + 12 * mid;

        start = FT_NEXT_ULONG(p);
        end = FT_NEXT_ULONG(p);

        if (char_code < start)
            max = mid;
        else if (char_code > end)
            min = mid + 1;
        else
        {
            start_id = FT_PEEK_ULONG(p);

            if (start_id > 0xFFFFFFFFUL - (char_code - start))
                gindex = 0;
            else
                gindex = (FT_UInt)(start_id + (char_code - start));
            break;
        }
    }

    if (next)
    {
        FT_FaceRec_FT* face = cmap->face;
        TT_CMap12Rec_FT* cmap12 = (TT_CMap12Rec_FT*)cmap;

        if (char_code > end)
        {
            mid++;
            if (mid == num_groups)
                return 0;
        }

        cmap12->valid = 1;
        cmap12->cur_charcode = char_code;
        cmap12->cur_group = mid;

        if (gindex >= (FT_UInt)face->num_glyphs)
            gindex = 0;

        if (!gindex)
        {
            sub_00000001409EA7E0(cmap12);

            if (cmap12->valid)
                gindex = cmap12->cur_gindex;
        }
        else
            cmap12->cur_gindex = gindex;

        *pchar_code = cmap12->cur_charcode;
    }

    return gindex;
}
