// 0x000000014097CA70  set the first n bytes of a keyed byte table entry from the variadic char arguments
#include <cstdarg>
struct Node_14097CA70
{
    Node_14097CA70* pNext;     // 0x00
    unsigned nKey;             // 0x08
    char* pBytes;              // 0x10
};

struct Map_14097CA70
{
    unsigned long long nBuckets;   // 0x00
    Node_14097CA70** pBuckets;     // 0x08

    static unsigned long long Hash(unsigned long long k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return k;
    }

    Node_14097CA70* Find(unsigned nKey) const
    {
        if (!pBuckets)
            return 0;
        Node_14097CA70** ppSlot = &pBuckets[Hash(nKey) & (nBuckets - 1)];
        for (Node_14097CA70* pNode = *ppSlot; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
            ppSlot = &pNode->pNext;
        return *ppSlot;
    }
};
extern char g_0000000141D0D258[];   // 0x0000000141D0D258
// iblis: differs the registry only knows a char array here; it is the byte table map (count, buckets)
void sub_000000014097C920(unsigned nKey, unsigned nCount); // 0x000000014097C920

// 0x000000014097CA70
void sub_000000014097CA70(unsigned nKey, unsigned nCount, char nValue, ...)
{
    sub_000000014097C920(nKey, nCount);
    if (nCount == 0)
        return;
    va_list ap;
    va_start(ap, nValue);
    unsigned i = 0;
    do
    {
        if (Node_14097CA70* pNode = (*(Map_14097CA70*)g_0000000141D0D258).Find(nKey))
            pNode->pBytes[i] = nValue;
        nValue = va_arg(ap, char);
    } while (++i != nCount);
    va_end(ap);
}
