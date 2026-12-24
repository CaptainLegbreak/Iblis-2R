typedef unsigned char FT_Byte;
typedef long FT_Long;

// FreeType PS_Conv_Strtol (psconv.c)

FT_Long sub_000000014097E6A0(FT_Byte** cursor, FT_Byte* limit, FT_Long base);   // 0x000000014097E6A0
// iblis: differs FreeType PS_Conv_Strtol takes FT_Byte pointers and returns an FT_Long

// FreeType PS_Conv_ToInt (psconv.c)
// 0x000000014097E7C0
FT_Long sub_000000014097E7C0(FT_Byte** cursor, FT_Byte* limit)
{
    FT_Byte* p = *cursor;
    FT_Byte* curp;
    FT_Long num;

    curp = p;
    num = sub_000000014097E6A0(&p, limit, 10);

    if (p == curp)
        return 0;

    if (p < limit && *p == '#')
    {
        p++;

        curp = p;
        num = sub_000000014097E6A0(&p, limit, num);

        if (p == curp)
            return 0;
    }

    *cursor = p;

    return num;
}
