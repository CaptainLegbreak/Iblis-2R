struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

class Message_0000000141227730
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();

    void MergeFrom(const Message_0000000141227730& from);   // 0x0000000141227730
    __forceinline void CopyFrom(const Message_0000000141227730& from)
    {
        if (&from == this)
            return;
        Clear();
        MergeFrom(from);
    }
};

struct Listener_1410F62D0
{
    virtual void Destroy(int nFlags);
    virtual void Call(const int& nResult, const Message_0000000141227730& tMessage);
};
// A callable kept inline or, with the tag bit set, on the heap.
struct Element_140069CC0
{
    union
    {
        unsigned char bHeap : 1;
        unsigned long long nValue;
    };
    char pad08[0x20];

    __forceinline void operator()(int nResult, const Message_0000000141227730& tMessage)
    {
        Listener_1410F62D0* pListener = bHeap ? reinterpret_cast<Listener_1410F62D0*>(nValue & ~1ull) : reinterpret_cast<Listener_1410F62D0*>(this);
        pListener->Call(nResult, tMessage);
    }
};
struct Array_140069CC0
{
    Element_140069CC0* pData;               // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10
};
void sub_0000000140069CC0(Array_140069CC0* pArray);   // 0x0000000140069CC0
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
extern void* g_00000001417E0FB0[];   // 0x00000001417E0FB0
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0

struct Key_1410F62D0
{
    const void* pVtbl;                      // 0x00
    void* internal_metadata;                // 0x08
    char unk0x10[0x18];

    __forceinline ~Key_1410F62D0()
    {
        pVtbl = g_00000001417E0FB0;
        sub_0000000140A7CCF0(&internal_metadata);
        pVtbl = g_000000014176C5F0;
    }
};
struct Node_1410F62D0
{
    Node_1410F62D0* pNext;                  // 0x00
    Key_1410F62D0 tKey;                     // 0x08
    Array_140069CC0 tListeners;             // 0x30
};
struct Iterator_1410F62D0
{
    Node_1410F62D0* pNode;                  // 0x00
    Node_1410F62D0** ppBucket;              // 0x08
    Node_1410F62D0** ppEnd;                 // 0x10

    Iterator_1410F62D0() {}
};
struct Pending_1410F62D0
{
    unsigned long long nBuckets;            // 0x00
    Node_1410F62D0** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10

    Iterator_1410F62D0 sub_00000001410F6B20(const void* pKey);   // 0x00000001410F6B20
    __forceinline static void Delete(Node_1410F62D0* pNode)
    {
        sub_0000000140069CC0(&pNode->tListeners);
        pNode->tKey.~Key_1410F62D0();
        sub_0000000140BB4BD0()->Free(pNode);
    }
    __forceinline void Erase(Node_1410F62D0* pNode, Node_1410F62D0** ppLink)
    {
        for (Node_1410F62D0* p = *ppLink; p; )
        {
            Node_1410F62D0* pNext = p->pNext;
            if (p == pNode)
            {
                Delete(p);
                *ppLink = pNext;
                --nSize;
                return;
            }
            ppLink = &p->pNext;
            p = pNext;
        }
    }
};
struct Cache_1410F62D0;
Message_0000000141227730* sub_00000001410F6D70(Cache_1410F62D0* pCache, const void* pKey);   // 0x00000001410F6D70

struct Owner_1410F62D0
{
    char unk0x00[0x28];
    char aCache[0x20];                      // 0x28
    Pending_1410F62D0 tPending;             // 0x48
};

// Takes an answer: keeps it when it is a success, hands it to everyone who waited for it, and forgets them.
// 0x00000001410F62D0
void sub_00000001410F62D0(Owner_1410F62D0* pThis, const int* pResult, const Message_0000000141227730& tMessage, const void* pKey)
{
    if (*pResult == 0)
        sub_00000001410F6D70(reinterpret_cast<Cache_1410F62D0*>(pThis->aCache), pKey)->CopyFrom(tMessage);
    Pending_1410F62D0& tPending = pThis->tPending;
    const Iterator_1410F62D0 tFound = tPending.sub_00000001410F6B20(pKey);
    Node_1410F62D0* const pNode = tFound.pNode;
    if (pNode)
    {
        Array_140069CC0& tListeners = pNode->tListeners;
        Element_140069CC0* p = tListeners.pData;
        Element_140069CC0* pEnd = p + tListeners.nCount;
        for (; p != pEnd; ++p)
            (*p)(*pResult, tMessage);
        tPending.Erase(pNode, tFound.ppBucket);
    }
}
