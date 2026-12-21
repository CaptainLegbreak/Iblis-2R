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
namespace
{
// The verified callee, kept in this unit so the compiler knows which registers it leaves alone, as LTCG did.
// 0x00000001400A3BB0
__declspec(noinline) unsigned char sub_00000001400A3BB0(const Map_1400A3BB0* pMap, unsigned long long nKey)
{
    Node_1400A3BB0* pNode = pMap->Find(nKey);
    if (!pNode)
        return 0;
    return *pNode->pEntry->pValue;
}
}

extern void* g_0000000141EF6918;   // 0x0000000141EF6918

struct Widget_140233A80
{
	virtual void Slot0();
	virtual void Slot1();
	virtual void Slot2();
	virtual void Refresh();
	char unk0x08[0x51 - 0x08];
	bool visible;                    // 0x51
	char unk0x52[0x58 - 0x52];
	Widget_140233A80** ppChildren;   // 0x58
	unsigned long long nChildren;    // 0x60
};


// 0x0000000140233A80
void sub_0000000140233A80(Widget_140233A80* pThis)
{
	if (sub_00000001400A3BB0((const Map_1400A3BB0*)g_0000000141EF6918, 0x58A6C9ACC4942E9Cull) && pThis->visible)
	{
		for (Widget_140233A80** ppChild = pThis->ppChildren, **ppEnd = ppChild + pThis->nChildren; ppChild != ppEnd; ++ppChild)
			if ((*ppChild)->visible)
				(*ppChild)->Refresh();
	}
}
