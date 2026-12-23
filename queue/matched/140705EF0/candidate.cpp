#include <new>
struct String_1402A5050
{
    void* aData[0xB8 / 8];

    String_1402A5050(String_1402A5050&& other);   // 0x00000001402A5050
};
void Part_140705590(void* pDest, const void* pSource);   // 0x0000000140705870

struct Second_140705EF0
{
    char aData[0x18];                       // 0x00
    unsigned char nFlag;                    // 0x18

    __forceinline Second_140705EF0& operator=(const Second_140705EF0& other)
    {
        Part_140705590(aData, other.aData);
        nFlag = other.nFlag;
        return *this;
    }
};

struct Object_140705110
{
    String_1402A5050 aFirst;                // 0x00
    alignas(8) Second_140705EF0 tSecond;    // 0xB8

    __forceinline Object_140705110& operator=(const Object_140705110& other)
    {
        ::new ((void*)&aFirst) String_1402A5050(const_cast<String_1402A5050&&>(other.aFirst));
        tSecond = other.tSecond;
        return *this;
    }
};

// 0x0000000140705EF0
Object_140705110* sub_0000000140705EF0(const Object_140705110* pFirst, const Object_140705110* pLast, Object_140705110* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        *pDest = *pFirst;
    return pDest;
}

