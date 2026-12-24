extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

class RefCount_0000000140BAC940
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C

    void Decref()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            long nOldWeaks = _InterlockedExchangeAdd(&nWeaks, -1);
            if (nOldWeaks - 1 == 0)
                DeleteThis();
        }
    }
};

struct Node_0000000140BAC940;
struct Tree_0000000140BAC940;

void sub_0000000140BAC9B0(Tree_0000000140BAC940* pTree);   // 0x0000000140BAC9B0
// iblis: differs called on the tree here; it only reads its first argument

struct Tree_0000000140BAC940
{
    Node_0000000140BAC940* pRoot;           // 0x00

    ~Tree_0000000140BAC940()
    {
        sub_0000000140BAC9B0(this);
    }
};

struct SharedPtr_0000000140BAC940
{
    void* pObject;                          // 0x00
    RefCount_0000000140BAC940* pRefCount;   // 0x08

    ~SharedPtr_0000000140BAC940()
    {
        if (pRefCount)
            pRefCount->Decref();
    }
};

struct Container_0000000140BAC940
{
    Tree_0000000140BAC940 tTree;            // 0x00
    char aPadding08[0x58 - 0x08];           // 0x08
    SharedPtr_0000000140BAC940 tShared;     // 0x58
};

struct Object_0000000140BAC940
{
    char aPadding[0x10];                    // 0x00
    Container_0000000140BAC940 tContainer;  // 0x10

    ~Object_0000000140BAC940();
};

// 0x0000000140BAC940
// Destructor: the member at 0x10 drops its shared reference (0x70), then tears down its tree.
Object_0000000140BAC940::~Object_0000000140BAC940()
{
}
