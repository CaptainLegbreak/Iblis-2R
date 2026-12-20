struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct sub_0000000140069E80_Object
{
    virtual void Destroy(int nFlags);
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;

    sub_0000000140069E80_Object* Get()
    {
        return bHeap ? (sub_0000000140069E80_Object*)(nValue & ~1ull) : (sub_0000000140069E80_Object*)this;
    }
};

void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION*);

// A chained node holding a polymorphic object in a small-buffer slot.
struct Node_1410FD460
{
    Node_1410FD460* pNext;                  // 0x00
    char pad08[8];
    Tagged14005F1C0 tSlot;                  // 0x10
};

// A locked hash table of such nodes.
struct Table_1410FD460
{
    char pad00[8];
    unsigned long long nBuckets;            // 0x08
    Node_1410FD460** apBuckets;             // 0x10
    unsigned long long nCount;              // 0x18
    char pad20[8];
    char aLock[0x28];                       // 0x28

    void Clear();
};

// Destroys every node's held object and frees the node, emptying each bucket, under the table's lock.
// 0x00000001410FD460
void Table_1410FD460::Clear()
{
    EnterCriticalSection((_RTL_CRITICAL_SECTION*)aLock);
    if (apBuckets)
    {
        for (unsigned long long i = 0; i < nBuckets; ++i)
        {
            Node_1410FD460* pNode = apBuckets[i];
            while (pNode)
            {
                Node_1410FD460* pNext = pNode->pNext;
                if (sub_0000000140069E80_Object* pHeld = pNode->tSlot.Get())
                {
                    pHeld->Destroy(0);
                    sub_000000014005F1C0(&pNode->tSlot);
                }
                sub_0000000140BB4BD0()->Free(pNode);
                pNode = pNext;
            }
            apBuckets[i] = 0;
        }
    }
    nCount = 0;
    LeaveCriticalSection((_RTL_CRITICAL_SECTION*)aLock);
}
