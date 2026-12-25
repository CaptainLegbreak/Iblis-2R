struct Flag_1400932B0
{
    char unk0x00[0x10];
    unsigned char* pValue;                      // 0x10
};

struct Node_1400932B0
{
    Node_1400932B0* pNext;                      // 0x00
    unsigned long long nKey;                    // 0x08
    Flag_1400932B0* pEntry;                     // 0x10
};

struct Map_1400932B0
{
    unsigned long long nBuckets;                // 0x00
    Node_1400932B0** pBuckets;                  // 0x08

    static unsigned long long Hash(unsigned long long k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return k;
    }

    Node_1400932B0* Find(unsigned long long nKey) const
    {
        if (!pBuckets)
            return 0;
        Node_1400932B0** ppSlot = &pBuckets[Hash(nKey) & (nBuckets - 1)];
        for (Node_1400932B0* pNode = *ppSlot; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
            ppSlot = &pNode->pNext;
        return *ppSlot;
    }
};

// Looks the key up in the hash map and returns the byte its entry points at, or 0 when absent.
// 0x00000001400932B0
static __declspec(noinline) unsigned char sub_00000001400932B0(const Map_1400932B0* pMap, unsigned long long nKey)
{
    Node_1400932B0* pNode = pMap->Find(nKey);
    if (!pNode)
        return 0;
    return *pNode->pEntry->pValue;
}

unsigned long long sub_000000014005FAB0(const char*,unsigned long long); // 0x000000014005FAB0
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0*,const void*,unsigned long long); // 0x00000001405E7EA0
struct Message{unsigned long long target,action;void*data;bool flag;};
struct UI{void**table;};
extern UI* g_0000000141E076A8; // 0x0000000141E076A8
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
void sub_0000000140090BB0(int nPanel, bool bShow);   // 0x0000000140090BB0
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

extern char g_0000000141DDF018;   // 0x0000000141DDF018
extern char g_0000000141DDF008;   // 0x0000000141DDF008
extern void* g_0000000141E076B0;   // 0x0000000141E076B0
struct IdObjectMap_1400DD120;
void sub_00000001400DCEF0(IdObjectMap_1400DD120&, unsigned long long, const void*);   // 0x00000001400DCEF0

// Opens the UI switcher panel when a controller is in use; without one it shows the first panel unless that is held back.
// 0x000000014012A610
void sub_000000014012A610()
{
    if (g_0000000141DCF25F)
    {
        void* pOwner = g_0000000141E076B0;
        if (g_0000000141DDF018 || sub_00000001400932B0((const Map_1400932B0*)pOwner, 0x5C084B9ABBD8DF60ull))
        {
            bool bValue = true;
            sub_00000001400DCEF0(*(IdObjectMap_1400DD120*)pOwner, 0x56E7D51BC75D3895ull, &bValue);
        }
        auto action = sub_000000014005FAB0("penPanel", 0xaf64024c86022d1eull);
        auto target = sub_000000014005FAB0("anelManager", 0xaf640d4c86023fcfull);
        Message m;
        m.data = nullptr;
        m.flag = true;
        m.target = target;
        m.action = action;
        sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&m), "UISwitcher", 0xb);
        m.flag = true;
        if (g_0000000141E076A8)
        {
            using Dispatch = void (*)(UI*, Message*);
            reinterpret_cast<Dispatch>(g_0000000141E076A8->table[4])(g_0000000141E076A8, &m);
        }
        if (m.data)
        {
            using Free = void (*)(void*, void*);
            auto a = reinterpret_cast<void***>((char*)&g_0000000141998D18);
            reinterpret_cast<Free>((*a)[4])(a, m.data);
        }
    }
    else if (!g_0000000141DDF008)
        sub_0000000140090BB0(1, true);
}
