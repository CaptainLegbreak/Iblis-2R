struct Owner_140D26C60;
// Counts the slots that a set of entries needs: walks the owner's tree of entries and adds up what each one still lacks.
struct Registry_140D26C60;
bool sub_000000014013F370(Registry_140D26C60* pTarget, int nId, Owner_140D26C60* p2);   // 0x000000014013F370
struct Format_140D26C60
{
    char n00;                               // 0x00
    char unk0x01[9];
    unsigned char b0A;                      // 0x0A
};
struct Source_140D26C60
{
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual unsigned long long GetCount();
    void* p08;                              // 0x08
    Format_140D26C60* pFormat;              // 0x10
};
struct D2Local_140CD4D00;
bool sub_0000000140CD4D00(D2Local_140CD4D00* pThis);   // 0x0000000140CD4D00
struct Part_140D26C60
{
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void v60();
    virtual int GetId();
    char unk0x08[0x20];
    char nKind;                             // 0x28
    char unk0x29[0x2F];
};
struct Node_140D26C60
{
    Node_140D26C60* pParent;                // 0x00
    Node_140D26C60* pLeft;                  // 0x08
    Node_140D26C60* pRight;                 // 0x10
    char unk0x18[0x10];
    Source_140D26C60 tSource;               // 0x28
    char unk0x40[0x10];
    unsigned char nKind;                    // 0x50
    char unk0x51[0xF];
    Registry_140D26C60* pRegistry;          // 0x60
    char unk0x68[8];
    Part_140D26C60* pParts;                 // 0x70
    unsigned long long nParts;              // 0x78
    char unk0x80[8];
    unsigned short nUsed;                   // 0x88
};
struct Registry_140D26C60
{
    char unk0x00[0xA8];
    unsigned short nChannels;               // 0xA8
};
struct Owner_140D26C60
{
    char unk0x00[0x28];
    bool bActive;                           // 0x28
    char unk0x29[0x1F];
    Node_140D26C60 tHeader;                 // 0x48
};
static __forceinline Node_140D26C60* Next(Node_140D26C60* pNode)
{
    if (pNode->pRight)
    {
        pNode = pNode->pRight;
        while (pNode->pLeft)
            pNode = pNode->pLeft;
        return pNode;
    }
    Node_140D26C60* pUp = pNode->pParent;
    while (pNode == pUp->pRight)
    {
        pNode = pUp;
        pUp = pUp->pParent;
    }
    if (pNode->pRight != pUp)
        pNode = pUp;
    return pNode;
}

struct Iterator_140D26C60
{
    Node_140D26C60* p;

    __forceinline explicit Iterator_140D26C60(Node_140D26C60* p_) : p(p_) {}
    __forceinline bool operator!=(const Iterator_140D26C60& t) const { return p != t.p; }
    __forceinline Iterator_140D26C60& operator++() 
    {
        Node_140D26C60* pNode = p;
        if (p->pRight)
        {
            p = p->pRight;
            while (p->pLeft)
                p = p->pLeft;
        }
        else
        {
            Node_140D26C60* pUp = pNode->pParent;
            while (pNode == pUp->pRight)
            {
                pNode = pUp;
                pUp = pUp->pParent;
            }
            p = pNode;
            if (pNode->pRight != pUp)
                p = pUp;
        }
        return *this;
    }
};

// 0x0000000140D26C60
unsigned short sub_0000000140D26C60(Owner_140D26C60* pOwner)
{
    unsigned short nTotal = 0;
    if (!pOwner->bActive)
        return nTotal;
    const Iterator_140D26C60 tEnd(&pOwner->tHeader);
    for (Iterator_140D26C60 tAt(pOwner->tHeader.pLeft); tAt != tEnd; ++tAt)
    {
        Node_140D26C60* const pNode = tAt.p;
        unsigned short nNeeded = 0;
        const unsigned short nChannels = pNode->pRegistry->nChannels;
        if (pNode->nKind == 1)
        {
            if (!pNode->tSource.pFormat || pNode->tSource.pFormat->n00 != 0x1A)
            {
                nNeeded = (unsigned short)(pNode->tSource.GetCount() - pNode->nUsed);
                if (pNode->pRegistry && pNode->tSource.pFormat && pNode->tSource.pFormat->b0A && (unsigned short)(nChannels - 1) <= 1)
                    nNeeded = (unsigned short)(nNeeded * nChannels / 3);
            }
        }
        else if (pNode->nKind != 0)
        {
            for (Part_140D26C60* pPart = pNode->pParts, *pEnd = pNode->pParts + pNode->nParts; pPart != pEnd; ++pPart)
            {
                if (pPart->nKind == 1 && sub_0000000140CD4D00((D2Local_140CD4D00*)&pNode->tSource) && nChannels != 0)
                {
                    Registry_140D26C60* const pRegistry = pNode->pRegistry;
                    if (!sub_000000014013F370(pRegistry, pPart->GetId(), pOwner))
                        continue;
                }
                ++nNeeded;
            }
        }
        nTotal += nNeeded;
    }
    return nTotal;
}
