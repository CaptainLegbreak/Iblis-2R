#include <string.h>

struct String_140035890;
struct View_140111C30;
struct Param2_140069E00 { unsigned long long value; };
String_140035890* sub_0000000140069E00(String_140035890* pString, const char* pText, Param2_140069E00 nCount);   // 0x0000000140069E00
String_140035890* sub_0000000140111C30(String_140035890* pString, const View_140111C30* pView);   // 0x0000000140111C30

// A text with room for 159 characters in place.
struct Item_140533070
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0xA0];                     // 0x18

    Item_140533070& operator=(const Item_140533070& tOther)
    {
        if (this != &tOther)
            sub_0000000140069E00(reinterpret_cast<String_140035890*>(this), tOther.pData, { tOther.nSize });
        return *this;
    }
};

inline int CompareText(const char* pLeft, unsigned long long nLeft, const char* pRight, unsigned long long nRight)
{
    unsigned long long nCompare = nRight >= nLeft ? nLeft : nRight;
    if (nCompare)
    {
        int nResult = memcmp(pLeft, pRight, nCompare);
        if (nResult)
            return nResult;
    }
    return (int)(nLeft - nRight);
}
inline bool operator<(const Item_140533070& tLeft, const Item_140533070& tRight)
{
    return CompareText(tLeft.pData, tLeft.nSize, tRight.pData, tRight.nSize) < 0;
}

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_140533070
{
    Item_140533070* pFirst;                 // 0x00
    Item_140533070* pAssign;                // 0x08
    Item_140533070* pLast;                  // 0x10
};
struct Result_140533070
{
    Item_140533070* pItem;                  // 0x00
    bool bInserted;                         // 0x08
};

struct Set_140533070
{
    Item_140533070* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    void Append(const Item_140533070* pItem);   // 0x00000001405349A0
    // iblis: differs this unit's own view of the types; same registers and sizes
    Gap_140533070 InsertGap(Item_140533070* pWhere);   // 0x0000000140535320
    // iblis: differs this unit's own view of the types; same registers and sizes
    __forceinline void Insert(Item_140533070* pWhere, const Item_140533070& tItem)
    {
        Gap_140533070 tGap = InsertGap(pWhere);
        if (tGap.pFirst == tGap.pAssign)
            sub_0000000140111C30(reinterpret_cast<String_140035890*>(tGap.pAssign), reinterpret_cast<const View_140111C30*>(&tItem));
        else
            *tGap.pFirst = tItem;
    }
    long long IndexOf(const Item_140533070* p) const { return p - pData; }
    Result_140533070 sub_0000000140533070(const Item_140533070& tItem);
};

struct Range_140533070
{
    Item_140533070* pFirst;
    Item_140533070* pLast;
};

// Inserts a text into a sorted array of texts, unless it is there already.
// 0x0000000140533070
Result_140533070 Set_140533070::sub_0000000140533070(const Item_140533070& tItem)
{
    Item_140533070* const pEnd = pData + nSize;
    Range_140533070 t = { pData, pEnd };
    while (t.pFirst != t.pLast)
    {
        Item_140533070* pMiddle = t.pFirst + (t.pLast - t.pFirst) / 2;
        if (*pMiddle < tItem)
            t.pFirst = pMiddle + 1;
        else
            t.pLast = pMiddle;
    }
    Item_140533070*& pWhere = t.pFirst;
    const long long nIndex = IndexOf(pWhere);
    if (pWhere == pEnd)
        Append(&tItem);
    else
    {
        if (!(tItem < *pWhere))
            return { pWhere, false };
        Insert(pWhere, tItem);
    }
    return { pData + nIndex, true };
}
