// Streams an int padded to a width with a fill character, optionally with comma grouping (flag 1) and left
// aligned (flag 2).

struct sub_00000001402DD770_Stream;
struct Stream_141064240;
sub_00000001402DD770_Stream* sub_00000001412A3000(sub_00000001402DD770_Stream* pThis, const char* pText);   // 0x00000001412A3000
Stream_141064240* sub_0000000141064240(Stream_141064240* pStream, char nChar);   // 0x0000000141064240

struct Padded_1412A9510
{
    const int* pValue;                      // 0x00
    unsigned char nFlags;                   // 0x08
    long long nWidth;                       // 0x10
    char nFill;                             // 0x18
};

// 0x00000001412A9510
sub_00000001402DD770_Stream* sub_00000001412A9510(sub_00000001402DD770_Stream* pStream, const Padded_1412A9510& tPadded)
{
    char szBuffer[27];
    int nPos = 26;
    int nValue = *tPadded.pValue;
    szBuffer[26] = '\0';
    if (tPadded.nFlags & 1)
    {
        int nGroup = 4;
        do
        {
            if (--nGroup == 0)
            {
                szBuffer[--nPos] = ',';
                nGroup = 3;
            }
            char nDigit = (char)nValue;
            nValue /= 10;
            szBuffer[--nPos] = '0' + ((-*tPadded.pValue > 0) ? (char)(nValue * 10 - nDigit) : (char)(nDigit - nValue * 10));
        } while (nValue != 0);
    }
    else
    {
        do
        {
            char nDigit = (char)nValue;
            nValue /= 10;
            szBuffer[--nPos] = '0' + ((-*tPadded.pValue > 0) ? (char)(nValue * 10 - nDigit) : (char)(nDigit - nValue * 10));
        } while (nValue != 0);
    }
    if (-*tPadded.pValue > 0)
        szBuffer[--nPos] = '-';

    long long nPad = tPadded.nWidth - 26 + nPos;
    if (tPadded.nFlags & 2)
    {
        sub_00000001412A3000(pStream, szBuffer + nPos);
        while (nPad > 0)
        {
            --nPad;
            sub_0000000141064240((Stream_141064240*)pStream, tPadded.nFill);
        }
    }
    else
    {
        while (nPad > 0)
        {
            --nPad;
            sub_0000000141064240((Stream_141064240*)pStream, tPadded.nFill);
        }
        sub_00000001412A3000(pStream, szBuffer + nPos);
    }
    return pStream;
}
