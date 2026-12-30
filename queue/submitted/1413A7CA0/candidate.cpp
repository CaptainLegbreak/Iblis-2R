// iblis: std:c++17
typedef unsigned long long size_t;
extern "C" size_t __cdecl strlen(const char*);
extern "C" int __cdecl strcmp(const char*, const char*);
#pragma intrinsic(strlen, strcmp)

struct Attribute_1413A7CA0
{
    const char* szName;                     // 0x00
    const char* szValue;                    // 0x08
    Attribute_1413A7CA0* pNext;             // 0x10
};
struct AttributeSet_1413A7CA0
{
    Attribute_1413A7CA0* pFirst;            // 0x00
};

static const char g_szLast[] = "attribute";

// The order of two names. Of the names of one letter, "x" goes last; against a longer name such a name counts as
// if the longer one were "u". "attribute" goes after every other longer name.
static __forceinline int CompareNames(const Attribute_1413A7CA0* pLeft, const Attribute_1413A7CA0* pRight)
{
    const int nLeft = (int)strlen(pLeft->szName);
    const int nRight = (int)strlen(pRight->szName);
    if (nLeft == 1 && nRight == 1)
    {
        if (pLeft->szName[0] == pRight->szName[0])
            return 0;
        if (pLeft->szName[0] == 'x')
            return 1;
        if (pRight->szName[0] == 'x')
            return -1;
        return pLeft->szName[0] - pRight->szName[0];
    }
    if (nLeft == 1)
        return pLeft->szName[0] - 'u';
    if (nRight == 1)
        return 'u' - pRight->szName[0];
    const int nResult = strcmp(pLeft->szName, pRight->szName);
    if (nResult != 0)
    {
        if (strcmp(pRight->szName, g_szLast) == 0)
            return 1;
        if (strcmp(pLeft->szName, g_szLast) == 0)
            return -1;
    }
    return nResult;
}

// Puts an attribute into its place in the sorted list; false when the list has the name already.
// 0x00000001413A7CA0
bool sub_00000001413A7CA0(AttributeSet_1413A7CA0* pThis, Attribute_1413A7CA0* pNew, bool bSpecialOrder)
{
    bool bAdded = true;
    if (!pThis->pFirst)
    {
        pNew->pNext = nullptr;
        pThis->pFirst = pNew;
    }
    else
    {
        Attribute_1413A7CA0* pCurrent = pThis->pFirst;
        Attribute_1413A7CA0* pPrevious = nullptr;
        for (;;)
        {
            if (!pCurrent)
            {
                pPrevious->pNext = pNew;
                pNew->pNext = nullptr;
                break;
            }
            int nOrder;
            if (bSpecialOrder)
                nOrder = CompareNames(pNew, pCurrent);
            else
                nOrder = strcmp(pNew->szName, pCurrent->szName);
            if (nOrder < 0)
            {
                if (!pPrevious)
                    pThis->pFirst = pNew;
                else
                    pPrevious->pNext = pNew;
                pNew->pNext = pCurrent;
                break;
            }
            if (nOrder == 0)
            {
                bAdded = false;
                break;
            }
            pPrevious = pCurrent;
            pCurrent = pCurrent->pNext;
        }
    }
    return bAdded;
}
