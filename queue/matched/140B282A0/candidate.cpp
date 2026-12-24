// Copies a URL, escaping the characters after the host separator that need it: a space becomes "%20" before the
// query and "+" inside it, other characters that are not printable, blank or control become "%xx".

char* sub_0000000140B281F0(char* pString);   // 0x0000000140B281F0
int sub_0000000140B1C750(char* pBuffer, unsigned long long nCapacity, const char* szFormat, ...);   // 0x0000000140B1C750

// The library's own character classes for 7-bit characters.
extern const unsigned char g_00000001415C29E0[];   // 0x00000001415C29E0

inline int IsSpace_140B282A0(int c)
{
    if ((c < 0) || (c >= 0x80))
        return 0;
    return g_00000001415C29E0[c] & 0x08;
}

inline int IsControl_140B282A0(int c)
{
    if ((c < 0) || (c >= 0x80))
        return 0;
    return g_00000001415C29E0[c] & 0x20;
}

inline int IsGraph_140B282A0(int c)
{
    if ((c < 0) || (c >= 0x80) || (c == ' '))
        return 0;
    return g_00000001415C29E0[c] & 0x5F;
}

inline bool NeedsEscaping_140B282A0(int c)
{
    return !(IsControl_140B282A0(c) || IsSpace_140B282A0(c) || IsGraph_140B282A0(c));
}

// 0x0000000140B282A0
void sub_0000000140B282A0(char* pOutput, char* pUrl, bool bRelative)
{
    bool bLeft = true;
    char* pOut = pOutput;
    const unsigned char* pHostSep = (const unsigned char*)pUrl;
    if (!bRelative)
        pHostSep = (const unsigned char*)sub_0000000140B281F0(pUrl);

    for (const unsigned char* pIn = (const unsigned char*)pUrl; *pIn; pIn++)
    {
        if (pIn < pHostSep)
        {
            *pOut++ = *pIn;
            continue;
        }
        switch (*pIn)
        {
        case '?':
            bLeft = false;
            // fall through
        default:
            if (NeedsEscaping_140B282A0(*pIn))
            {
                sub_0000000140B1C750(pOut, 4, "%%%02x", *pIn);
                pOut += 3;
            }
            else
                *pOut++ = *pIn;
            break;
        case ' ':
            if (bLeft)
            {
                *pOut++ = '%';
                *pOut++ = '2';
                *pOut++ = '0';
            }
            else
                *pOut++ = '+';
            break;
        }
    }
    *pOut = 0;
}
