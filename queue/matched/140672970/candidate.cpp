// Picks the middle one of three keys, ordered by kind and then by the value the map holds for the key.
struct BlzIntHashTable;
int* sub_000000014042BC90(BlzIntHashTable* self, const int* key);   // 0x000000014042BC90

struct Key_140672970
{
    int nFirst;                             // 0x00
    int nSecond;                            // 0x04
    int nKind;                              // 0x08
};
struct Context_140672970
{
    char unk0x00[0x2A0];
    char tOrder[0x20];                      // 0x2A0
};
struct Less_140672970
{
    Context_140672970* pContext;

    __forceinline bool operator()(const Key_140672970& a, const Key_140672970& b) const
    {
        if (a.nKind != b.nKind)
            return a.nKind < b.nKind;
        if (a.nKind == 1)
            return *sub_000000014042BC90((BlzIntHashTable*)pContext->tOrder, &a.nFirst) < *sub_000000014042BC90((BlzIntHashTable*)pContext->tOrder, &b.nFirst);
        return *sub_000000014042BC90((BlzIntHashTable*)pContext->tOrder, &a.nSecond) < *sub_000000014042BC90((BlzIntHashTable*)pContext->tOrder, &b.nSecond);
    }
};

// 0x0000000140672970
const Key_140672970& sub_0000000140672970(const Key_140672970& a, const Key_140672970& b, const Key_140672970& c, Less_140672970 tLess)
{
    if (tLess(a, b))
    {
        if (tLess(b, c))
            return b;
        if (tLess(a, c))
            return c;
        return a;
    }
    if (tLess(a, c))
        return a;
    if (tLess(b, c))
        return c;
    return b;
}
