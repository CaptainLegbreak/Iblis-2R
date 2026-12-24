// Finds the web route for a request path: the one with the same name, or the one whose expression matches it (the
// whole match is then taken out of the captured parts). Returns a copy of its handler, or of the default one.
#include <string.h>

struct Storage_14006E5A0
{
    unsigned long long nValue;              // 0x00
    char aRest[0x20];                       // 0x08
};
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0* pDest, Storage_14006E5A0* pSource);   // 0x000000014006E5A0

struct Callback_141318D20 : Storage_14006E5A0
{
    Callback_141318D20(const Callback_141318D20& t)
    {
        nValue = 1;
        sub_000000014006E5A0(this, (Storage_14006E5A0*)&t);
    }
};

struct Regex_14130A5C0
{
    const void* pCode;                      // 0x00
    const void* pExtra;                     // 0x08

    bool IsSet() const { return pCode != nullptr; }
};
struct View_14131A150
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
struct Element_1412B8D30;
struct Vector_1412B8D30
{
    Element_1412B8D30* pData;               // 0x00
    unsigned long long nSize;               // 0x08
};
struct Array_14005CE30;
int sub_000000014131A150(const Regex_14130A5C0* pRegex, const View_14131A150* pSubject, Array_14005CE30* pParts);   // 0x000000014131A150
Element_1412B8D30* sub_00000001412B8D30(Vector_1412B8D30* pThis, Element_1412B8D30* pWhere);   // 0x00000001412B8D30

struct Route_141318D20
{
    View_14131A150 tName;                   // 0x00
    char a10[0x18];
    Callback_141318D20 tHandler;            // 0x28
    Regex_14130A5C0 tRegex;                 // 0x50
};
inline const unsigned long long& Min_141318D20(const unsigned long long& x, const unsigned long long& y) { return x >= y ? y : x; }
inline int Compare_141318D20(const View_14131A150& a, const View_14131A150& b)
{
    const unsigned long long nLength = Min_141318D20(b.nSize, a.nSize);
    int nOrder = 0;
    if (nLength)
        nOrder = memcmp(a.pData, b.pData, nLength);
    if (!nOrder)
        nOrder = (int)a.nSize - (int)b.nSize;
    return nOrder;
}
struct Node_141318D20
{
    Node_141318D20* pNext;                  // 0x00
    unsigned long long nHash;               // 0x08
    Route_141318D20* pRoute;                // 0x10
};
struct Iterator_141318D20
{
    Node_141318D20* pNode;                  // 0x00
    Node_141318D20** ppBucket;              // 0x08
    Node_141318D20** ppEnd;                 // 0x10

    Iterator_141318D20() {}
    Iterator_141318D20(Node_141318D20* n, Node_141318D20** p, Node_141318D20** e) : pNode(n), ppBucket(p), ppEnd(e) {}
    void SkipEmpty()
    {
        for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
        {
            pNode = *ppBucket;
            if (pNode != nullptr)
                break;
        }
    }
    // the tests are ordering ones: the image tests the node again after the calls
    void Next()
    {
        if (pNode > (Node_141318D20*)0)
            pNode = pNode->pNext;
        if (pNode <= (Node_141318D20*)0)
            SkipEmpty();
    }
};
struct Routes_141318D20
{
    unsigned long long nBuckets;            // 0x00
    Node_141318D20** ppBuckets;             // 0x08

    Iterator_141318D20 Begin()
    {
        if (ppBuckets)
        {
            Iterator_141318D20 it(*ppBuckets, ppBuckets, ppBuckets + nBuckets);
            if (!it.pNode)
                it.SkipEmpty();
            return it;
        }
        return Iterator_141318D20(nullptr, nullptr, nullptr);
    }
    Iterator_141318D20 End() { return Iterator_141318D20(nullptr, nullptr, nullptr); }
};
struct Server_141318D20
{
    char a00[0xA8];
    Callback_141318D20 tDefault;            // 0xA8
    Routes_141318D20 tRoutes;               // 0xD0

    Callback_141318D20 sub_0000000141318D20(const View_14131A150& tPath, Vector_1412B8D30& tParts);
};

// 0x0000000141318D20
Callback_141318D20 Server_141318D20::sub_0000000141318D20(const View_14131A150& tPath, Vector_1412B8D30& tParts)
{
    for (Iterator_141318D20 it = tRoutes.Begin(); it.pNode > (Node_141318D20*)0; it.Next())
    {
        Route_141318D20* pRoute = it.pNode->pRoute;
        if (!pRoute->tRegex.IsSet() && Compare_141318D20(pRoute->tName, tPath) == 0)
            return pRoute->tHandler;
        if (sub_000000014131A150(&pRoute->tRegex, &tPath, (Array_14005CE30*)&tParts) > 0)
        {
            sub_00000001412B8D30(&tParts, tParts.pData);
            return it.pNode->pRoute->tHandler;
        }
    }
    return tDefault;
}
