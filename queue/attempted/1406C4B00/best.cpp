// 0x00000001406C4B00  parses a subtitle time "hh:mm:ss,mmm" (split on ':' and ',' in place) into milliseconds.

long __cdecl sub_0000000141582208(const char* pText, char** ppEnd, int nBase);   // 0x0000000141582208

struct SubtitleParser_1406C4B00
{
    int ParseTime(char* pText, unsigned long long nLength);
};

// 0x00000001406C4B00
int SubtitleParser_1406C4B00::ParseTime(char* pText, unsigned long long nLength)
{
    char* apParts[4] = { pText, nullptr, nullptr, nullptr };
    long long nPart = 0;
    for (int i = 0; i < nLength; ++i)
    {
        if (nPart >= 4)
            continue;
        char c = pText[i];
        if (c != ',' && c != ':')
            continue;
        ++nPart;
        pText[i] = 0;
        if (nPart >= 4)
            continue;
        ++i;
        apParts[nPart] = pText + i;
    }
    int nTotal = 0;
    for (long long k = 0; k < 4; ++k)
    {
        int nValue = sub_0000000141582208(apParts[k], nullptr, 10);
        switch (k)
        {
        case 0: nValue *= 60;
        case 1: nValue *= 60;
        case 2: nValue *= 1000;
        }
        nTotal += nValue;
    }
    return nTotal;
}
