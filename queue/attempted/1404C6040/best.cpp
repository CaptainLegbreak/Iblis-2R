struct Member20_14050F630;
Member20_14050F630* sub_00000001400869B0(Member20_14050F630* pThis, Member20_14050F630* pRight);   // 0x00000001400869B0

struct __declspec(align(16)) Member_1404C6040
{
    long long a[2];
    Member_1404C6040& operator=(Member_1404C6040&& tRight)
    {
        sub_00000001400869B0(reinterpret_cast<Member20_14050F630*>(this), reinterpret_cast<Member20_14050F630*>(&tRight));
        return *this;
    }
};

struct Quad_1404C6040
{
    float aValues[4];
};

struct Element_1404C6040
{
    void* pKey;                             // 0x00
    Member_1404C6040 tMember;               // 0x10
    Quad_1404C6040 tFirst;                  // 0x20
    Quad_1404C6040 tSecond;                 // 0x30
};

void sub_00000001404C9A20(Element_1404C6040* pFirst, Element_1404C6040* pLast);   // 0x00000001404C9A20
// iblis: differs the same 0x40-byte element as Element_1404C9A20, laid out here with the members this assignment copies

template <class T>
__forceinline T* MoveRange_1404C6040(T* pFirst, T* pLast, T* pDest)
{
    for (; pFirst != pLast; ++pDest, ++pFirst)
        *pDest = static_cast<T&&>(*pFirst);
    return pDest;
}

struct Vector_1404C6040
{
    Element_1404C6040* pData;               // 0x00
    unsigned long long nSize;               // 0x08

    Element_1404C6040* Erase(Element_1404C6040* pWhere);
};

// Removes the element at pWhere: moves the later ones down, destroys the last and returns pWhere.
// 0x00000001404C6040
Element_1404C6040* Vector_1404C6040::Erase(Element_1404C6040* pWhere)
{
    Element_1404C6040* pNewLast = MoveRange_1404C6040(pWhere + 1, pData + nSize, pWhere);
    sub_00000001404C9A20(pNewLast, pData + nSize);
    --nSize;
    return pWhere;
}
