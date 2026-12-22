union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
extern const char g_00000001417612E0[];   // 0x00000001417612E0
extern void* g_0000000141761400[];   // 0x0000000141761400

struct Handler_1409B5880
{
    virtual void Destroy(int nFlags);
    virtual void Invoke(void** ppArg);
};

// A callable kept inline or, with the tag bit set, on the heap.
struct Function_1409B5880
{
    unsigned long long aWords[2];

    Handler_1409B5880* Get()
    {
        return (*reinterpret_cast<const unsigned char*>(aWords) & 1) ? reinterpret_cast<Handler_1409B5880*>(aWords[0] & ~1ULL) : reinterpret_cast<Handler_1409B5880*>(this);
    }
    void Clear()
    {
        Handler_1409B5880* p = Get();
        if (p)
        {
            p->Destroy(0);
            sub_000000014005F1C0(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};

struct RBNode_140820CD0
{
    RBNode_140820CD0* pParent;      // 0x00
    RBNode_140820CD0* pLeft;        // 0x08
    RBNode_140820CD0* pRight;       // 0x10
    char nColor;                    // 0x18 (0 red, 1 black)
};
inline RBNode_140820CD0* Next_1409B5880(RBNode_140820CD0* pNode)
{
    if (pNode->pRight)
    {
        pNode = pNode->pRight;
        while (pNode->pLeft)
            pNode = pNode->pLeft;
    }
    else
    {
        RBNode_140820CD0* pParent = pNode->pParent;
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

struct Item_1409B5880
{
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual unsigned char IsReady();        // +0x18
    void* pValue;                           // 0x08
};
struct ItemNode_1409B5880 : RBNode_140820CD0
{
    Item_1409B5880* pItem;                  // 0x20
};
struct Registry_1409B5880
{
    char pad000[0x130];
    RBNode_140820CD0 tHead;                 // 0x130
};
extern Registry_1409B5880* g_0000000141E53618;   // 0x0000000141E53618

struct Object_1409B5880
{
    const void* pVtbl;                      // 0x00
    void* aSlots[13];                       // 0x08

    Object_1409B5880* sub_00000001409B5880();
};

// 0x00000001409B5880
Object_1409B5880* Object_1409B5880::sub_00000001409B5880()
{
    for (int i = 0; i < 13; i++)
        aSlots[i] = nullptr;
    pVtbl = g_00000001417612E0;
    Function_1409B5880 tVisit;
    tVisit.aWords[0] = (unsigned long long)g_0000000141761400;
    tVisit.aWords[1] = (unsigned long long)this;
    RBNode_140820CD0* pHead = &g_0000000141E53618->tHead;
    for (RBNode_140820CD0* pNode = pHead->pLeft; pNode != pHead; pNode = Next_1409B5880(pNode))
    {
        Item_1409B5880* pItem = static_cast<ItemNode_1409B5880*>(pNode)->pItem;
        if (pItem->IsReady() == 1)
        {
            void* pValue = pItem->pValue;
            tVisit.Get()->Invoke(&pValue);
        }
    }
    tVisit.Clear();
    return this;
}
