typedef unsigned char FT_Byte;
typedef unsigned short FT_UShort;
typedef unsigned int FT_UInt;
typedef unsigned long long FT_Offset;

// FreeType PS_Conv_EexecDecode (psconv.c)
static __forceinline FT_UInt PS_Conv_EexecDecode(FT_Byte** cursor, FT_Byte* limit, FT_Byte* buffer, FT_Offset n, FT_UShort* seed)
{
    FT_Byte* p;
    FT_UInt r;
    FT_UInt s = *seed;

    p = *cursor;

    if (p >= limit)
        return 0;

    if (n > (FT_UInt)(limit - p))
        n = (FT_UInt)(limit - p);

    for (r = 0; r < n; r++)
    {
        FT_UInt val = p[r];
        FT_UInt b = (val ^ (s >> 8));

        s = ((val + s) * 52845U + 22719) & 0xFFFFU;
        buffer[r] = (FT_Byte)b;
    }

    *cursor = p + n;
    *seed = (FT_UShort)s;

    return r;
}

// FreeType t1_decrypt (psobjs.c)
// 0x0000000140981680
void sub_0000000140981680(FT_Byte* buffer, FT_Offset length, FT_UShort seed)
{
    PS_Conv_EexecDecode(&buffer, buffer + length, buffer, length, &seed);
}
