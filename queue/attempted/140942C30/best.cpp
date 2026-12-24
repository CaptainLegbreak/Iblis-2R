union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
extern const char g_00000001416740E8[];   // 0x00000001416740E8
extern void* g_0000000141674088[];   // 0x0000000141674088

struct Handler_140942C30
{
    virtual void Destroy(int nFlags);
    virtual void Invoke(void** ppArg);
};

// A callable kept inline or, with the tag bit set, on the heap.
struct Function_140942C30
{
    unsigned long long aWords[2];

    Handler_140942C30* Get()
    {
        return (*reinterpret_cast<const unsigned char*>(aWords) & 1) ? reinterpret_cast<Handler_140942C30*>(aWords[0] & ~1ULL) : reinterpret_cast<Handler_140942C30*>(this);
    }
    void Clear()
    {
        Handler_140942C30* p = Get();
        if (p)
        {
            p->Destroy(0);
            sub_000000014005EF70(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};

struct RBNode_1407AFBB0
{
    RBNode_1407AFBB0* pParent;      // 0x00
    RBNode_1407AFBB0* pLeft;        // 0x08
    RBNode_1407AFBB0* pRight;       // 0x10
    char nColor;                    // 0x18 (0 red, 1 black)
};
inline RBNode_1407AFBB0* Next_140942C30(RBNode_1407AFBB0* pNode)
{
    if (pNode->pRight)
    {
        pNode = pNode->pRight;
        while (pNode->pLeft)
            pNode = pNode->pLeft;
    }
    else
    {
        RBNode_1407AFBB0* pParent = pNode->pParent;
        while (pNode == pParent->pRight)
        {
            pNode = pParent;
            pParent = pParent->pParent;
        }
        if (pNode->pRight != pParent)
            pNode = pParent;
    }
    return pNode;
}

struct Item_140942C30
{
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual unsigned char IsReady();        // +0x18
    void* pValue;                           // 0x08
};
struct ItemNode_140942C30 : RBNode_1407AFBB0
{
    Item_140942C30* pItem;                  // 0x20
};
struct Registry_140942C30
{
    char pad000[0x130];
    RBNode_1407AFBB0 tHead;                 // 0x130
};
extern Registry_140942C30* g_0000000141D64398;   // 0x0000000141D64398

struct Object_140942C30
{
    const void* pVtbl;                      // 0x00
    void* aSlots[13];                       // 0x08

    Object_140942C30* sub_0000000140942C30();
};

// 0x0000000140942C30
Object_140942C30* Object_140942C30::sub_0000000140942C30()
{
    for (int i = 0; i < 13; i++)
        aSlots[i] = nullptr;
    pVtbl = g_00000001416740E8;
    Function_140942C30 tVisit;
    tVisit.aWords[0] = (unsigned long long)g_0000000141674088;
    tVisit.aWords[1] = (unsigned long long)this;
    RBNode_1407AFBB0* pHead = &g_0000000141D64398->tHead;
    for (RBNode_1407AFBB0* pNode = pHead->pLeft; pNode != pHead; pNode = Next_140942C30(pNode))
    {
        Item_140942C30* pItem = static_cast<ItemNode_140942C30*>(pNode)->pItem;
        if (pItem->IsReady() == 1)
        {
            void* pValue = pItem->pValue;
            tVisit.Get()->Invoke(&pValue);
        }
    }
    tVisit.Clear();
    return this;
}
