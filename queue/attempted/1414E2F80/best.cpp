extern "C" long _InterlockedDecrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedDecrement)
struct RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(RTL_SRWLOCK*);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(RTL_SRWLOCK*);

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Object_14133F6A0;
void sub_000000014133F6A0(Object_14133F6A0* pThis);   // 0x000000014133F6A0

class RefCount_1414E2F80
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C

    void Decrement()
    {
        if (_InterlockedDecrement(&nUses) == 0)
        {
            Destroy();
            if (_InterlockedDecrement(&nWeaks) == 0)
                DeleteThis();
        }
    }
};

struct SharedPtr_1414E2F80
{
    void* pObject;
    RefCount_1414E2F80* pRefCount;
    ~SharedPtr_1414E2F80()
    {
        if (pRefCount)
            pRefCount->Decrement();
    }
};

struct Key_1414E2F80
{
    char aData[0x80];
    ~Key_1414E2F80() { sub_000000014133F6A0((Object_14133F6A0*)this); }
};

struct KeyedNode_1414E2F80
{
    KeyedNode_1414E2F80* pNext;             // 0x00
    Key_1414E2F80 tKey;                     // 0x08
    SharedPtr_1414E2F80 tValue;             // 0x88
};

struct SharedNode_1414E2F80
{
    SharedNode_1414E2F80* pNext;            // 0x00
    SharedPtr_1414E2F80 tValue;             // 0x08
};

template <class Node> struct Map_1414E2F80
{
    unsigned long long nBucketCount;        // 0x00
    Node** ppBuckets;                       // 0x08
    unsigned long long nSize;               // 0x10
    char unk18[8];

    __forceinline void Clear()
    {
        if (ppBuckets)
        {
            for (unsigned long long i = 0; i < nBucketCount; ++i)
            {
                Node* pNode = ppBuckets[i];
                while (pNode)
                {
                    Node* pNext = pNode->pNext;
                    pNode->~Node();
                    sub_0000000140BB4BD0()->Free(pNode);
                    pNode = pNext;
                }
                ppBuckets[i] = nullptr;
            }
        }
        nSize = 0;
    }
};

struct Guard_1414E2F80
{
    RTL_SRWLOCK* pLock;
    Guard_1414E2F80(RTL_SRWLOCK* p) : pLock(p) { AcquireSRWLockExclusive(pLock); }
    ~Guard_1414E2F80() { ReleaseSRWLockExclusive(pLock); }
};

struct Object_1414E2F80
{
    char unk00[0x68];
    RTL_SRWLOCK tLock;                                  // 0x68
    Map_1414E2F80<KeyedNode_1414E2F80> tKeyed;          // 0x70
    Map_1414E2F80<SharedNode_1414E2F80> tShared;        // 0x90

    void sub_00000001414E2F80();
};

// 0x00000001414E2F80
void Object_1414E2F80::sub_00000001414E2F80()
{
    Guard_1414E2F80 tGuard(&tLock);
    tKeyed.Clear();
    tShared.Clear();
}
