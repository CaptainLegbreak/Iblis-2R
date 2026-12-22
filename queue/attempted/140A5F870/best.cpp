
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

typedef unsigned long long Size;
struct CharVector_140A60160
{
    char* pData;                            // 0x00
    Size nSize;                             // 0x08
    Size nCapacity;                         // 0x10, the top bit is set when the storage isn't the vector's own

    CharVector_140A60160() : pData(nullptr), nSize(0), nCapacity(0) {}
    ~CharVector_140A60160()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};
CharVector_140A60160* sub_0000000140A60160(CharVector_140A60160* pThis, const CharVector_140A60160* pOther);   // 0x0000000140A60160

inline int Compare(const unsigned char* a, const unsigned char* b)
{
    int c1 = *a++;
    int c2 = *b++;
    while (c1)
    {
        if (c1 != c2)
            break;
        c1 = *a++;
        c2 = *b++;
    }
    return c1 - c2;
}

struct Node_140A5F870
{
    void* p00;
    Node_140A5F870* pLeft;                  // 0x08
    Node_140A5F870* pRight;                 // 0x10
    void* p18;
    char szName[0x80];                      // 0x20
    CharVector_140A60160 tData;             // 0xA0
};

struct Store_140A5F870
{
    char pad000[0x118];
    Node_140A5F870* pRoot;                  // 0x118, the tree's head is here too
};

struct Context_140A5F870
{
    char pad00[0x40];
    Store_140A5F870* pStore;                // 0x40
};

// Looks the named entry up and, when it exists, hands a copy of its data to the callback.
// 0x0000000140A5F870
void sub_0000000140A5F870(const char* szName, void (*pfnUse)(char* pData, int nSize), Context_140A5F870* pContext)
{
    Node_140A5F870* pHead = reinterpret_cast<Node_140A5F870*>(&pContext->pStore->pRoot);
    CharVector_140A60160 tCopy;
    Node_140A5F870* pFound = pHead;
    for (Node_140A5F870* pNode = pHead->p00 ? static_cast<Node_140A5F870*>(pHead->p00) : nullptr; pNode;)
    {
        if (Compare((const unsigned char*)pNode->szName, (const unsigned char*)szName) < 0)
            pNode = pNode->pRight;
        else
        {
            pFound = pNode;
            pNode = pNode->pLeft;
        }
    }
    if (pFound != pHead && !(Compare((const unsigned char*)szName, (const unsigned char*)pFound->szName) < 0))
    {
        sub_0000000140A60160(&tCopy, &pFound->tData);
        pfnUse(tCopy.pData, (int)tCopy.nSize);
    }
}
