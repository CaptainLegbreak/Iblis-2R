// 0x00000001415014D0  under the owner's lock, finds the entry for a key in its tree, takes the value out of
// the entry's object, removes the entry and returns the value; returns "none" when the key is absent.

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Key_1415014D0;
struct Less_1415014D0 {};

struct Source_1415014D0
{
    virtual void vf00() = 0;
    virtual void vf08() = 0;
    virtual void Take(void** ppOut) = 0;   // 0x10
};

struct Node_1415014D0
{
    void* p00;                          // 0x00
    Node_1415014D0* pLeft;              // 0x08
    Node_1415014D0* pRight;             // 0x10
    void* p18;                          // 0x18
    char key[0x70 - 0x20];              // 0x20
    Source_1415014D0* pSource;          // 0x70
};

struct Tree_1415014D0
{
    Node_1415014D0* pRoot;              // 0x00
};

struct Owner_1415014D0
{
    char unk0x00[0x60];
    Tree_1415014D0 tree;                // 0x60
    char unk0x68[0x88 - 0x68];
    _RTL_SRWLOCK lock;                  // 0x88
};

struct Result_1415014D0
{
    void* pValue;                       // 0x00
    bool bHas;                          // 0x08
};

bool sub_0000000141501DD0(Less_1415014D0 less, const void* pLeft, const void* pRight);   // 0x0000000141501DD0
void sub_0000000141501C00(Tree_1415014D0* pTree, Node_1415014D0* pNode);   // 0x0000000141501C00

// 0x00000001415014D0
Result_1415014D0* sub_00000001415014D0(Owner_1415014D0* pThis, Result_1415014D0* pResult, const void* pKey)
{
    AcquireSRWLockExclusive(&pThis->lock);
    Tree_1415014D0* pTree = &pThis->tree;
    Node_1415014D0* pEnd = (Node_1415014D0*)pTree;
    Node_1415014D0* pFound = pEnd;
    Less_1415014D0 less;
    for (Node_1415014D0* pNode = pTree->pRoot; pNode; )
    {
        if (!sub_0000000141501DD0(less, pNode->key, pKey))
        {
            pFound = pNode;
            pNode = pNode->pLeft;
        }
        else
            pNode = pNode->pRight;
    }
    if (pFound != pEnd && !sub_0000000141501DD0(less, pKey, pFound->key))
    {
        void* pValue;
        pFound->pSource->Take(&pValue);
        sub_0000000141501C00(pTree, pFound);
        pResult->bHas = true;
        pResult->pValue = pValue;
    }
    else
        pResult->bHas = false;
    ReleaseSRWLockExclusive(&pThis->lock);
    return pResult;
}
