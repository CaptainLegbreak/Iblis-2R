struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Node_141472F60
{
    Node_141472F60* pParent;                // 0x00
};

// The tree's header: root, leftmost and rightmost nodes and a colour byte.
struct Head_141472F60
{
    Node_141472F60* pRoot;                  // 0x00
    void* pLeftmost;                        // 0x08
    void* pRightmost;                       // 0x10
    unsigned char nColor;                   // 0x18
};

template <class T> __forceinline void Swap_141472F60(T& a, T& b) { T t = a; a = b; b = t; }

// An intrusive red-black tree whose header is the tree itself, with its element count.
struct Data_141472F60
{
    Head_141472F60 tHead;                   // 0x00
    unsigned long long nSize;               // 0x20
};

struct Tree_141472F60 : Data_141472F60
{
    __forceinline Tree_141472F60()
    {
        tHead.pLeftmost = this;
        tHead.pRoot = nullptr;
        tHead.pRightmost = this;
        tHead.nColor = 0;
        nSize = 0;
    }
    ~Tree_141472F60();   // 0x0000000141472430

    __forceinline void FixHeader()
    {
        if (!nSize)
        {
            tHead.pRightmost = this;
            tHead.pLeftmost = this;
        }
        else
        {
            tHead.pRoot->pParent = (Node_141472F60*)this;
        }
    }
    __forceinline void Swap(Tree_141472F60& tOther)
    {
        Swap_141472F60(tHead, tOther.tHead);
        Swap_141472F60(nSize, tOther.nSize);
        FixHeader();
        tOther.FixHeader();
    }
};

struct Owner_141472F60
{
    char aPad0[0x60];
    Tree_141472F60 tTable;                  // 0x60
    _RTL_SRWLOCK tLock;                     // 0x88
};

// Empties the table: takes its contents out under the lock, then frees them outside it.
// 0x0000000141472F60
void sub_0000000141472F60(Owner_141472F60* pThis)
{
    Tree_141472F60 tTaken;
    AcquireSRWLockExclusive(&pThis->tLock);
    pThis->tTable.Swap(tTaken);
    ReleaseSRWLockExclusive(&pThis->tLock);
}
