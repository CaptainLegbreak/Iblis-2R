#include <string.h>

struct String_1400357E0;
struct View_1400F2880;
struct Param2_1400648B0 { unsigned long long value; };
String_1400357E0* sub_00000001400648B0(String_1400357E0* pString, const char* pText, Param2_1400648B0 nCount);   // 0x00000001400648B0
String_1400357E0* sub_00000001400F2880(String_1400357E0* pString, const View_1400F2880* pView);   // 0x00000001400F2880

// A text with room for 159 characters in place.
struct Item_1404C47D0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0xA0];                     // 0x18

    Item_1404C47D0& operator=(const Item_1404C47D0& tOther)
    {
        if (this != &tOther)
            sub_00000001400648B0(reinterpret_cast<String_1400357E0*>(this), tOther.pData, { tOther.nSize });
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
inline bool operator<(const Item_1404C47D0& tLeft, const Item_1404C47D0& tRight)
{
    return CompareText(tLeft.pData, tLeft.nSize, tRight.pData, tRight.nSize) < 0;
}

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_1404C47D0
{
    Item_1404C47D0* pFirst;                 // 0x00
    Item_1404C47D0* pAssign;                // 0x08
    Item_1404C47D0* pLast;                  // 0x10
};
struct Result_1404C47D0
{
    Item_1404C47D0* pItem;                  // 0x00
    bool bInserted;                         // 0x08
};

struct Set_1404C47D0
{
    Item_1404C47D0* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    void Append(const Item_1404C47D0* pItem);   // 0x00000001404C6100
    // iblis: differs this unit's own view of the types; same registers and sizes
    Gap_1404C47D0 InsertGap(Item_1404C47D0* pWhere);   // 0x00000001404C6A80
    // iblis: differs this unit's own view of the types; same registers and sizes
    __forceinline void Insert(Item_1404C47D0* pWhere, const Item_1404C47D0& tItem)
    {
        Gap_1404C47D0 tGap = InsertGap(pWhere);
        if (tGap.pFirst == tGap.pAssign)
            sub_00000001400F2880(reinterpret_cast<String_1400357E0*>(tGap.pAssign), reinterpret_cast<const View_1400F2880*>(&tItem));
        else
            *tGap.pFirst = tItem;
    }
    long long IndexOf(const Item_1404C47D0* p) const { return p - pData; }
    Result_1404C47D0 sub_00000001404C47D0(const Item_1404C47D0& tItem);
};

struct Range_1404C47D0
{
    Item_1404C47D0* pFirst;
    Item_1404C47D0* pLast;
};

// Inserts a text into a sorted array of texts, unless it is there already.
// 0x00000001404C47D0
Result_1404C47D0 Set_1404C47D0::sub_00000001404C47D0(const Item_1404C47D0& tItem)
{
    Item_1404C47D0* const pEnd = pData + nSize;
    Range_1404C47D0 t = { pData, pEnd };
    while (t.pFirst != t.pLast)
    {
        Item_1404C47D0* pMiddle = t.pFirst + (t.pLast - t.pFirst) / 2;
        if (*pMiddle < tItem)
            t.pFirst = pMiddle + 1;
        else
            t.pLast = pMiddle;
    }
    Item_1404C47D0*& pWhere = t.pFirst;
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
