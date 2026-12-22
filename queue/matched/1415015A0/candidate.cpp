struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Node_1415015A0
{
    Node_1415015A0* pParent;                // 0x00
};

// The tree's header: root, leftmost and rightmost nodes and a colour byte.
struct Head_1415015A0
{
    Node_1415015A0* pRoot;                  // 0x00
    void* pLeftmost;                        // 0x08
    void* pRightmost;                       // 0x10
    unsigned char nColor;                   // 0x18
};

template <class T> __forceinline void Swap_1415015A0(T& a, T& b) { T t = a; a = b; b = t; }

// An intrusive red-black tree whose header is the tree itself, with its element count.
struct Data_1415015A0
{
    Head_1415015A0 tHead;                   // 0x00
    unsigned long long nSize;               // 0x20
};

struct Tree_1415015A0 : Data_1415015A0
{
    __forceinline Tree_1415015A0()
    {
        tHead.pLeftmost = this;
        tHead.pRoot = nullptr;
        tHead.pRightmost = this;
        tHead.nColor = 0;
        nSize = 0;
    }
    ~Tree_1415015A0();   // 0x0000000141500A70

    __forceinline void FixHeader()
    {
        if (!nSize)
        {
            tHead.pRightmost = this;
            tHead.pLeftmost = this;
        }
        else
        {
            tHead.pRoot->pParent = (Node_1415015A0*)this;
        }
    }
    __forceinline void Swap(Tree_1415015A0& tOther)
    {
        Swap_1415015A0(tHead, tOther.tHead);
        Swap_1415015A0(nSize, tOther.nSize);
        FixHeader();
        tOther.FixHeader();
    }
};

struct Owner_1415015A0
{
    char aPad0[0x60];
    Tree_1415015A0 tTable;                  // 0x60
    _RTL_SRWLOCK tLock;                     // 0x88
};

// Empties the table: takes its contents out under the lock, then frees them outside it.
// 0x00000001415015A0
void sub_00000001415015A0(Owner_1415015A0* pThis)
{
    Tree_1415015A0 tTaken;
    AcquireSRWLockExclusive(&pThis->tLock);
    pThis->tTable.Swap(tTaken);
    ReleaseSRWLockExclusive(&pThis->tLock);
}
