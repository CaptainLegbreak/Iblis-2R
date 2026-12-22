struct Member20_14057E040;
Member20_14057E040* sub_0000000140097000(Member20_14057E040* pThis, Member20_14057E040* pRight);   // 0x0000000140097000

struct __declspec(align(16)) Member_1405348E0
{
    long long a[2];
    Member_1405348E0& operator=(Member_1405348E0&& tRight)
    {
        sub_0000000140097000(reinterpret_cast<Member20_14057E040*>(this), reinterpret_cast<Member20_14057E040*>(&tRight));
        return *this;
    }
};

struct Quad_1405348E0
{
    float aValues[4];
};

struct Element_1405348E0
{
    void* pKey;                             // 0x00
    Member_1405348E0 tMember;               // 0x10
    Quad_1405348E0 tFirst;                  // 0x20
    Quad_1405348E0 tSecond;                 // 0x30
};

void sub_00000001405382C0(Element_1405348E0* pFirst, Element_1405348E0* pLast);   // 0x00000001405382C0
// iblis: differs the same 0x40-byte element as Element_1405382C0, laid out here with the members this assignment copies

template <class T>
__forceinline T* MoveRange_1405348E0(T* pFirst, T* pLast, T* pDest)
{
    for (; pFirst != pLast; ++pDest, ++pFirst)
        *pDest = static_cast<T&&>(*pFirst);
    return pDest;
}

struct Vector_1405348E0
{
    Element_1405348E0* pData;               // 0x00
    unsigned long long nSize;               // 0x08

    Element_1405348E0* Erase(Element_1405348E0* pWhere);
};

// Removes the element at pWhere: moves the later ones down, destroys the last and returns pWhere.
// 0x00000001405348E0
Element_1405348E0* Vector_1405348E0::Erase(Element_1405348E0* pWhere)
{
    Element_1405348E0* pNewLast = MoveRange_1405348E0(pWhere + 1, pData + nSize, pWhere);
    sub_00000001405382C0(pNewLast, pData + nSize);
    --nSize;
    return pWhere;
}
