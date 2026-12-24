// 0x0000000141472E90  under the owner's lock, finds the entry for a key in its tree, takes the value out of
// the entry's object, removes the entry and returns the value; returns "none" when the key is absent.

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Key_141472E90;
struct Less_141472E90 {};

struct Source_141472E90
{
    virtual void vf00() = 0;
    virtual void vf08() = 0;
    virtual void Take(void** ppOut) = 0;   // 0x10
};

struct Node_141472E90
{
    void* p00;                          // 0x00
    Node_141472E90* pLeft;              // 0x08
    Node_141472E90* pRight;             // 0x10
    void* p18;                          // 0x18
    char key[0x70 - 0x20];              // 0x20
    Source_141472E90* pSource;          // 0x70
};

struct Tree_141472E90
{
    Node_141472E90* pRoot;              // 0x00
};

struct Owner_141472E90
{
    char unk0x00[0x60];
    Tree_141472E90 tree;                // 0x60
    char unk0x68[0x88 - 0x68];
    _RTL_SRWLOCK lock;                  // 0x88
};

struct Result_141472E90
{
    void* pValue;                       // 0x00
    bool bHas;                          // 0x08
};

bool sub_0000000141473790(Less_141472E90 less, const void* pLeft, const void* pRight);   // 0x0000000141473790
void sub_00000001414735C0(Tree_141472E90* pTree, Node_141472E90* pNode);   // 0x00000001414735C0

// 0x0000000141472E90
Result_141472E90* sub_0000000141472E90(Owner_141472E90* pThis, Result_141472E90* pResult, const void* pKey)
{
    AcquireSRWLockExclusive(&pThis->lock);
    Tree_141472E90* pTree = &pThis->tree;
    Node_141472E90* pEnd = (Node_141472E90*)pTree;
    Node_141472E90* pFound = pEnd;
    Less_141472E90 less;
    for (Node_141472E90* pNode = pTree->pRoot; pNode; )
    {
        if (!sub_0000000141473790(less, pNode->key, pKey))
        {
            pFound = pNode;
            pNode = pNode->pLeft;
        }
        else
            pNode = pNode->pRight;
    }
    if (pFound != pEnd && !sub_0000000141473790(less, pKey, pFound->key))
    {
        void* pValue;
        pFound->pSource->Take(&pValue);
        sub_00000001414735C0(pTree, pFound);
        pResult->bHas = true;
        pResult->pValue = pValue;
    }
    else
        pResult->bHas = false;
    ReleaseSRWLockExclusive(&pThis->lock);
    return pResult;
}
