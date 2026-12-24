struct Key_1410A16F0
{
    char unk0x00[0x18];
    int nId; // 0x18
};

struct Ref_1410A16F0
{
    char unk0x00[0x18];
    Key_1410A16F0* pKey; // 0x18
    static Ref_1410A16F0* default_instance_;   // 0x0000000141D207E0

    const Key_1410A16F0& key() const
    {
        return pKey ? *pKey : *default_instance_->pKey;
    }
};

struct Link_1410A16F0
{
    char unk0x00[0x20];
    Ref_1410A16F0* pFrom; // 0x20
    Ref_1410A16F0* pTo;   // 0x28
    char unk0x30[0x08];
    static Link_1410A16F0* default_instance_;  // 0x0000000141D20778

    const Ref_1410A16F0& from() const
    {
        return pFrom ? *pFrom : *default_instance_->pFrom;
    }
    const Ref_1410A16F0& to() const
    {
        return pTo ? *pTo : *default_instance_->pTo;
    }
};

struct Graph_1410A16F0
{
    char unk0x00[0xF8];
    Link_1410A16F0* pLinks;    // 0xF8
    unsigned long long nLinks; // 0x100
};

// Finds the link from pFrom's id to pTo's id; returns the end of the links when there is none.
// 0x00000001410A16F0
Link_1410A16F0* sub_00000001410A16F0(Graph_1410A16F0* pGraph, const Key_1410A16F0* pFrom, const Key_1410A16F0* pTo)
{
    Graph_1410A16F0* k_pGraph = pGraph;
    Link_1410A16F0*& pLink = *(Link_1410A16F0**)&pGraph; pLink = k_pGraph->pLinks;
    Link_1410A16F0* pEnd = pLink + k_pGraph->nLinks;
    for (; pLink != pEnd; ++pLink)
    {
        if (pLink->from().key().nId == pFrom->nId && pLink->to().key().nId == pTo->nId)
            break;
    }
    return pLink;
}
