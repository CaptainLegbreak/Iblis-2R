// Character classes (0x40 space, 0x80 digit), a lower-case table, the fraction scales and positive infinity.
extern const unsigned short g_0000000141DE7530[256];   // 0x0000000141DE7530
extern const unsigned char g_0000000141DE7830[256];    // 0x0000000141DE7830
extern const float g_000000014165B750[32];             // 0x000000014165B750
extern const float g_0000000142068548;                 // 0x0000000142068548

extern "C" double __cdecl pow(double x, double y);

// Reads a float between surrounding spaces: an optional '-', "inf", digits with an optional fraction (".#INF" too)
// and an optional exponent; returns where it stopped, or 0 when there is no number.
// 0x00000001407F48B0
const char* sub_00000001407F48B0(const char* pText, const char* pEnd, float* pValue)
{
    while (pText < pEnd)
    {
        unsigned char cFirst = *pText;
        if (!(g_0000000141DE7530[cFirst] & 0x40))
        {
            const char* p = pText;
            if (cFirst == '-')
                ++p;
            if (p >= pEnd)
                return 0;
            bool bInfinite = false;
            double dFraction = 0.0;
            double dValue = 0.0;
            float fResult;
            if (p + 2 < pEnd && p[0] == 'i' && p[1] == 'n' && p[2] == 'f')
            {
                p += 3;
                goto Infinite;
            }
            else
            {
                char c = *p;
                unsigned short nDigit = g_0000000141DE7530[(unsigned char)c] & 0x80;
                if (!nDigit && c != '.')
                    return 0;
                if (nDigit)
                {
                    do
                    {
                        dValue = dValue * 10.0 + (c - '0');
                        ++p;
                        if (p >= pEnd)
                            goto Finish;
                        c = *p;
                    } while (g_0000000141DE7530[(unsigned char)c] & 0x80);
                }
                if (*p == '.')
                {
                    ++p;
                    if (*p == '#')
                    {
                        if (p[1] != 'I' || p[2] != 'N' || p[3] != 'F')
                            return 0;
                        bInfinite = true;
                        p += 4;
                    }
                    const char* q = p;
                    if (q >= pEnd)
                        return 0;
                    if (g_0000000141DE7530[(unsigned char)*q] & 0x80)
                    {
                        do
                        {
                            dFraction = dFraction * 10.0 + (*q - '0');
                            ++q;
                        } while (q < pEnd && (g_0000000141DE7530[(unsigned char)*q] & 0x80));
                    }
                    dValue += g_000000014165B750[(int)(q - p) & 0x1F] * dFraction;
                    p = q;
                    if (!p)
                        return 0;
                    if (p >= pEnd)
                        goto Finish;
                }
                if (g_0000000141DE7830[(unsigned char)*p] == 'e')
                {
                    ++p;
                    if (p >= pEnd)
                        return 0;
                    char cSign = *p;
                    char d = cSign;
                    if (cSign == '-' || cSign == '+')
                    {
                        ++p;
                        if (p >= pEnd)
                            return 0;
                        d = *p;
                    }
                    if (!(g_0000000141DE7530[(unsigned char)d] & 0x80))
                        return 0;
                    int nExponent = 0;
                    do
                    {
                        nExponent = nExponent * 10 + d - '0';
                        ++p;
                        if (p >= pEnd)
                            break;
                        d = *p;
                    } while (g_0000000141DE7530[(unsigned char)d] & 0x80);
                    if (nExponent)
                        dValue *= pow(10.0, (float)(cSign == '-' ? -nExponent : nExponent));
                }
            Finish:
                fResult = (float)dValue;
                if (bInfinite)
                {
            Infinite:
                    fResult = g_0000000142068548;
                }
            }
            if (cFirst == '-')
                fResult = -fResult;
            *pValue = fResult;
            while (p < pEnd && (g_0000000141DE7530[(unsigned char)*p] & 0x40))
                ++p;
            return p;
        }
        ++pText;
    }
    return 0;
}
