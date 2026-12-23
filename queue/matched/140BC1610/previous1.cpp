// Move constructor of a UTF-16 string with a 16-character inline buffer: takes over owned storage and leaves the source empty
// on its own buffer; storage the source does not own (top bit of the capacity word) is copied instead.

struct WideString_140A2CEF0;
void sub_0000000140A2CBF0(WideString_140A2CEF0* pObject, const wchar_t* pData, unsigned long long nSize);   // 0x0000000140A2CBF0

struct String_0000000140BC1610
{
    wchar_t* pData;                              // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    wchar_t aBuffer[16];                             // 0x18

    String_0000000140BC1610(String_0000000140BC1610&& other);
};

// 0x0000000140BC1610
String_0000000140BC1610::String_0000000140BC1610(String_0000000140BC1610&& other)
{
    if (!other.bNotOwned)
    {
        pData = other.pData;
        bNotOwned = 0;
        nSize = other.nSize;
        nCapacity = other.nCapacity;
        other.pData = other.aBuffer;
        other.nSize = 0;
        other.nCapacity = 15;
        other.bNotOwned = 1;
        other.pData[0] = 0;
    }
    else
    {
        sub_0000000140A2CBF0(reinterpret_cast<WideString_140A2CEF0*>(this), other.pData, other.nSize);
    }
}
