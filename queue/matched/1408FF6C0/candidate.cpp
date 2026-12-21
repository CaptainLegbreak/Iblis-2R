// 0x00000001408FF6C0  copy constructor of a record of plain fields followed by a string with a 96-byte inline buffer.

#include <new>

extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)

struct String_14005CEC0;
void sub_000000014005CEC0(String_14005CEC0* pString, unsigned long long nRequired);   // 0x000000014005CEC0

// A string with a 96-byte buffer inside it; the capacity's high bit marks the inline buffer.
struct String_1408FF8A0
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    unsigned long long nCapacity : 63;  // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[0x60];                 // 0x18

    String_1408FF8A0(const String_1408FF8A0& tOther)
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 15;
        bLocal = 1;
        aBuffer[0] = 0;
        unsigned long long n = tOther.nSize;
        const char* pText = tOther.pData;
        nCapacity = 0x5f;
        sub_000000014005CEC0(reinterpret_cast<String_14005CEC0*>(this), n);
        if (n)
            memcpy(pData, pText, n);
        pData[n] = 0;
        nSize = n;
    }
};

struct Record_1408FF6C0
{
    unsigned char n00;          // 0x00
    unsigned char n01;          // 0x01
    int n04;                    // 0x04
    int n08;                    // 0x08
    int n0C;                    // 0x0C
    int n10;                    // 0x10
    int n14;                    // 0x14
    int n18;                    // 0x18
    long long n20;              // 0x20
    long long n28;              // 0x28
    long long n30;              // 0x30
    long long n38;              // 0x38
    long long n40;              // 0x40
    String_1408FF8A0 tName;     // 0x48
};

// 0x00000001408FF6C0
void sub_00000001408FF6C0(Record_1408FF6C0* pDest, const Record_1408FF6C0* pSource)
{
    new (pDest) Record_1408FF6C0(*pSource);
}
