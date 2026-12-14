typedef unsigned char FT_Byte;
typedef unsigned int FT_UInt;
typedef unsigned int FT_UInt32;

#define FT_PEEK_USHORT(p) (FT_UInt)(((FT_UInt)(p)[0] << 8) | (FT_UInt)(p)[1])
#define FT_PEEK_ULONG(p) (FT_UInt32)(((FT_UInt32)(p)[0] << 24) | ((FT_UInt32)(p)[1] << 16) | ((FT_UInt32)(p)[2] << 8) | (FT_UInt32)(p)[3])
#define FT_NEXT_USHORT(p) ((p) += 2, FT_PEEK_USHORT((p) - 2))
#define FT_NEXT_ULONG(p) ((p) += 4, FT_PEEK_ULONG((p) - 4))

struct TT_CMapRec_1409EA480
{
    char unk0x00[0x18];
    FT_Byte* data;                          // 0x18
};

// FreeType tt_cmap10_char_next
// 0x00000001409EA500
FT_UInt32 sub_00000001409EA500(TT_CMapRec_1409EA480* cmap, FT_UInt32* pchar_code)
{
    FT_Byte* table = cmap->data;
    FT_UInt32 char_code;
    FT_UInt gindex = 0;
    FT_Byte* p = table + 12;
    FT_UInt32 start = FT_NEXT_ULONG(p);
    FT_UInt32 count = FT_NEXT_ULONG(p);
    FT_UInt32 idx;

    if (*pchar_code >= 0xFFFFFFFFUL)
        return 0;

    char_code = *pchar_code + 1;

    if (char_code < start)
        char_code = start;

    idx = char_code - start;
    p += 2 * idx;

    for (; idx < count; idx++)
    {
        gindex = FT_NEXT_USHORT(p);
        if (gindex != 0)
            break;

        if (char_code >= 0xFFFFFFFFUL)
            return 0;

        char_code++;
    }

    *pchar_code = char_code;
    return gindex;
}
