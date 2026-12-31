// 0x000000014161E900
extern const int g_000000014161E900[];   // smallest code point for each continuation count

static const int kError = 0xFFFD;

// Decodes the UTF-8 sequence whose last byte is nCode, reading backwards from *pnIndex, and moves the index to its
// first byte. Gives U+FFFD for anything malformed.
// 0x00000001413A6D50
int sub_00000001413A6D50(const unsigned char* pText, int, int* pnIndex, int nCode)
{
    int i = *pnIndex;
    unsigned char nByte;
    unsigned char nCount = 1;
    unsigned char nShift = 6;

    if ((nCode & 0xC0) != 0x80)
        return kError;

    nCode &= 0x3F;
    for (;;)
    {
        if (i <= 0)
            return kError;

        nByte = pText[--i];
        if ((unsigned char)(nByte - 0x80) < 0x7E)
        {
            if (nByte & 0x40)
            {
                const unsigned char nExpected = nByte < 0xF0 ? (nByte >= 0xC0) + (nByte >= 0xE0)
                    : nByte < 0xFE ? 3 + (nByte >= 0xF8) + (nByte >= 0xFC) : 0;
                if (nCount == nExpected)
                {
                    *pnIndex = i;
                    nByte &= (1 << (6 - nCount)) - 1;
                    nCode |= (int)nByte << nShift;
                    if (nCount >= 4 || nCode > 0x10FFFF || nCode < g_000000014161E900[nCount]
                        || (nCode & 0xFFFFF800) == 0xD800)
                        nCode = kError;
                }
                else
                {
                    if (nCount < nExpected)
                    {
                        *pnIndex = i;
                        nCode = kError;
                    }
                    else
                    {
                        nCode = kError;
                    }
                }
                break;
            }
            else if (nCount < 5)
            {
                nCode |= (int)(nByte & 0x3F) << nShift;
                ++nCount;
                nShift += 6;
            }
            else
            {
                nCode = kError;
                break;
            }
        }
        else
        {
            nCode = kError;
            break;
        }
    }
    return nCode;
}
