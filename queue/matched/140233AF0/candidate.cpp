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

struct UI
{
    char unk0x00[0xB8];
    bool pending;                           // 0xB8
};
extern UI* g_0000000141EF6910;              // 0x0000000141EF6910

struct Widget;
void sub_00000001406678E0(Widget* panel, void* event);   // 0x00000001406678E0

struct Message_140233AF0
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nAction;             // 0x08
};

struct Panel_140233AF0;
void sub_0000000140233FE0(Panel_140233AF0* pThis, Message_140233AF0* pMessage);   // 0x0000000140233FE0
void sub_0000000140234620(Panel_140233AF0* pThis);   // 0x0000000140234620
bool sub_0000000140192D10();   // 0x0000000140192D10
void sub_00000001401933A0();   // 0x00000001401933A0

// While the setting 0x58A6C9ACC4942E9C is on: one target's messages go to 0x140233FE0; for another, one action runs
// 0x140192D10 (falling back to 0x1401933A0) and a second runs 0x140234620, either one leaving the UI with something
// pending; any other target goes to the base handler.
// 0x0000000140233AF0
void sub_0000000140233AF0(Panel_140233AF0* pThis, Message_140233AF0* pMessage)
{
    if (!sub_00000001400A3BB0((const Map_1400A3BB0*)g_0000000141EF6918, 0x58A6C9ACC4942E9Cull))
        return;
    switch (pMessage->nTarget)
    {
    case 0x4AE067C6248B6042ull:
        sub_0000000140233FE0(pThis, pMessage);
        return;
    case 0x6A0DBD356960D630ull:
        switch (pMessage->nAction)
        {
        case 0x5E8250FB85D64C23ull:
            if (!sub_0000000140192D10())
                sub_00000001401933A0();
            break;
        case 0xB85774DC5D18FF0Full:
            sub_0000000140234620(pThis);
            break;
        default:
            return;
        }
        if (g_0000000141EF6910)
            g_0000000141EF6910->pending = true;
        return;
    default:
        sub_00000001406678E0((Widget*)pThis, pMessage);
        return;
    }
}
