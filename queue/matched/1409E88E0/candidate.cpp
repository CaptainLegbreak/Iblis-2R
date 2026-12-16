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
#define FT_PAD_FLOOR(x, n) ((x) & ~((n) - 1))

// FreeType tt_cmap2_get_subheader
static FT_Byte* tt_cmap2_get_subheader(FT_Byte* table, FT_UInt32 char_code)
{
    FT_Byte* result = 0;

    if (char_code < 0x10000UL)
    {
        FT_UInt char_lo = (FT_UInt)(char_code & 0xFF);
        FT_UInt char_hi = (FT_UInt)(char_code >> 8);
        FT_Byte* p = table + 6;
        FT_Byte* subs = table + 518;
        FT_Byte* sub;

        if (char_hi == 0)
        {
            sub = subs;

            p += char_lo * 2;
            if (FT_PEEK_USHORT(p) != 0)
                goto Exit;
        }
        else
        {
            p += char_hi * 2;
            sub = subs + (FT_PAD_FLOOR(FT_PEEK_USHORT(p), 8));

            if (sub == subs)
                goto Exit;
        }

        result = sub;
    }

Exit:
    return result;
}

// FreeType tt_cmap2_char_index
// 0x00000001409E88E0
FT_UInt sub_00000001409E88E0(TT_CMapRec_FT* cmap, FT_UInt32 char_code)
{
    FT_Byte* table = cmap->data;
    FT_UInt result = 0;
    FT_Byte* subheader;

    subheader = tt_cmap2_get_subheader(table, char_code);
    if (subheader)
    {
        FT_Byte* p = subheader;
        FT_UInt idx = (FT_UInt)(char_code & 0xFF);
        FT_UInt start, count;
        FT_Int delta;
        FT_UInt offset;

        start = FT_NEXT_USHORT(p);
        count = FT_NEXT_USHORT(p);
        delta = FT_NEXT_SHORT(p);
        offset = FT_PEEK_USHORT(p);

        idx -= start;
        if (idx < count && offset != 0)
        {
            p += offset + 2 * idx;
            idx = FT_PEEK_USHORT(p);

            if (idx != 0)
                result = (FT_UInt)((FT_Int)idx + delta) & 0xFFFFU;
        }
    }

    return result;
}
