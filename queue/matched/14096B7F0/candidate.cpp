typedef unsigned char FT_Byte;
typedef unsigned char FT_Bool;
typedef short FT_Short;
typedef unsigned short FT_UShort;
typedef unsigned int FT_UInt;
typedef unsigned int FT_UInt32;
typedef long FT_Long;
typedef unsigned long FT_ULong;
typedef long FT_Fixed;
typedef int FT_Error;
// FreeType CFF_ParserRec
struct CFF_ParserRec_FT
{
    void* library;                          // 0x00
    FT_Byte* start;                         // 0x08
    FT_Byte* limit;                         // 0x10
    FT_Byte* cursor;                        // 0x18
    FT_Byte** stack;                        // 0x20
    FT_Byte** top;                          // 0x28
    FT_UInt stackSize;                      // 0x30
    FT_UInt object_code;                    // 0x34
    void* object;                           // 0x38
    FT_UShort num_designs;                  // 0x40
    FT_UShort num_axes;                     // 0x42
};
typedef CFF_ParserRec_FT* CFF_Parser;

int sub_000000014096A830(const unsigned char* pData, const unsigned char* pEnd);   // 0x000000014096A830
FT_Fixed cff_parse_real(FT_Byte* start, FT_Byte* limit, FT_Long power_ten, FT_Long* scaling);   // 0x000000014096A8E0

// FreeType cff_parse_num (cffparse.c)
static __forceinline FT_Long cff_parse_num(CFF_Parser parser, FT_Byte** d)
{
    if (**d == 30)
    {
        return cff_parse_real(*d, parser->limit, 0, 0) >> 16;
    }
    else if (**d == 255)
    {
        return (FT_Short)(
                 ((((FT_UInt32) * (d[0] + 1) << 16) |
                   ((FT_UInt32) * (d[0] + 2) << 8) |
                   (FT_UInt32) * (d[0] + 3)) + 0x80U) >> 8);
    }
    else
        return sub_000000014096A830(*d, parser->limit);
}

// FreeType do_fixed (cffparse.c), without the 255 blend case and the scaling table here
static __forceinline FT_Fixed do_fixed0(CFF_Parser parser, FT_Byte** d)
{
    if (**d == 30)
        return cff_parse_real(*d, parser->limit, 0, 0);
    else
    {
        FT_Long val = sub_000000014096A830(*d, parser->limit);

        if (val > 0x7FFF)
        {
            val = 0x7FFFFFFFL;
            goto Overflow;
        }
        else if (val < -0x7FFF)
        {
            val = -0x7FFFFFFFL;
            goto Overflow;
        }

        return (FT_Long)((FT_ULong)val << 16);

    Overflow:
        return val;
    }
}
#define cff_parse_fixed(p, d) do_fixed0(p, d)
#define ADD_LONG(a, b) (FT_Long)((FT_ULong)(a) + (FT_ULong)(b))
static __forceinline FT_Fixed FT_RoundFix(FT_Fixed a)
{
    return (ADD_LONG(a, 0x8000L - (a < 0))) & ~0xFFFFL;
}


// FreeType CFF_BlendRec, up to usedBV
struct CFF_BlendRec_Used_FT
{
    FT_Bool builtBV;                        // 0x00
    FT_Bool usedBV;                         // 0x01
};
// FreeType CFF_SubFontRec, up to blend
struct CFF_SubFontRec_V_FT
{
    char unk0x000[0x238];
    CFF_BlendRec_Used_FT blend;             // 0x238
};
// FreeType CFF_PrivateRec, only vsindex and subfont
struct CFF_PrivateRec_V_FT
{
    char unk0x000[0x168];
    FT_UInt vsindex;                        // 0x168
    CFF_SubFontRec_V_FT* subfont;           // 0x170
};
typedef CFF_PrivateRec_V_FT* CFF_Private;

// FreeType cff_parse_vsindex (cffparse.c)
// 0x000000014096B7F0
FT_Error sub_000000014096B7F0(CFF_Parser parser)
{
    CFF_Private priv = (CFF_Private)parser->object;
    FT_Byte** data = parser->stack;
    CFF_BlendRec_Used_FT* blend;
    FT_Error error;

    if (!priv || !priv->subfont)
    {
        error = 3;
        goto Exit;
    }

    blend = &priv->subfont->blend;

    if (blend->usedBV)
    {
        error = 0xA0;
        goto Exit;
    }

    priv->vsindex = (FT_UInt)cff_parse_num(parser, data++);

    error = 0;

Exit:
    return error;
}
