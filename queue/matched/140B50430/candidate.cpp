// Writes an int as decimal text into a buffer of the given size and returns the length the text needs; the text is
// only written when the buffer has room for it.

static const char s_aDigitPairs_140B50430[200] = {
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

#define PAIR_140B50430(N, I) (*(unsigned short*)&pOut[nSign + (N)] = ((const unsigned short*)s_aDigitPairs_140B50430)[I])
#define LAST_140B50430(N) (pOut[nSign + (N)] = (char)((10ull * (unsigned int)t) >> 32) + '0')
#define NEXT_140B50430 (t = 100ull * (unsigned int)t)
#define SIGN_140B50430 if (nSign) pOut[0] = '-'

template <int nSign>
static __forceinline unsigned long long WriteDigits_140B50430(char* pOut, unsigned long long nSize, unsigned int u)
{
    unsigned long long t;
    if (u < 100)
    {
        if (u < 10)
        {
            if (nSize > nSign + 0)
            {
                SIGN_140B50430;
                pOut[nSign] = (char)(u + '0');
            }
            return nSign + 1;
        }
        if (nSize > nSign + 1)
        {
            SIGN_140B50430;
            PAIR_140B50430(0, u);
        }
        return nSign + 2;
    }
    if (u < 1000000)
    {
        if (u < 10000)
        {
            if (u < 1000)
            {
                if (nSize > nSign + 2)
                {
                    SIGN_140B50430;
                    t = u * 0x1999999Aull;
                    PAIR_140B50430(0, t >> 32);
                    LAST_140B50430(2);
                }
                return nSign + 3;
            }
            if (nSize > nSign + 3)
            {
                SIGN_140B50430;
                t = u * 0x28F5C29ull;
                PAIR_140B50430(0, t >> 32);
                NEXT_140B50430;
                PAIR_140B50430(2, t >> 32);
            }
            return nSign + 4;
        }
        if (u < 100000)
        {
            if (nSize > nSign + 4)
            {
                SIGN_140B50430;
                t = u * 0x418938ull;
                PAIR_140B50430(0, t >> 32);
                NEXT_140B50430;
                PAIR_140B50430(2, t >> 32);
                LAST_140B50430(4);
            }
            return nSign + 5;
        }
        if (nSize > nSign + 5)
        {
            SIGN_140B50430;
            t = u * 0x68DB9ull;
            PAIR_140B50430(0, t >> 32);
            NEXT_140B50430;
            PAIR_140B50430(2, t >> 32);
            NEXT_140B50430;
            PAIR_140B50430(4, t >> 32);
        }
        return nSign + 6;
    }
    if (u < 100000000)
    {
        if (u < 10000000)
        {
            if (nSize > nSign + 6)
            {
                SIGN_140B50430;
                t = (u * 0xA7C5AC48ull) >> 16;
                PAIR_140B50430(0, t >> 32);
                NEXT_140B50430;
                PAIR_140B50430(2, t >> 32);
                NEXT_140B50430;
                PAIR_140B50430(4, t >> 32);
                LAST_140B50430(6);
            }
            return nSign + 7;
        }
        if (nSize > nSign + 7)
        {
            SIGN_140B50430;
            t = ((u * 0x8637BD07ull) >> 19) + 4;
            PAIR_140B50430(0, t >> 32);
            NEXT_140B50430;
            PAIR_140B50430(2, t >> 32);
            NEXT_140B50430;
            PAIR_140B50430(4, t >> 32);
            NEXT_140B50430;
            PAIR_140B50430(6, t >> 32);
        }
        return nSign + 8;
    }
    if (u < 1000000000)
    {
        if (nSize > nSign + 8)
        {
            SIGN_140B50430;
            t = ((u * 0xD6BF94D7ull) >> 23) + 4;
            PAIR_140B50430(0, t >> 32);
            NEXT_140B50430;
            PAIR_140B50430(2, t >> 32);
            NEXT_140B50430;
            PAIR_140B50430(4, t >> 32);
            NEXT_140B50430;
            PAIR_140B50430(6, t >> 32);
            LAST_140B50430(8);
        }
        return nSign + 9;
    }
    if (nSize > nSign + 9)
    {
        SIGN_140B50430;
        t = ((u * 0xABCC7712ull) >> 26) + 4;
        PAIR_140B50430(0, t >> 32);
        NEXT_140B50430;
        PAIR_140B50430(2, t >> 32);
        NEXT_140B50430;
        PAIR_140B50430(4, t >> 32);
        NEXT_140B50430;
        PAIR_140B50430(6, t >> 32);
        NEXT_140B50430;
        PAIR_140B50430(8, t >> 32);
    }
    return nSign + 10;
}

// 0x0000000140B50430
unsigned long long sub_0000000140B50430(char* pOut, unsigned long long nSize, int nValue)
{
    if (nValue < 0)
        return WriteDigits_140B50430<1>(pOut, nSize, 0u - (unsigned int)nValue);
    return WriteDigits_140B50430<0>(pOut, nSize, (unsigned int)nValue);
}
