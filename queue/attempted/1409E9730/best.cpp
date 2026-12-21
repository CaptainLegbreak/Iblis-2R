// iblis: lang:c
typedef unsigned char FT_Byte;
typedef unsigned char FT_Bool;
typedef unsigned int FT_UInt;
typedef unsigned int FT_UInt32;
typedef unsigned long FT_ULong;
typedef long FT_Long;

#define FT_BYTE_(p, i) (((const FT_Byte*)(p))[(i)])
#define FT_BYTE_U16(p, i, s) ((unsigned short)(FT_BYTE_(p, i)) << (s))
#define FT_PEEK_SHORT(p) ((short)(FT_BYTE_U16(p, 0, 8) | FT_BYTE_U16(p, 1, 0)))
#define FT_PEEK_USHORT(p) ((unsigned short)(FT_BYTE_U16(p, 0, 8) | FT_BYTE_U16(p, 1, 0)))
#define FT_NEXT_USHORT(buffer) ((unsigned short)(buffer += 2, FT_PEEK_USHORT(buffer - 2)))


// FreeType FT_FaceRec, up to num_glyphs
typedef struct FT_FaceRec_FT
{
    FT_Long num_faces;                      // 0x00
    FT_Long face_index;                     // 0x04
    FT_Long face_flags;                     // 0x08
    FT_Long style_flags;                    // 0x0C
    FT_Long num_glyphs;                     // 0x10
} FT_FaceRec_FT;
// FreeType TT_CMapRec: FT_CMapRec (charmap, clazz), then the table data
typedef struct TT_CMapRec_FT
{
    FT_FaceRec_FT* face;                    // 0x00
    int encoding;                           // 0x08
    unsigned short platform_id;             // 0x0C
    unsigned short encoding_id;             // 0x0E
    void* clazz;                            // 0x10
    FT_Byte* data;                          // 0x18
    int flags;                              // 0x20
} TT_CMapRec_FT;
typedef int FT_Int;
// FreeType TT_FaceRec, only the cmap table fields
typedef struct TT_FaceRec_FT
{
    FT_FaceRec_FT root;                     // 0x000
    char unk0x014[0x290 - 0x14];
    FT_Byte* cmap_table;                    // 0x290
    FT_ULong cmap_size;                     // 0x298
} TT_FaceRec_FT;
#define FT_PAD_FLOOR(x, n) ((x) & ~((n) - 1))
typedef TT_CMapRec_FT* TT_CMap;
typedef TT_FaceRec_FT* TT_Face;

FT_UInt sub_00000001409E9230(TT_CMap cmap, FT_UInt32* pcharcode, FT_Bool next);   // 0x00000001409E9230

static FT_UInt tt_cmap4_char_map_linear(TT_CMap cmap, FT_UInt32* pcharcode, FT_Bool next)
{
    TT_Face face = (TT_Face)cmap->face;
    FT_Byte* limit = face->cmap_table + face->cmap_size;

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

            if (!offset)
                goto Simple;
            {
                r += offset + (charcode - start) * 2;
                if (next && r > limit)
                    continue;
                gindex = FT_PEEK_USHORT(r);
                if (gindex)
                {
                    gindex = (FT_UInt)((FT_Int)gindex + delta) & 0xFFFFU;
                    if (gindex >= (FT_UInt)face->root.num_glyphs)
                    {
                        if (!next)
                            return 0;
                        gindex = 0;
                    }
                }
            }
            if (next && !gindex)
                continue;
            break;
        Simple:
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
                    goto Again;
                }
            }

            if (next && !gindex)
                continue;
            break;
        }
    }

    if (next)
        *pcharcode = charcode;
    return gindex;
}

// 0x00000001409E9730
FT_UInt sub_00000001409E9730(TT_CMap cmap, FT_UInt32 char_code)
{
    if (char_code >= 0x10000UL)
        return 0;
    if (cmap->flags & 1)
        return tt_cmap4_char_map_linear(cmap, &char_code, 0);
    else
        return sub_00000001409E9230(cmap, &char_code, 0);
}
