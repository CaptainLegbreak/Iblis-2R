struct Flag_1400A3BB0
{
    char unk0x00[0x10];
    unsigned char* pValue;                      // 0x10
};

struct Node_1400A3BB0
{
    Node_1400A3BB0* pNext;                      // 0x00
    unsigned long long nKey;                    // 0x08
    Flag_1400A3BB0* pEntry;                     // 0x10
};

struct Map_1400A3BB0
{
    unsigned long long nBuckets;                // 0x00
    Node_1400A3BB0** pBuckets;                  // 0x08

    static unsigned long long Hash(unsigned long long k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return k;
    }

    Node_1400A3BB0* Find(unsigned long long nKey) const
    {
        if (!pBuckets)
            return 0;
        Node_1400A3BB0** ppSlot = &pBuckets[Hash(nKey) & (nBuckets - 1)];
        for (Node_1400A3BB0* pNode = *ppSlot; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
            ppSlot = &pNode->pNext;
        return *ppSlot;
    }
};

// Looks the key up in the hash map and returns the byte its entry points at, or 0 when absent.
// 0x00000001400A3BB0
#define D2_NOINLINE __declspec(noinline)
// non-original: retain the real leaf call to reproduce its observed register-preservation contract.
static D2_NOINLINE unsigned char sub_00000001400A3BB0(const Map_1400A3BB0* pMap, unsigned long long nKey)
{
    Node_1400A3BB0* pNode = pMap->Find(nKey);
    if (!pNode)
        return 0;
    return *pNode->pEntry->pValue;
}

extern void* g_0000000141EF6918; // 0x0000000141EF6918
void sub_00000001400F8DE0(void*,unsigned long long,bool*); // 0x00000001400F8DE0
void sub_000000014010F530(int,void*,void*,void*,bool); // 0x000000014010F530
void sub_0000000140195360(int); // 0x0000000140195360
// 0x00000001401933A0
void sub_00000001401933A0(){{bool first;bool second;second=false;first=false;const unsigned long long key1=0x09B5174D9DE80534ULL,key2=0x26DE2837DF8BADC2ULL;if(sub_00000001400A3BB0(static_cast<const Map_1400A3BB0*>(g_0000000141EF6918),key1)||sub_00000001400A3BB0(static_cast<const Map_1400A3BB0*>(g_0000000141EF6918),key2))sub_000000014010F530(3,nullptr,nullptr,nullptr,false);sub_00000001400F8DE0(g_0000000141EF6918,key1,&first);sub_00000001400F8DE0(g_0000000141EF6918,key2,&second);}sub_0000000140195360(0);}
