// Finds the web route for a request path: the one with the same name, or the one whose expression matches it (the
// whole match is then taken out of the captured parts). Returns a copy of its handler, or of the default one.
#include <string.h>

struct Storage_1400781C0
{
    unsigned long long nValue;              // 0x00
    char aRest[0x20];                       // 0x08
};
Storage_1400781C0* sub_00000001400781C0(Storage_1400781C0* pDest, Storage_1400781C0* pSource);   // 0x00000001400781C0

struct Callback_1413A7A60 : Storage_1400781C0
{
    Callback_1413A7A60(const Callback_1413A7A60& t)
    {
        nValue = 1;
        sub_00000001400781C0(this, (Storage_1400781C0*)&t);
    }
};

struct Regex_141399420
{
    const void* pCode;                      // 0x00
    const void* pExtra;                     // 0x08

    bool IsSet() const { return pCode != nullptr; }
};
struct View_1413A8E90
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
struct Element_14133F7F0;
struct Vector_14133F7F0
{
    Element_14133F7F0* pData;               // 0x00
    unsigned long long nSize;               // 0x08
};
struct Array_14005CE20;
int sub_00000001413A8E90(const Regex_141399420* pRegex, const View_1413A8E90* pSubject, Array_14005CE20* pParts);   // 0x00000001413A8E90
Element_14133F7F0* sub_000000014133F7F0(Vector_14133F7F0* pThis, Element_14133F7F0* pWhere);   // 0x000000014133F7F0

struct Route_1413A7A60
{
    View_1413A8E90 tName;                   // 0x00
    char a10[0x18];
    Callback_1413A7A60 tHandler;            // 0x28
    Regex_141399420 tRegex;                 // 0x50
};
inline const unsigned long long& Min_1413A7A60(const unsigned long long& x, const unsigned long long& y) { return x >= y ? y : x; }
inline int Compare_1413A7A60(const View_1413A8E90& a, const View_1413A8E90& b)
{
    const unsigned long long nLength = Min_1413A7A60(b.nSize, a.nSize);
    int nOrder = 0;
    if (nLength)
        nOrder = memcmp(a.pData, b.pData, nLength);
    if (!nOrder)
        nOrder = (int)a.nSize - (int)b.nSize;
    return nOrder;
}
struct Node_1413A7A60
{
    Node_1413A7A60* pNext;                  // 0x00
    unsigned long long nHash;               // 0x08
    Route_1413A7A60* pRoute;                // 0x10
};
struct Iterator_1413A7A60
{
    Node_1413A7A60* pNode;                  // 0x00
    Node_1413A7A60** ppBucket;              // 0x08
    Node_1413A7A60** ppEnd;                 // 0x10

    Iterator_1413A7A60() {}
    Iterator_1413A7A60(Node_1413A7A60* n, Node_1413A7A60** p, Node_1413A7A60** e) : pNode(n), ppBucket(p), ppEnd(e) {}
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
        if (pNode > (Node_1413A7A60*)0)
            pNode = pNode->pNext;
        if (pNode <= (Node_1413A7A60*)0)
            SkipEmpty();
    }
};
struct Routes_1413A7A60
{
    unsigned long long nBuckets;            // 0x00
    Node_1413A7A60** ppBuckets;             // 0x08

    Iterator_1413A7A60 Begin()
    {
        if (ppBuckets)
        {
            Iterator_1413A7A60 it(*ppBuckets, ppBuckets, ppBuckets + nBuckets);
            if (!it.pNode)
                it.SkipEmpty();
            return it;
        }
        return Iterator_1413A7A60(nullptr, nullptr, nullptr);
    }
    Iterator_1413A7A60 End() { return Iterator_1413A7A60(nullptr, nullptr, nullptr); }
};
struct Server_1413A7A60
{
    char a00[0xA8];
    Callback_1413A7A60 tDefault;            // 0xA8
    Routes_1413A7A60 tRoutes;               // 0xD0

    Callback_1413A7A60 sub_00000001413A7A60(const View_1413A8E90& tPath, Vector_14133F7F0& tParts);
};

// 0x00000001413A7A60
Callback_1413A7A60 Server_1413A7A60::sub_00000001413A7A60(const View_1413A8E90& tPath, Vector_14133F7F0& tParts)
{
    for (Iterator_1413A7A60 it = tRoutes.Begin(); it.pNode > (Node_1413A7A60*)0; it.Next())
    {
        Route_1413A7A60* pRoute = it.pNode->pRoute;
        if (!pRoute->tRegex.IsSet() && Compare_1413A7A60(pRoute->tName, tPath) == 0)
            return pRoute->tHandler;
        if (sub_00000001413A8E90(&pRoute->tRegex, &tPath, (Array_14005CE20*)&tParts) > 0)
        {
            sub_000000014133F7F0(&tParts, tParts.pData);
            return it.pNode->pRoute->tHandler;
        }
    }
    return tDefault;
}
