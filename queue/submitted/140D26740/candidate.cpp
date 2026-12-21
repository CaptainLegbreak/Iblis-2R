struct Data_140D26740
{
    char unk0x000[0x84];
    unsigned int nGroup;                    // 0x084
    char unk0x088[0x12E - 0x088];
    unsigned short nType;                   // 0x12E
};

class Item_140D26740
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual Data_140D26740* GetData();
    virtual void Slot11();
    virtual void Slot12();
    virtual int GetOrder();

    char unk0x08[0x50 - 0x08];
    unsigned char nRank;                    // 0x50
};

struct Mode_140D26740
{
    unsigned char nKind;                    // 0x00
};

class Sorter_140D26740
{
public:
    bool Less(Item_140D26740* pLeft, Item_140D26740* pRight);

    char unk0x00[0x10];
    Mode_140D26740* pMode;                  // 0x10
};

// Sort predicate: in mode 0x1A an entry of type 0x26 goes last; otherwise by rank, then group, then order.
// 0x0000000140D26740
bool Sorter_140D26740::Less(Item_140D26740* pLeft, Item_140D26740* pRight)
{
    Data_140D26740* pLeftData = pLeft->GetData();
    Data_140D26740* pRightData = pRight->GetData();
    if (pMode && pMode->nKind == 0x1A)
    {
        unsigned short nLeftType = pLeftData->nType;
        unsigned short nRightType = pRightData->nType;
        if (nLeftType != nRightType && (nLeftType == 0x26 || nRightType == 0x26))
            return nLeftType != 0x26;
    }
    if (pLeft->nRank == pRight->nRank)
    {
        if (pLeftData->nGroup == pRightData->nGroup)
            return pLeft->GetOrder() < pRight->GetOrder();
        return pLeftData->nGroup < pRightData->nGroup;
    }
    return pLeft->nRank < pRight->nRank;
}
