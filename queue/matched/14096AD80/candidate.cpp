namespace
{
// The verified callee, kept in this unit so the compiler knows which registers it leaves alone, as LTCG did.
// 0x000000014096A830
__declspec(noinline) int sub_000000014096A830(const unsigned char* pData, const unsigned char* pEnd)
{
    int nByte = pData[0];
    if (nByte == 28)
    {
        if (pData + 3 > pEnd)
            return 0;
        return (short)(pData[1] << 8) | pData[2];
    }
    if (nByte == 29)
    {
        if (pData + 5 > pEnd)
            return 0;
        return (((pData[1] << 8 | pData[2]) << 8 | pData[3]) << 8) | pData[4];
    }
    if (nByte < 247)
        return nByte - 139;
    if (nByte < 251)
    {
        if (pData + 2 > pEnd)
            return 0;
        return (nByte - 247) * 256 + pData[1] + 108;
    }
    if (pData + 2 > pEnd)
        return 0;
    return 64148 - (int)((unsigned int)nByte << 8) - pData[1];
}
}

// FreeType's CFF fixed-point operand reader (cffparse.c, do_fixed).

typedef unsigned char FT_Byte;
typedef long FT_Long;
typedef unsigned long FT_ULong;
typedef long FT_Fixed;

#define FT_ABS(a) ((a) < 0 ? -(a) : (a))

// power_tens: 1, 10, ..., 1000000000
extern const FT_Long g_000000014157C368[10];   // 0x000000014157C368
// power_ten_limits: 0x7FFFFFFF / power_tens[n]
extern const FT_Long g_000000014157C218[10];   // 0x000000014157C218

FT_Fixed cff_parse_real(FT_Byte* start, FT_Byte* limit, FT_Long power_ten, FT_Long* scaling);   // 0x000000014096A8E0

struct CFF_ParserRec_14096AD80
{
    void* library;          // 0x00
    FT_Byte* start;         // 0x08
    FT_Byte* limit;         // 0x10
};

// 0x000000014096AD80
FT_Fixed sub_000000014096AD80(CFF_ParserRec_14096AD80* parser, FT_Byte** d, FT_Long scaling)
{
    if (**d == 30)
        return cff_parse_real(d[0], parser->limit, scaling, nullptr);

    FT_Long val = sub_000000014096A830(d[0], parser->limit);
    if (scaling)
    {
        if (FT_ABS(val) > g_000000014157C218[scaling])
            return val > 0 ? 0x7FFFFFFFL : -0x7FFFFFFFL;
        val *= g_000000014157C368[scaling];
    }
    if (val > 0x7FFF)
        return 0x7FFFFFFFL;
    if (val < -0x7FFF)
        return -0x7FFFFFFFL;
    return (FT_Long)((FT_ULong)val << 16);
}
