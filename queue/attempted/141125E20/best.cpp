struct Key_141125E20
{
    char unk0x00[0x18];
    int nId;                                    // 0x18
};

struct Ref_141125E20;
extern Ref_141125E20* g_0000000141E0F9A0;   // 0x0000000141E0F9A0

struct Ref_141125E20
{
    char unk0x00[0x18];
    Key_141125E20* pKey;                        // 0x18

    const Key_141125E20& key() const { return pKey ? *pKey : *g_0000000141E0F9A0->pKey; }
};

struct Link_141125E20;
extern Link_141125E20* g_0000000141E0F9E8;   // 0x0000000141E0F9E8

struct Link_141125E20
{
    char unk0x00[0x20];
    Ref_141125E20* pFrom;                       // 0x20
    Ref_141125E20* pTo;                         // 0x28
    char unk0x30[0x08];

    const Ref_141125E20& from() const { return pFrom ? *pFrom : *g_0000000141E0F9E8->pFrom; }
    const Ref_141125E20& to() const { return pTo ? *pTo : *g_0000000141E0F9E8->pTo; }
};

struct Graph_141125E20
{
    char unk0x00[0xF8];
    Link_141125E20* pLinks;                     // 0xF8
    unsigned long long nLinks;                  // 0x100
};

// Finds the link from pFrom's id to pTo's id; returns the end of the links when there is none.
// 0x0000000141125E20
Link_141125E20* sub_0000000141125E20(Graph_141125E20* pGraph, const Key_141125E20* pFrom, const Key_141125E20* pTo)
{
    Link_141125E20* pLink = pGraph->pLinks;
    Link_141125E20* pEnd = pLink + pGraph->nLinks;
    for (; pLink != pEnd; ++pLink)
    {
        if (pLink->from().key().nId == pFrom->nId && pLink->to().key().nId == pTo->nId)
            break;
    }
    return pLink;
}
