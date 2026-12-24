struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
#include <new>

struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    __forceinline String_1400357E0(const String_1400357E0& t) { sub_000000014005CDB0(this, t.pData, t.nSize); }
};
struct Array_14005CE30
{
    String_1400357E0* pData;                // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10  the top bit marks storage the array does not own
    unsigned long long bNotOwned : 1;

    void Append(const String_1400357E0& tValue);
};
void sub_000000014005CCD0(Array_14005CE30* pArray, unsigned long long nMinimum);   // 0x000000014005CCD0

// Appends a copy of the string; a string that lives in this array is found again after the storage grows.
// 0x000000014009FDE0
void Array_14005CE30::Append(const String_1400357E0& tValue)
{
    unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        sub_000000014005CCD0(this, nCapacity + 1);
    String_1400357E0* p = pData + nSize;
    if (nIndex < nSize)
        new (p) String_1400357E0(pData[nIndex]);
    else
        new (p) String_1400357E0(tValue);
    ++nSize;
}
