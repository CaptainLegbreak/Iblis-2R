typedef unsigned char FT_Byte;
typedef unsigned char FT_Bool;
typedef unsigned int FT_UInt;
typedef unsigned int FT_UInt32;
typedef unsigned long FT_ULong;
typedef long FT_Long;
typedef int FT_Error;

#define FT_BYTE_(p, i) (((const FT_Byte*)(p))[(i)])
#define FT_BYTE_U16(p, i, s) ((unsigned short)(FT_BYTE_(p, i)) << (s))
#define FT_BYTE_U32(p, i, s) ((FT_UInt32)(FT_BYTE_(p, i)) << (s))
#define FT_PEEK_SHORT(p) ((short)(FT_BYTE_U16(p, 0, 8) | FT_BYTE_U16(p, 1, 0)))
#define FT_PEEK_USHORT(p) ((unsigned short)(FT_BYTE_U16(p, 0, 8) | FT_BYTE_U16(p, 1, 0)))
#define FT_PEEK_ULONG(p) ((FT_UInt32)(FT_BYTE_U32(p, 0, 24) | FT_BYTE_U32(p, 1, 16) | FT_BYTE_U32(p, 2, 8) | FT_BYTE_U32(p, 3, 0)))
#define FT_NEXT_SHORT(buffer) ((short)(buffer += 2, FT_PEEK_SHORT(buffer - 2)))
#define FT_NEXT_USHORT(buffer) ((unsigned short)(buffer += 2, FT_PEEK_USHORT(buffer - 2)))
#define FT_NEXT_ULONG(buffer) ((unsigned long)(buffer += 4, FT_PEEK_ULONG(buffer - 4)))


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
typedef int FT_Int;
// FreeType TT_FaceRec, only the cmap table fields
struct TT_FaceRec_FT
{
    FT_FaceRec_FT root;                     // 0x000
    char unk0x014[0x290 - 0x14];
    FT_Byte* cmap_table;                    // 0x290
    FT_ULong cmap_size;                     // 0x298
};
// FreeType TT_CMap4Rec
struct TT_CMap4Rec_FT
{
    TT_CMapRec_FT cmap;                     // 0x00
    FT_UInt32 cur_charcode;                 // 0x28
    FT_UInt cur_gindex;                     // 0x2C
    FT_UInt num_ranges;                     // 0x30
    FT_UInt cur_range;                      // 0x34
    FT_UInt cur_start;                      // 0x38
    FT_UInt cur_end;                        // 0x3C
    FT_Int cur_delta;                       // 0x40
    FT_Byte* cur_values;                    // 0x48
};

FT_Int sub_00000001409E8BF0(TT_CMap4Rec_FT* cmap, FT_UInt range_index);   // 0x00000001409E8BF0

// FreeType tt_cmap4_next
// 0x00000001409E8D20
void sub_00000001409E8D20(TT_CMap4Rec_FT* cmap)
{
    TT_FaceRec_FT* face = (TT_FaceRec_FT*)cmap->cmap.face;
    FT_Byte* limit = face->cmap_table + face->cmap_size;

    FT_UInt charcode;

    if (cmap->cur_charcode >= 0xFFFFUL)
        goto Fail;

    charcode = (FT_UInt)cmap->cur_charcode + 1;

    if (charcode < cmap->cur_start)
        charcode = cmap->cur_start;

    for (;;)
    {
        FT_Byte* values = cmap->cur_values;
        FT_UInt end = cmap->cur_end;
        FT_Int delta = cmap->cur_delta;

        if (charcode <= end)
        {
            if (values)
            {
                FT_Byte* p = values + 2 * (charcode - cmap->cur_start);

                if (p > limit)
                    goto Next_Segment;

                do
                {
                    FT_UInt gindex = FT_NEXT_USHORT(p);

                    if (gindex)
                    {
                        gindex = (FT_UInt)((FT_Int)gindex + delta) & 0xFFFFU;
                        if (gindex)
                        {
                            cmap->cur_charcode = charcode;
                            cmap->cur_gindex = gindex;
                            return;
                        }
                    }
                } while (++charcode <= end);
            }
            else
            {
                do
                {
                    FT_UInt gindex = (FT_UInt)((FT_Int)charcode + delta) & 0xFFFFU;

                    if (gindex >= (FT_UInt)face->root.num_glyphs)
                    {
                        gindex = 0;

                        if ((FT_Int)charcode + delta < 0 &&
                            (FT_Int)end + delta >= 0)
                            charcode = (FT_UInt)(-delta);

                        else if ((FT_Int)charcode + delta < 0x10000L &&
                                 (FT_Int)end + delta >= 0x10000L)
                            charcode = (FT_UInt)(0x10000L - delta);

                        else
                            goto Next_Segment;
                    }

                    if (gindex)
                    {
                        cmap->cur_charcode = charcode;
                        cmap->cur_gindex = gindex;
                        return;
                    }
                } while (++charcode <= end);
            }
        }

    Next_Segment:
        if (sub_00000001409E8BF0(cmap, cmap->cur_range + 1) < 0)
            break;

        if (charcode < cmap->cur_start)
            charcode = cmap->cur_start;
    }

Fail:
    cmap->cur_charcode = (FT_UInt32)0xFFFFFFFFUL;
    cmap->cur_gindex = 0;
}
