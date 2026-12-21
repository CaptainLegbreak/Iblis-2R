typedef unsigned char FT_Byte;
typedef unsigned short FT_UShort;
typedef unsigned int FT_UInt;
typedef unsigned int FT_UInt32;

// FreeType CFF_CMapStdRec (cffcmap.h)
struct CFF_CMapStdRec_FT
{
    FT_Byte cmap[0x18];                     // 0x00 FT_CMapRec
    FT_UShort* gids;                        // 0x18
};
typedef CFF_CMapStdRec_FT* CFF_CMapStd;

// FreeType cff_cmap_encoding_char_next (cffcmap.c)
// 0x00000001409DB7B0
FT_UInt sub_00000001409DB7B0(CFF_CMapStd cmap, FT_UInt32* pchar_code)
{
    FT_UInt result = 0;
    FT_UInt32 char_code = *pchar_code;

    *pchar_code = 0;

    if (char_code < 255)
    {
        FT_UInt code = (FT_UInt)(char_code + 1);

        for (;;)
        {
            if (code >= 256)
                break;

            result = cmap->gids[code];
            if (result != 0)
            {
                *pchar_code = code;
                break;
            }

            code++;
        }
    }
    return result;
}
