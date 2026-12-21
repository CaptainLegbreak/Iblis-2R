typedef unsigned char FT_Byte;
typedef unsigned char FT_Bool;
typedef unsigned short FT_UShort;
typedef int FT_Int;
typedef unsigned long FT_ULong;

// FreeType TT_NameRec
struct TT_NameRec_FT
{
    FT_UShort platformID;                   // 0x00
    FT_UShort encodingID;                   // 0x02
    FT_UShort languageID;                   // 0x04
    FT_UShort nameID;                       // 0x06
    FT_UShort stringLength;                 // 0x08
    FT_ULong stringOffset;                  // 0x0C
    FT_Byte* string;                        // 0x10
};
// FreeType TT_FaceRec, only the name fields
struct TT_FaceRec_Names_FT
{
    char unk0x000[0x1D0];
    FT_UShort num_names;                    // 0x1D0
    char unk0x1D2[0x1E8 - 0x1D2];
    TT_NameRec_FT* names;                   // 0x1E8 (name_table.names)
};

#define IS_WIN(n) ((n)->platformID == 3 && ((n)->encodingID == 1 || (n)->encodingID == 0) && (n)->languageID == 0x409)
#define IS_APPLE(n) ((n)->platformID == 1 && (n)->encodingID == 0 && (n)->languageID == 0)

// FreeType sfnt_get_name_id
// 0x00000001409E5040
FT_Bool sub_00000001409E5040(TT_FaceRec_Names_FT* face, FT_UShort id, FT_Int* win, FT_Int* apple)
{
    FT_Int n;

    *win = -1;
    *apple = -1;

    for (n = 0; n < face->num_names; n++)
    {
        TT_NameRec_FT* name = face->names + n;

        if (name->nameID == id && name->stringLength > 0)
        {
            if (IS_WIN(name))
                *win = n;

            if (IS_APPLE(name))
                *apple = n;
        }
    }

    return (*win >= 0) || (*apple >= 0);
}
