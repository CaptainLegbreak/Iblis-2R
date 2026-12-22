#include <new>
struct String_1402A5050
{
    void* aData[0xB8 / 8];

    String_1402A5050(String_1402A5050&& other);   // 0x00000001402A5050
};
void sub_0000000140705870(void* pDest, const void* pSource);   // 0x0000000140705870

struct Second_140705EF0
{
    char aData[0x18];                       // 0x00
    unsigned char nFlag;                    // 0x18

    __forceinline Second_140705EF0& operator=(const Second_140705EF0& other)
    {
        sub_0000000140705870(aData, other.aData);
        nFlag = other.nFlag;
        return *this;
    }
};

struct Element_0000000140705EF0
{
    String_1402A5050 aFirst;                // 0x00
    alignas(8) Second_140705EF0 tSecond;    // 0xB8

    __forceinline Element_0000000140705EF0& operator=(const Element_0000000140705EF0& other)
    {
        ::new ((void*)&aFirst) String_1402A5050(const_cast<String_1402A5050&&>(other.aFirst));
        tSecond = other.tSecond;
        return *this;
    }
};

// 0x0000000140705EF0
Element_0000000140705EF0* sub_0000000140705EF0(const Element_0000000140705EF0* pFirst, const Element_0000000140705EF0* pLast, Element_0000000140705EF0* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        *pDest = *pFirst;
    return pDest;
}

