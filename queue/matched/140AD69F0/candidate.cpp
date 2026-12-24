#include <new>
struct Value_140AD69F0 { unsigned long long n; };
struct SocketArray_140ACA350
{
    void* pAllocator;                       // 0x00
    unsigned long long* pData;              // 0x08
    unsigned int nCount;                    // 0x10
    unsigned int nCapacity;                 // 0x14

    unsigned long long* Push();
};
struct Rec140B1B2E0;
void sub_0000000140AA1BC0(SocketArray_140ACA350* pArray, unsigned int nMinCapacity);   // 0x0000000140AA1BC0
unsigned long long sub_0000000140B54280(const char* pText, unsigned long long nLength, unsigned long long* pValue, bool* pOverflow);   // 0x0000000140B54280
void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020

inline unsigned long long* SocketArray_140ACA350::Push()
{
    if (nCount == nCapacity)
        sub_0000000140AA1BC0((SocketArray_140ACA350*)((Rec140B1B2E0*)this), nCount + 1);
    unsigned long long* pSlot = &pData[nCount];
    new (pSlot) Value_140AD69F0();
    ++nCount;
    return pSlot;
}

inline bool IsSpace_140AD69F0(char c)
{
    return c == ' ' || (unsigned char)(c - '\t') <= 4;
}

inline bool ParseNumber_140AD69F0(const char** ppText, const char* pEnd, unsigned long long* pValue)
{
    while (*ppText < pEnd && IsSpace_140AD69F0(**ppText))
        ++*ppText;
    if (*ppText >= pEnd)
        return false;
    bool bOverflow = false;
    unsigned long long nRead = sub_0000000140B54280(*ppText, pEnd - *ppText, pValue, &bOverflow);
    if (bOverflow)
        return false;
    *ppText += nRead;
    return true;
}

// Reads the rest of a CDN config line as numbers separated by blanks and appends them to the array.
// 0x0000000140AD69F0
bool sub_0000000140AD69F0(const char* szKey, const char** ppText, const char* pEnd, SocketArray_140ACA350* pValues)
{
    while (*ppText < pEnd)
    {
        unsigned long long* pValue = pValues->Push();
        if (!ParseNumber_140AD69F0(ppText, pEnd, pValue))
        {
            sub_0000000140B57020("tact", 4, "<>", 0, "Invalid CDN config. Missing or invalid value for key '%s'.", szKey);
            return false;
        }
    }
    return true;
}
