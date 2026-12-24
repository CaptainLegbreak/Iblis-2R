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

typedef int FT_Int;

// FreeType TT_FaceRec, only the kerning fields
struct TT_FaceRec_Kern_FT
{
    char unk0x000[0x440];
    FT_Byte* kern_table;                    // 0x440
    FT_ULong kern_table_size;               // 0x448
    FT_UInt num_kern_tables;                // 0x44C
    FT_UInt32 kern_avail_bits;              // 0x450
    FT_UInt32 kern_order_bits;              // 0x454
};

#define TT_KERN_INDEX(g1, g2) (((FT_ULong)(g1) << 16) | (g2))

// FreeType tt_face_get_kerning
// 0x0000000140979950
FT_Int sub_0000000140979950(TT_FaceRec_Kern_FT* face, FT_UInt left_glyph, FT_UInt right_glyph)
{
    FT_Int result = 0;
    FT_UInt count, mask;
    FT_Byte* p = face->kern_table;
    FT_Byte* p_limit = p + face->kern_table_size;

    p += 4;
    mask = 0x0001;

    for (count = face->num_kern_tables;
         count > 0 && p + 6 <= p_limit;
         count--, mask <<= 1)
    {
        FT_Byte* base = p;
        FT_Byte* next;
        FT_UInt version = FT_NEXT_USHORT(p);
        FT_UInt length = FT_NEXT_USHORT(p);
        FT_UInt coverage = FT_NEXT_USHORT(p);
        FT_UInt num_pairs, pos;
        FT_Int value = 0;

        (void)version;
        (void)pos;

        next = base + length;

        if (next > p_limit)
            next = p_limit;

        if ((face->kern_avail_bits & mask) == 0)
            goto NextTable;

        num_pairs = FT_NEXT_USHORT(p);
        p += 6;

        if ((next - p) < 6 * (int)num_pairs)
            num_pairs = (FT_UInt)((next - p) / 6);

        switch (coverage >> 8)
        {
        case 0:
            {
                FT_ULong key0 = TT_KERN_INDEX(left_glyph, right_glyph);

                if (face->kern_order_bits & mask)
                {
                    FT_UInt min = 0;
                    FT_UInt max = num_pairs;

                    while (min < max)
                    {
                        FT_UInt mid = (min + max) >> 1;
                        FT_Byte* q = p + 6 * mid;
                        FT_ULong key;

                        key = FT_NEXT_ULONG(q);

                        if (key == key0)
                        {
                            value = FT_PEEK_SHORT(q);
                            goto Found;
                        }
                        if (key < key0)
                            min = mid + 1;
                        else
                            max = mid;
                    }
                }
                else
                {
                    FT_UInt count2;

                    for (count2 = num_pairs; count2 > 0; count2--)
                    {
                        FT_ULong key = FT_NEXT_ULONG(p);

                        if (key == key0)
                        {
                            value = FT_PEEK_SHORT(p);
                            goto Found;
                        }
                        p += 2;
                    }
                }
            }
            break;

        default:
            ;
        }

        goto NextTable;

    Found:
        if (coverage & 8)
            result = value;
        else
            result += value;

    NextTable:
        p = next;
    }

    return result;
}
