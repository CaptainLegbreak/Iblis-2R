// Formats an unsigned value as decimal text into a bounded buffer and always terminates it: at the returned length
// when it fits, else at the start.
// Writes an unsigned 32-bit value as decimal text into a buffer of the given size and returns its length; nothing is
// written when the text would not fit. James Anhalt's itoa (jeaiii): one fixed-point multiply for the leading digit
// pair, then two digits per multiply by 100.
// The digit pairs "00" to "99", 200 bytes with no terminator.
static const char s_aDigitPairs[200] = {
    '0', '0', '0', '1', '0', '2', '0', '3', '0', '4', '0', '5', '0', '6', '0', '7', '0', '8', '0', '9',
    '1', '0', '1', '1', '1', '2', '1', '3', '1', '4', '1', '5', '1', '6', '1', '7', '1', '8', '1', '9',
    '2', '0', '2', '1', '2', '2', '2', '3', '2', '4', '2', '5', '2', '6', '2', '7', '2', '8', '2', '9',
    '3', '0', '3', '1', '3', '2', '3', '3', '3', '4', '3', '5', '3', '6', '3', '7', '3', '8', '3', '9',
    '4', '0', '4', '1', '4', '2', '4', '3', '4', '4', '4', '5', '4', '6', '4', '7', '4', '8', '4', '9',
    '5', '0', '5', '1', '5', '2', '5', '3', '5', '4', '5', '5', '5', '6', '5', '7', '5', '8', '5', '9',
    '6', '0', '6', '1', '6', '2', '6', '3', '6', '4', '6', '5', '6', '6', '6', '7', '6', '8', '6', '9',
    '7', '0', '7', '1', '7', '2', '7', '3', '7', '4', '7', '5', '7', '6', '7', '7', '7', '8', '7', '9',
    '8', '0', '8', '1', '8', '2', '8', '3', '8', '4', '8', '5', '8', '6', '8', '7', '8', '8', '8', '9',
    '9', '0', '9', '1', '9', '2', '9', '3', '9', '4', '9', '5', '9', '6', '9', '7', '9', '8', '9', '9',
};

struct DigitPair_140BCA410
{
    char a[2];
};

#define W(N, I)     *reinterpret_cast<DigitPair_140BCA410*>(&b[N]) = reinterpret_cast<const DigitPair_140BCA410*>(s_aDigitPairs)[I]
#define A(N)        t = ((1ull << (32 + N / 5 * N * 53 / 16)) / (unsigned)(N == 1 ? 10 : N == 2 ? 100 : N == 3 ? 1000 : N == 4 ? 10000 : N == 5 ? 100000 : N == 6 ? 1000000 : N == 7 ? 10000000 : 100000000) + 1 + N / 6 - N / 8), t *= u, t >>= N / 5 * N * 53 / 16, t += N / 6 * 4, W(0, t >> 32)
#define S(N)        b[N] = (char)(10ull * (unsigned)t >> 32) + '0'
#define D(N)        t = 100ull * (unsigned)t, W(N, t >> 32)
#define L0          b[0] = (char)u + '0'
#define L1          W(0, u)
#define L2          A(1), S(2)
#define L3          A(2), D(2)
#define L4          A(3), D(2), S(4)
#define L5          A(4), D(2), D(4)
#define L6          A(5), D(2), D(4), S(6)
#define L7          A(6), D(2), D(4), D(6)
#define L8          A(7), D(2), D(4), D(6), S(8)
#define L9          A(8), D(2), D(4), D(6), D(8)
#define LN(N)       do { if (size > N) { L##N; } return N + 1; } while (0)

namespace
{
// The verified formatter, kept in this unit so the compiler knows which registers it leaves alone, as LTCG did.
// 0x0000000140BCA410
__declspec(noinline) unsigned long long sub_0000000140BCA410(char* b, unsigned long long size, unsigned u)
{
    unsigned long long t;
    if (u < 100)
    {
        if (u < 10)
            LN(0);
        LN(1);
    }
    if (u < 1000000)
    {
        if (u < 10000)
        {
            if (u < 1000)
                LN(2);
            LN(3);
        }
        if (u < 100000)
            LN(4);
        LN(5);
    }
    if (u < 100000000)
    {
        if (u < 10000000)
            LN(6);
        LN(7);
    }
    if (u < 1000000000)
        LN(8);
    LN(9);
}
}

// 0x0000000140BCE010
void sub_0000000140BCE010(char* pBuffer, unsigned long long nSize, const unsigned* pValue)
{
    unsigned long long nLength = sub_0000000140BCA410(pBuffer, nSize, *pValue);
    if (nSize)
        pBuffer[nLength < nSize ? nLength : 0] = 0;
}
