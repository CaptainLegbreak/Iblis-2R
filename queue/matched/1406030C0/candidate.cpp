// Picks the middle one of three keys, ordered by kind and then by the value the map holds for the key.
struct BlzIntHashTable;
int* sub_00000001403D3EC0(BlzIntHashTable* self, const int* key);   // 0x00000001403D3EC0

struct Key_1406030C0
{
    int nFirst;                             // 0x00
    int nSecond;                            // 0x04
    int nKind;                              // 0x08
};
struct Context_1406030C0
{
    char unk0x00[0x2A0];
    char tOrder[0x20];                      // 0x2A0
};
struct Less_1406030C0
{
    Context_1406030C0* pContext;

    __forceinline bool operator()(const Key_1406030C0& a, const Key_1406030C0& b) const
    {
        if (a.nKind != b.nKind)
            return a.nKind < b.nKind;
        if (a.nKind == 1)
            return *sub_00000001403D3EC0((BlzIntHashTable*)pContext->tOrder, &a.nFirst) < *sub_00000001403D3EC0((BlzIntHashTable*)pContext->tOrder, &b.nFirst);
        return *sub_00000001403D3EC0((BlzIntHashTable*)pContext->tOrder, &a.nSecond) < *sub_00000001403D3EC0((BlzIntHashTable*)pContext->tOrder, &b.nSecond);
    }
};

// 0x00000001406030C0
const Key_1406030C0& sub_00000001406030C0(const Key_1406030C0& a, const Key_1406030C0& b, const Key_1406030C0& c, Less_1406030C0 tLess)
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
