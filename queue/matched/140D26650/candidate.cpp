struct sub_0000000140D26650_Data
{
    char aUnk00[0xE8];
    int nOrder;                             // 0xE8
    char aUnkEC[0x12E - 0xEC];
    short nPriority;                        // 0x12E
};

class sub_0000000140D26650_Item
{
public:
    virtual void vfunc0(); virtual void vfunc1(); virtual void vfunc2(); virtual void vfunc3();
    virtual void vfunc4(); virtual void vfunc5(); virtual void vfunc6(); virtual void vfunc7();
    virtual void vfunc8(); virtual void vfunc9();
    virtual sub_0000000140D26650_Data* GetData();   // +0x50
};

struct sub_0000000140D26650_Less
{
    bool operator()(sub_0000000140D26650_Item* pLeft, sub_0000000140D26650_Item* pRight);
};

// 0x0000000140D26650
bool sub_0000000140D26650_Less::operator()(sub_0000000140D26650_Item* pLeft, sub_0000000140D26650_Item* pRight)
{
    sub_0000000140D26650_Data* pLeftData = pLeft->GetData();
    sub_0000000140D26650_Data* pRightData = pRight->GetData();
    if (pLeftData->nPriority != pRightData->nPriority)
        return pLeftData->nPriority < pRightData->nPriority;
    return pLeftData->nOrder < pRightData->nOrder;
}
