extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

class RefCount_000000014145B370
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

struct Node_14145B000;
struct Tree_000000014145B370;

void sub_000000014145B000(void* pTree,Node_14145B000* pNode);   // 0x000000014145B000

struct Tree_000000014145B370
{
    Node_14145B000* pRoot;           // 0x00

    ~Tree_000000014145B370()
    {
        sub_000000014145B000((void*)this, pRoot);
    }
};

struct SharedPtr_000000014145B370
{
    void* pObject;                          // 0x00
    RefCount_000000014145B370* pRefCount;   // 0x08

    ~SharedPtr_000000014145B370()
    {
        if (pRefCount)
            pRefCount->Decref();
    }
};

struct Container_000000014145B370
{
    Tree_000000014145B370 tTree;            // 0x00
    char aPadding08[0x28 - 0x08];           // 0x08
    SharedPtr_000000014145B370 tShared;     // 0x28
};

struct Object_000000014145B370
{
    char aPadding[0x10];                    // 0x00
    Container_000000014145B370 tContainer;  // 0x10

    ~Object_000000014145B370();
};

// 0x000000014145B370
// Destructor: the member at 0x10 drops its shared reference (0x38), then tears down its tree.
Object_000000014145B370::~Object_000000014145B370()
{
}
