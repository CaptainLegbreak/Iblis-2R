#include <new>
struct String_14025D300
{
    void* aData[0xB8 / 8];

    String_14025D300(String_14025D300&& other);   // 0x000000014025D300
};
void Part_140695940(void* pDest, const void* pSource);   // 0x0000000140695C20

struct Second_1406962A0
{
    char aData[0x18];                       // 0x00
    unsigned char nFlag;                    // 0x18

    __forceinline Second_1406962A0& operator=(const Second_1406962A0& other)
    {
        Part_140695940(aData, other.aData);
        nFlag = other.nFlag;
        return *this;
    }
};

struct Object_1406954C0
{
    String_14025D300 aFirst;                // 0x00
    alignas(8) Second_1406962A0 tSecond;    // 0xB8

    __forceinline Object_1406954C0& operator=(const Object_1406954C0& other)
    {
        ::new ((void*)&aFirst) String_14025D300(const_cast<String_14025D300&&>(other.aFirst));
        tSecond = other.tSecond;
        return *this;
    }
};

// 0x00000001406962A0
Object_1406954C0* sub_00000001406962A0(const Object_1406954C0* pFirst, const Object_1406954C0* pLast, Object_1406954C0* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        *pDest = *pFirst;
    return pDest;
}

