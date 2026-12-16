template <typename T>
inline T Min(T a, T b)
{
    return b < a ? b : a;
}

template <typename T>
inline T Max(T a, T b)
{
    return a < b ? b : a;
}

struct Child
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual int Set(float fA, float fB, float fC, int nCount);
};

struct Node_0000000140DB1410
{
    char unk0x00[0x64];
    float fB;                   // 0x64
    float fA;                   // 0x68
    float fC;                   // 0x6C
    int nCount;                 // 0x70
    char unk0x74[0xE8 - 0x74];
    int nChildren;              // 0xE8
    Child* pChildren[1];        // 0xF0
};

// 0x0000000140DB1410
int sub_0000000140DB1410(Node_0000000140DB1410* pNode, float fA, float fB, float fC, int nCount)
{
    pNode->fA = fA;
    pNode->nCount = Min(nCount >= 0 ? nCount : 0, 0x100);
    pNode->fC = Min(Max(fC, -1.0f), 1.0f);
    pNode->fB = Max(Min(fB, 1.0f), 0.0f);
    for (int i = 0; i < pNode->nChildren; ++i)
        pNode->pChildren[i]->Set(fA, fB, fC, nCount);
    return 0;
}
