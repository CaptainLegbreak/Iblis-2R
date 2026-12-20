static const char s_aDigitPairs[] =
    "0001020304050607080910111213141516171819"
    "2021222324252627282930313233343536373839"
    "4041424344454647484950515253545556575859"
    "6061626364656667686970717273747576777879"
    "8081828384858687888990919293949596979899";

struct DigitPair_140BCAF80 { char cTens; char cOnes; };
#define DIGITS_140BCAF80 ((const DigitPair_140BCAF80*)s_aDigitPairs)

#define W_(I, U) *(DigitPair_140BCAF80*)&pBuf[I] = DIGITS_140BCAF80[U]
#define A_(N) t = (1ull << (32 + N / 5 * N * 53 / 16)) / (unsigned int)(1e##N) + 1 + N / 6 - N / 8, t *= u, t >>= N / 5 * N * 53 / 16, t += N / 6 * 4, W_(0, t >> 32)
#define S_(I) pBuf[I] = (char)(10ull * (unsigned int)t >> 32) + '0'
#define D_(I) t = 100ull * (unsigned int)t, W_(I, t >> 32)
#define C0_(I) pBuf[I] = (char)u + '0'
#define C1_(I) W_(I, u)
#define C2_(I) A_(1), S_(I + 2)
#define C3_(I) A_(2), D_(I + 2)
#define C4_(I) A_(3), D_(I + 2), S_(I + 4)
#define C5_(I) A_(4), D_(I + 2), D_(I + 4)
#define C6_(I) A_(5), D_(I + 2), D_(I + 4), S_(I + 6)
#define C7_(I) A_(6), D_(I + 2), D_(I + 4), D_(I + 6)
#define C8_(I) A_(7), D_(I + 2), D_(I + 4), D_(I + 6), S_(I + 8)
#define C9_(I) A_(8), D_(I + 2), D_(I + 4), D_(I + 6), D_(I + 8)
#define K_(N) { if (N < nSize) { C##N##_(0); } nLength = N + 1; }
#define L_(N, A, B) if (u < (unsigned int)(1e##N)) A else B
#define L09_ L_(2, L_(1, K_(0), K_(1)), L_(6, L_(4, L_(3, K_(2), K_(3)), L_(5, K_(4), K_(5))), L_(8, L_(7, K_(6), K_(7)), L_(9, K_(8), K_(9)))))
#define L03_ L_(2, L_(1, K_(0), K_(1)), L_(3, K_(2), K_(3)))

// Writes nValue in decimal when it fits in nSize characters and returns its length either way.
// 0x0000000140BCAF80
unsigned __int64 sub_0000000140BCAF80(char* pBuf, unsigned __int64 nSize, unsigned __int64 nValue)
{
    unsigned __int64 t;
    unsigned __int64 nLength;
    if (nValue == (unsigned int)nValue)
    {
        unsigned int u = (unsigned int)nValue;
        L09_
        return nLength;
    }
    unsigned __int64 nHigh = nValue / 100000000;
    if (nHigh == (unsigned int)nHigh)
    {
        unsigned int u = (unsigned int)nHigh;
        L09_
        pBuf += nLength;
        nLength += 8;
        if (nLength > nSize)
            return nLength;
    }
    else
    {
        unsigned int u = (unsigned int)(nHigh / 100000000);
        unsigned int y = (unsigned int)nHigh - u * 100000000;
        L03_
        pBuf += nLength;
        nLength += 16;
        if (nLength > nSize)
            return nLength;
        u = y;
        C7_(0);
        pBuf += 8;
    }
    unsigned int u = (unsigned int)nValue - (unsigned int)nHigh * 100000000;
    C7_(0);
    return nLength;
}
