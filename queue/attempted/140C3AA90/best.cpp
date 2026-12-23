// Adds a handle to another handle's list (at most five, no repeats): 0 when added, 2 for a bad handle, 5 when full, 6 when already there.
struct Array_140855000;
void sub_000000014088B980(Array_140855000* pArray, unsigned long long nCapacity);   // 0x000000014088B980

struct Vector_140C3AA90
{
    unsigned long long* pData;              // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    unsigned long long* begin() { return pData; }
    unsigned long long* end() { return pData + nSize; }
    void push_back(const unsigned long long& n)
    {
        if (nSize == nCapacity)
            sub_000000014088B980((Array_140855000*)this, nCapacity + 1);
        pData[nSize] = n;
        ++nSize;
    }
};
struct Object_140C3AA90
{
    char unk0x000[0x118];
    Vector_140C3AA90 aLinked;               // 0x118
};
struct Node_140C3AA90
{
    Node_140C3AA90* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
    Object_140C3AA90* pObject;              // 0x10
};
extern unsigned long long g_0000000141D1ED40;   // 0x0000000141D1ED40
extern Node_140C3AA90** g_0000000141D1ED48;   // 0x0000000141D1ED48

extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

static __forceinline unsigned long long Hash(unsigned long long h)
{
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return h ^ (h >> 33);
}
static __forceinline Node_140C3AA90* Find(unsigned long long nKey)
{
    if (!g_0000000141D1ED48)
        return 0;
    Node_140C3AA90** ppLink = &g_0000000141D1ED48[Hash(nKey) & (g_0000000141D1ED40 - 1)];
    for (Node_140C3AA90* pNode = *ppLink; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
        ppLink = &pNode->pNext;
    return *ppLink;
}

static __forceinline unsigned long long* FindIn(unsigned long long* pAt, unsigned long long* pEnd, const unsigned long long& n)
{
    for (; pAt != pEnd; ++pAt)
        if (*pAt == n)
            break;
    return pAt;
}

// 0x0000000140C3AA90
int sub_0000000140C3AA90(unsigned long long hObject, unsigned long long hLinked)
{
    if (hObject == -1 || hLinked == -1)
        return 2;
    Node_140C3AA90* const pNode = Find(hObject);
    Node_140C3AA90* const pOther = Find(hLinked);
    if (!pNode || !pOther)
        return 2;
    {
        Object_140C3AA90* const pObject = pNode->pObject;
        if (pObject->aLinked.nSize < 5)
        {
            _ReadWriteBarrier();
            Vector_140C3AA90& aLinked = pObject->aLinked;
            unsigned long long* const pFound = FindIn(aLinked.begin(), aLinked.end(), hLinked);
            _ReadWriteBarrier();
            if (pFound == aLinked.end())
            {
                aLinked.push_back(hLinked);
                return 0;
            }
            return 6;
        }
        return 5;
    }
}
