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
#define FT_PAD_FLOOR(x, n) ((x) & ~((n) - 1))
typedef TT_CMapRec_FT* TT_CMap;
typedef TT_FaceRec_FT* TT_Face;

static FT_UInt tt_cmap4_char_map_linear(TT_CMap cmap, FT_UInt32* pcharcode, FT_Bool next)
{
    TT_Face face = (TT_Face)cmap->face;
    FT_Byte* limitLocal = face->cmap_table + face->cmap_size;
    FT_Byte*& limit = limitLocal;

    FT_UInt num_segs2, start, end, offset;
    FT_Int delta;
    FT_UInt i, num_segs;
    FT_UInt32 charcode = *pcharcode;
    FT_UInt gindex = 0;
    FT_Byte* p;
    FT_Byte* q;

    p = cmap->data + 6;
    num_segs2 = FT_PAD_FLOOR(FT_PEEK_USHORT(p), 2);
    num_segs = num_segs2 >> 1;
    if (!num_segs)
        return 0;
    if (next)
        charcode++;
    if (charcode > 0xFFFFU)
        return 0;

    p = cmap->data + 14;
    q = cmap->data + 16 + num_segs2;

    for (i = 0; i < num_segs; i++)
    {
        end = FT_NEXT_USHORT(p);
        start = FT_NEXT_USHORT(q);

        if (charcode < start)
        {
            if (next)
                charcode = start;
            else
                break;
        }

    Again:
        if (charcode <= end)
        {
            FT_Byte* r;

            r = q - 2 + num_segs2;
            delta = FT_PEEK_SHORT(r);
            r += num_segs2;
            offset = FT_PEEK_USHORT(r);

            if (i >= num_segs - 1 && start == 0xFFFFU && end == 0xFFFFU)
            {
                if (offset && r + offset + 2 > limit)
                {
                    delta = 1;
                    offset = 0;
                }
            }

            if (offset == 0xFFFFU)
                continue;

            if (offset)
            {
                r += offset + (charcode - start) * 2;
                if (next && r > limit)
                    continue;
                gindex = FT_PEEK_USHORT(r);
                if (gindex)
                {
                    gindex = (FT_UInt)((FT_Int)gindex + delta) & 0xFFFFU;
                    if (gindex >= (FT_UInt)face->root.num_glyphs)
                        gindex = 0;
                }
            }
            else
            {
                gindex = (FT_UInt)((FT_Int)charcode + delta) & 0xFFFFU;
                if (next && gindex >= (FT_UInt)face->root.num_glyphs)
                {
                    gindex = 0;
                    if ((FT_Int)charcode + delta < 0 && (FT_Int)end + delta >= 0)
                        charcode = (FT_UInt)(-delta);
                    else if ((FT_Int)charcode + delta < 0x10000L && (FT_Int)end + delta >= 0x10000L)
                        charcode = (FT_UInt)(0x10000L - delta);
                    else
                        continue;
                }
            }

            if (next && !gindex)
            {
                if (charcode >= 0xFFFFU)
                    break;
                charcode++;
                goto Again;
            }
            break;
        }
    }

    if (next)
        *pcharcode = charcode;
    return gindex;
}

FT_UInt sub_00000001409E9230(TT_CMap cmap, FT_UInt32* pcharcode, FT_Bool next);   // 0x00000001409E9230
void sub_00000001409E8D20(TT_CMap4Rec_FT* cmap4);   // 0x00000001409E8D20

// 0x00000001409E9990
FT_UInt32 sub_00000001409E9990(TT_CMap cmap, FT_UInt32* pchar_code)
{
    FT_UInt gindex;

    if (*pchar_code >= 0xFFFFU)
        return 0;

    if (cmap->flags & 1)
        gindex = tt_cmap4_char_map_linear(cmap, pchar_code, 1);
    else
    {
        TT_CMap4Rec_FT* cmap4 = (TT_CMap4Rec_FT*)cmap;
        if (*pchar_code == cmap4->cur_charcode)
        {
            sub_00000001409E8D20(cmap4);
            gindex = cmap4->cur_gindex;
            if (gindex)
                *pchar_code = cmap4->cur_charcode;
        }
        else
            gindex = sub_00000001409E9230(cmap, pchar_code, 1);
    }
    return gindex;
}
