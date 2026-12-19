// FreeType's CFF fixed-point operand reader (cffparse.c, do_fixed).

typedef unsigned char FT_Byte;
typedef long FT_Long;
typedef unsigned long FT_ULong;
typedef long FT_Fixed;

#define FT_ABS(a) ((a) < 0 ? -(a) : (a))

// power_tens: 1, 10, ..., 1000000000
extern const FT_Long g_000000014165E108[10];   // 0x000000014165E108
// power_ten_limits: 0x7FFFFFFF / power_tens[n]
extern const FT_Long g_000000014165E718[10];   // 0x000000014165E718

int sub_00000001409DD440(const unsigned char* pData, const unsigned char* pEnd);   // 0x00000001409DD440
FT_Fixed cff_parse_real(FT_Byte* start, FT_Byte* limit, FT_Long power_ten, FT_Long* scaling);   // 0x00000001409DD4F0

struct CFF_ParserRec_1409DD990
{
    void* library;          // 0x00
    FT_Byte* start;         // 0x08
    FT_Byte* limit;         // 0x10
};

// 0x00000001409DD990
FT_Fixed sub_00000001409DD990(CFF_ParserRec_1409DD990* parser, FT_Byte** d, FT_Long scaling)
{
    if (**d == 30)
        return cff_parse_real(d[0], parser->limit, scaling, nullptr);

    FT_Long val = sub_00000001409DD440(d[0], parser->limit);
    if (scaling)
    {
        if (FT_ABS(val) > g_000000014165E718[scaling])
            return val > 0 ? 0x7FFFFFFFL : -0x7FFFFFFFL;
        val *= g_000000014165E108[scaling];
    }
    if (val > 0x7FFF)
        return 0x7FFFFFFFL;
    if (val < -0x7FFF)
        return -0x7FFFFFFFL;
    return (FT_Long)((FT_ULong)val << 16);
}
