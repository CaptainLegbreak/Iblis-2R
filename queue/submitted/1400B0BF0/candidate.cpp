struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
#include <new>

struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    __forceinline String_140035890(const String_140035890& t) { sub_000000014005CDA0(this, t.pData, t.nSize); }
};
struct Array_14005CE20
{
    String_140035890* pData;                // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10  the top bit marks storage the array does not own
    unsigned long long bNotOwned : 1;

    void Append(const String_140035890& tValue);
};
void sub_000000014005CCC0(Array_14005CE20* pArray, unsigned long long nMinimum);   // 0x000000014005CCC0

// Appends a copy of the string; a string that lives in this array is found again after the storage grows.
// 0x00000001400B0BF0
void Array_14005CE20::Append(const String_140035890& tValue)
{
    unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        sub_000000014005CCC0(this, nCapacity + 1);
    String_140035890* p = pData + nSize;
    if (nIndex < nSize)
        new (p) String_140035890(pData[nIndex]);
    else
        new (p) String_140035890(tValue);
    ++nSize;
}
