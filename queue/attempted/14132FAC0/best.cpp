// Streams an int padded to a width with a fill character, optionally with comma grouping (flag 1) and left
// aligned (flag 2).

struct sub_0000000140326C60_Stream;
struct Stream_1410E8510;
sub_0000000140326C60_Stream* sub_00000001413295D0(sub_0000000140326C60_Stream* pThis, const char* pText);   // 0x00000001413295D0
Stream_1410E8510* sub_00000001410E8510(Stream_1410E8510* pStream, char nChar);   // 0x00000001410E8510

struct Padded_14132FAC0
{
    const int* pValue;                      // 0x00
    unsigned char nFlags;                   // 0x08
    long long nWidth;                       // 0x10
    char nFill;                             // 0x18
};

// 0x000000014132FAC0
sub_0000000140326C60_Stream* sub_000000014132FAC0(sub_0000000140326C60_Stream* pStream, const Padded_14132FAC0& tPadded)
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
        sub_00000001413295D0(pStream, szBuffer + nPos);
        while (nPad > 0)
        {
            --nPad;
            sub_00000001410E8510((Stream_1410E8510*)pStream, tPadded.nFill);
        }
    }
    else
    {
        while (nPad > 0)
        {
            --nPad;
            sub_00000001410E8510((Stream_1410E8510*)pStream, tPadded.nFill);
        }
        sub_00000001413295D0(pStream, szBuffer + nPos);
    }
    return pStream;
}
