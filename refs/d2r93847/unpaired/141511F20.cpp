// 0x0000000141511F20  loot filter panel
// D2R-only (loot filter): sets the panel's mode; in mode 1 the entry of the panel's map keyed 0x24 (if any) is
// enabled (its vtable +0x38 with true). Then refreshes (0x141511700).

struct D2LootFilterControlStrc
{
    virtual void Fn00(); virtual void Fn08(); virtual void Fn10(); virtual void Fn18();
    virtual void Fn20(); virtual void Fn28(); virtual void Fn30();
    virtual void SetEnabled(bool bEnabled);            // +0x38
};

struct D2LootFilterControlNode
{
    void* pParent;                                     // +0x00
    D2LootFilterControlNode* pLeft;                    // +0x08
    D2LootFilterControlNode* pRight;                   // +0x10
    void* pReserved;                                   // +0x18
    unsigned char nKey;                                // +0x20
    D2LootFilterControlStrc tControl;                  // +0x28
};

struct D2LootFilterControlMap
{
    D2LootFilterControlNode* pRoot;                    // +0x00

    D2LootFilterControlNode* end()
    {
        return reinterpret_cast<D2LootFilterControlNode*>(&pRoot);
    }

    D2LootFilterControlNode* find(unsigned char nKey)
    {
        D2LootFilterControlNode* pResult = end();
        D2LootFilterControlNode* pNode = pRoot;
        while (pNode)
        {
            if (pNode->nKey >= nKey)
            {
                pResult = pNode;
                pNode = pNode->pLeft;
            }
            else
            {
                pNode = pNode->pRight;
            }
        }

        if (pResult == end() || nKey < pResult->nKey)
        {
            return end();
        }
        return pResult;
    }
};

struct D2LootFilterPanelStrc
{
    char _unk0x00[0x10];
    int nMode;                                         // +0x10
    char _unk0x14[0x4];
    D2LootFilterControlMap tControls;                  // +0x18

    void SetMode(int nNewMode);
};

void sub_0000000141511700(D2LootFilterPanelStrc* pPanel);   // 0x0000000141511700

// 0x0000000141511F20
void D2LootFilterPanelStrc::SetMode(int nNewMode)
{
    nMode = nNewMode;
    if (nNewMode == 1)
    {
        D2LootFilterControlNode* pNode = tControls.find(0x24);
        if (pNode != tControls.end())
        {
            pNode->tControl.SetEnabled(true);
        }
    }
    sub_0000000141511700(this);
}
