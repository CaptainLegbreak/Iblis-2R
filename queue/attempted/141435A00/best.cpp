// Decodes one UTF-8 sequence whose lead byte has already been read: *pPos indexes the first continuation byte.
// On success stores the index past the sequence and returns the code point; on a bad, overlong, surrogate or
// truncated sequence skips its continuation bytes and returns U+FFFD.
extern const int g_000000014170A680[];   // 0x000000014170A680  smallest code point for each continuation count

// 0x0000000141435A00
int sub_0000000141435A00(const unsigned char* pText, int* pPos, int nLength, unsigned int nLead)
{
    int nPos = *pPos;
    unsigned char nExtra = nLead < 0xF0 ? (nLead >= 0xE0) + (nLead >= 0xC0)
                         : nLead < 0xFE ? 3 + (nLead >= 0xF8) + (nLead >= 0xFC)
                         : 0;
    int nCode;
    if (nPos + nExtra > nLength && nLength >= 0)
    {
        nExtra = (unsigned char)(nLength - nPos);
        goto fail;
    }
    int nIndex = nPos;
    nCode = nLead & ((1 << (6 - nExtra)) - 1);
    switch (nExtra)
    {
    case 3:
    {
        unsigned char nByte = pText[nIndex++] - 0x80;
        nCode = nCode << 6 | nByte;
        if (nCode >= 0x110 || nByte > 0x3F)
            goto fail;
    }
    case 2:
    {
        unsigned char nByte = pText[nIndex++] - 0x80;
        nCode = nCode << 6 | nByte;
        if ((nCode & 0xFFE0) == 0x360 || nByte > 0x3F)
            goto fail;
    }
    case 1:
    {
        unsigned char nByte = pText[nIndex++] - 0x80;
        nCode = nCode << 6 | nByte;
        if (nByte > 0x3F)
            goto fail;
        break;
    }
    default:
        goto fail;
    }
    if (nCode < g_000000014170A680[nExtra])
        goto fail;
    *pPos = nIndex;
    return nCode;

fail:
    for (; nExtra; --nExtra)
    {
        if ((pText[nPos] & 0xC0) != 0x80)
            break;
        ++nPos;
    }
    *pPos = nPos;
    return 0xFFFD;
}
