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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Object_1412B8BE0;
void sub_00000001412B8BE0(Object_1412B8BE0* pThis);   // 0x00000001412B8BE0

class RefCount_141454950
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

struct SharedPtr_141454950
{
    void* pObject;
    RefCount_141454950* pRefCount;
    ~SharedPtr_141454950()
    {
        if (pRefCount)
            pRefCount->Decrement();
    }
};

struct Key_141454950
{
    char aData[0x80];
    ~Key_141454950() { sub_00000001412B8BE0((Object_1412B8BE0*)this); }
};

struct KeyedNode_141454950
{
    KeyedNode_141454950* pNext;             // 0x00
    Key_141454950 tKey;                     // 0x08
    SharedPtr_141454950 tValue;             // 0x88
};

struct SharedNode_141454950
{
    SharedNode_141454950* pNext;            // 0x00
    SharedPtr_141454950 tValue;             // 0x08
};

template <class Node> struct Map_141454950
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
                    sub_0000000140B3AC60()->Free(pNode);
                    pNode = pNext;
                }
                ppBuckets[i] = nullptr;
            }
        }
        nSize = 0;
    }
};

struct Guard_141454950
{
    RTL_SRWLOCK* pLock;
    Guard_141454950(RTL_SRWLOCK* p) : pLock(p) { AcquireSRWLockExclusive(pLock); }
    ~Guard_141454950() { ReleaseSRWLockExclusive(pLock); }
};

struct Object_141454950
{
    char unk00[0x68];
    RTL_SRWLOCK tLock;                                  // 0x68
    Map_141454950<KeyedNode_141454950> tKeyed;          // 0x70
    Map_141454950<SharedNode_141454950> tShared;        // 0x90

    void sub_0000000141454950();
};

// 0x0000000141454950
void Object_141454950::sub_0000000141454950()
{
    Guard_141454950 tGuard(&tLock);
    tKeyed.Clear();
    tShared.Clear();
}
