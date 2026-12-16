extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

class RefCount_00000001414E99A0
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

struct Node_00000001414E99A0;
struct Tree_00000001414E99A0;

void sub_00000001414E9630(Tree_00000001414E99A0* pTree, Node_00000001414E99A0* pRoot);   // 0x00000001414E9630

struct Tree_00000001414E99A0
{
    Node_00000001414E99A0* pRoot;           // 0x00

    ~Tree_00000001414E99A0()
    {
        sub_00000001414E9630(this, pRoot);
    }
};

struct SharedPtr_00000001414E99A0
{
    void* pObject;                          // 0x00
    RefCount_00000001414E99A0* pRefCount;   // 0x08

    ~SharedPtr_00000001414E99A0()
    {
        if (pRefCount)
            pRefCount->Decref();
    }
};

struct Container_00000001414E99A0
{
    Tree_00000001414E99A0 tTree;            // 0x00
    char aPadding08[0x28 - 0x08];           // 0x08
    SharedPtr_00000001414E99A0 tShared;     // 0x28
};

struct Object_00000001414E99A0
{
    char aPadding[0x10];                    // 0x00
    Container_00000001414E99A0 tContainer;  // 0x10

    ~Object_00000001414E99A0();
};

// 0x00000001414E99A0
// Destructor: the member at 0x10 drops its shared reference (0x38), then tears down its tree.
Object_00000001414E99A0::~Object_00000001414E99A0()
{
}
