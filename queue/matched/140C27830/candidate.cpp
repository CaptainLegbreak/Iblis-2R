extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

class RefCount_0000000140C27830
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

struct Node_0000000140C27830;
struct Tree_0000000140C27830;

void sub_0000000140C278A0(Tree_0000000140C27830* pTree);   // 0x0000000140C278A0
// iblis: differs called on the tree here; it only reads its first argument

struct Tree_0000000140C27830
{
    Node_0000000140C27830* pRoot;           // 0x00

    ~Tree_0000000140C27830()
    {
        sub_0000000140C278A0(this);
    }
};

struct SharedPtr_0000000140C27830
{
    void* pObject;                          // 0x00
    RefCount_0000000140C27830* pRefCount;   // 0x08

    ~SharedPtr_0000000140C27830()
    {
        if (pRefCount)
            pRefCount->Decref();
    }
};

struct Container_0000000140C27830
{
    Tree_0000000140C27830 tTree;            // 0x00
    char aPadding08[0x58 - 0x08];           // 0x08
    SharedPtr_0000000140C27830 tShared;     // 0x58
};

struct Object_0000000140C27830
{
    char aPadding[0x10];                    // 0x00
    Container_0000000140C27830 tContainer;  // 0x10

    ~Object_0000000140C27830();
};

// 0x0000000140C27830
// Destructor: the member at 0x10 drops its shared reference (0x70), then tears down its tree.
Object_0000000140C27830::~Object_0000000140C27830()
{
}
