typedef unsigned char FT_Byte;
typedef unsigned int FT_UInt;
typedef unsigned int FT_UInt32;

#define FT_PEEK_USHORT(p) (FT_UInt)(((FT_UInt)(p)[0] << 8) | (FT_UInt)(p)[1])
#define FT_PEEK_ULONG(p) (FT_UInt32)(((FT_UInt32)(p)[0] << 24) | ((FT_UInt32)(p)[1] << 16) | ((FT_UInt32)(p)[2] << 8) | (FT_UInt32)(p)[3])
#define FT_NEXT_ULONG(p) ((p) += 4, FT_PEEK_ULONG((p) - 4))

struct TT_CMapRec_1409EA480
{
    char unk0x00[0x18];
    FT_Byte* data;                          // 0x18
};

// FreeType tt_cmap10_char_index
// 0x00000001409EA480
FT_UInt sub_00000001409EA480(TT_CMapRec_1409EA480* cmap, FT_UInt32 char_code)
{
    FT_Byte* table = cmap->data;
    FT_UInt result = 0;
    FT_Byte* p = table + 12;
    FT_UInt32 start = FT_NEXT_ULONG(p);
    FT_UInt32 count = FT_NEXT_ULONG(p);
    FT_UInt32 idx;

    if (char_code < start)
        return 0;

    idx = char_code - start;
    if (idx < count)
    {
        p += 2 * idx;
        result = FT_PEEK_USHORT(p);
    }
    return result;
}
