#include <new>
struct Value_140B50950 { unsigned long long n; };
struct SocketArray_140B44310
{
    void* pAllocator;                       // 0x00
    unsigned long long* pData;              // 0x08
    unsigned int nCount;                    // 0x10
    unsigned int nCapacity;                 // 0x14

    unsigned long long* Push();
};
struct Rec140B1B2E0;
void sub_0000000140B1BA90(SocketArray_140B44310* pArray, unsigned int nMinCapacity);   // 0x0000000140B1BA90
unsigned long long sub_0000000140BCEE70(const char* pText, unsigned long long nLength, unsigned long long* pValue, bool* pOverflow);   // 0x0000000140BCEE70
void sub_0000000140BD1C10(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10

inline unsigned long long* SocketArray_140B44310::Push()
{
    if (nCount == nCapacity)
        sub_0000000140B1BA90((SocketArray_140B44310*)((Rec140B1B2E0*)this), nCount + 1);
    unsigned long long* pSlot = &pData[nCount];
    new (pSlot) Value_140B50950();
    ++nCount;
    return pSlot;
}

inline bool IsSpace_140B50950(char c)
{
    return c == ' ' || (unsigned char)(c - '\t') <= 4;
}

inline bool ParseNumber_140B50950(const char** ppText, const char* pEnd, unsigned long long* pValue)
{
    while (*ppText < pEnd && IsSpace_140B50950(**ppText))
        ++*ppText;
    if (*ppText >= pEnd)
        return false;
    bool bOverflow = false;
    unsigned long long nRead = sub_0000000140BCEE70(*ppText, pEnd - *ppText, pValue, &bOverflow);
    if (bOverflow)
        return false;
    *ppText += nRead;
    return true;
}

// Reads the rest of a CDN config line as numbers separated by blanks and appends them to the array.
// 0x0000000140B50950
bool sub_0000000140B50950(const char* szKey, const char** ppText, const char* pEnd, SocketArray_140B44310* pValues)
{
    while (*ppText < pEnd)
    {
        unsigned long long* pValue = pValues->Push();
        if (!ParseNumber_140B50950(ppText, pEnd, pValue))
        {
            sub_0000000140BD1C10("tact", 4, "<>", 0, "Invalid CDN config. Missing or invalid value for key '%s'.", szKey);
            return false;
        }
    }
    return true;
}
