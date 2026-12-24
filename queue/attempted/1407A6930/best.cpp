// Reads one token from a text buffer: either a double-quoted string (backslash escapes) or a
// bare word that stops at braces, ';', parentheses or anything that isn't a word character.
// Reports a parse/syntax error through the context when a quoted string isn't closed.

struct Context_1407A6930;

int sub_0000000140795140(Context_1407A6930* pContext, const char* szFormat, ...);   // 0x0000000140795140

// character class table: 0x10 printable, 0x1000/0x2000 separator classes
extern const unsigned short g_0000000141CF8320[256];   // 0x0000000141CF8320
extern const char g_0000000141568C30[];   // 0x0000000141568C30

static __forceinline int ReportBadChar_1407A6930(Context_1407A6930* pContext, int nPos, unsigned char c, const char* szWhat)
{
    if (c == 0)
        return sub_0000000140795140(pContext, "parse error (c%d): unexpected end of file, %s", nPos, szWhat);
    if (g_0000000141CF8320[c] & 0x10)
        return sub_0000000140795140(pContext, "syntax error (c%d): invalid character%s: '%c', %s", nPos, g_0000000141568C30, (int)(char)c, szWhat);
    return sub_0000000140795140(pContext, "syntax error (c%d): invalid character%s: (ASCII %d), %s", nPos, g_0000000141568C30, (int)(char)c, szWhat);
}

struct Token_1407A6930
{
    const char* pText;
    unsigned int nLength;
};

// 0x00000001407A6930
unsigned int sub_00000001407A6930(const char* pText, unsigned int nLength, unsigned int nColumn, Token_1407A6930* pToken, Context_1407A6930* pContext)
{
    const char* pStart = pText;
    unsigned int i = 0;
    unsigned int nUsed;
    if (*pText == '"')
    {
        pStart = pText + 1;
        unsigned int nEnd = nLength - 1;
        if (nEnd != 0)
        {
            do
            {
                char c = pStart[i];
                if (c == '"')
                    break;
                ++i;
                if (c == '\\')
                {
                    if (i >= nEnd)
                        break;
                    ++i;
                }
            } while (i < nEnd);
        }
        unsigned int nResult;
        if (pStart[i] == '"')
            nResult = i + 1;
        else
        {
        {
            int nPos = (int)(i + nColumn);
            i = ReportBadChar_1407A6930(pContext, nPos, *(pText + nPos - nColumn - 1), "missing \"");
            nResult = i;
        }
        }
        nUsed = nResult + 1;
    }
    else
    {
        if (nLength != 0)
        {
            do
            {
                unsigned char c = (unsigned char)pText[i];
                if (c != '\\')
                {
                    if ((g_0000000141CF8320[c] & 0x3010) != 0x10 || c == '{' || c == '}' || c == ';' || c == '(' || c == ')')
                        break;
                }
                else
                {
                    ++i;
                    if (i >= nLength)
                        break;
                }
                ++i;
            } while (i < nLength);
        }
        nUsed = i;
    }
    Token_1407A6930 tToken = { pStart, i };
    *pToken = tToken;
    return nUsed;
}
