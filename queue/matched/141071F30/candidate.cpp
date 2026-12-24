struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

class Message_00000001411A2EC0
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();

    void MergeFrom(const Message_00000001411A2EC0& from);   // 0x00000001411A2EC0
    __forceinline void CopyFrom(const Message_00000001411A2EC0& from)
    {
        if (&from == this)
            return;
        Clear();
        MergeFrom(from);
    }
};

struct Listener_141071F30
{
    virtual void Destroy(int nFlags);
    virtual void Call(const int& nResult, const Message_00000001411A2EC0& tMessage);
};
// A callable kept inline or, with the tag bit set, on the heap.
struct Element_140064770
{
    union
    {
        unsigned char bHeap : 1;
        unsigned long long nValue;
    };
    char pad08[0x20];

    __forceinline void operator()(int nResult, const Message_00000001411A2EC0& tMessage)
    {
        Listener_141071F30* pListener = bHeap ? reinterpret_cast<Listener_141071F30*>(nValue & ~1ull) : reinterpret_cast<Listener_141071F30*>(this);
        pListener->Call(nResult, tMessage);
    }
};
struct Array_140064770
{
    Element_140064770* pData;               // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10
};
void sub_0000000140064770(Array_140064770* pArray);   // 0x0000000140064770
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0
extern void* g_00000001416F3A18[];   // 0x00000001416F3A18
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8

struct Key_141071F30
{
    const void* pVtbl;                      // 0x00
    void* internal_metadata;                // 0x08
    char unk0x10[0x18];

    __forceinline ~Key_141071F30()
    {
        pVtbl = g_00000001416F3A18;
        sub_0000000140A02FE0(&internal_metadata);
        pVtbl = g_000000014167F0C8;
    }
};
struct Node_141071F30
{
    Node_141071F30* pNext;                  // 0x00
    Key_141071F30 tKey;                     // 0x08
    Array_140064770 tListeners;             // 0x30
};
struct Iterator_141071F30
{
    Node_141071F30* pNode;                  // 0x00
    Node_141071F30** ppBucket;              // 0x08
    Node_141071F30** ppEnd;                 // 0x10

    Iterator_141071F30() {}
};
struct Pending_141071F30
{
    unsigned long long nBuckets;            // 0x00
    Node_141071F30** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10

    Iterator_141071F30 sub_0000000141072780(const void* pKey);   // 0x0000000141072780
    __forceinline static void Delete(Node_141071F30* pNode)
    {
        sub_0000000140064770(&pNode->tListeners);
        pNode->tKey.~Key_141071F30();
        sub_0000000140B3AC60()->Free(pNode);
    }
    __forceinline void Erase(Node_141071F30* pNode, Node_141071F30** ppLink)
    {
        for (Node_141071F30* p = *ppLink; p; )
        {
            Node_141071F30* pNext = p->pNext;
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
struct Cache_141071F30;
Message_00000001411A2EC0* sub_00000001410729D0(Cache_141071F30* pCache, const void* pKey);   // 0x00000001410729D0

struct Owner_141071F30
{
    char unk0x00[0x28];
    char aCache[0x20];                      // 0x28
    Pending_141071F30 tPending;             // 0x48
};

// Takes an answer: keeps it when it is a success, hands it to everyone who waited for it, and forgets them.
// 0x0000000141071F30
void sub_0000000141071F30(Owner_141071F30* pThis, const int* pResult, const Message_00000001411A2EC0& tMessage, const void* pKey)
{
    if (*pResult == 0)
        sub_00000001410729D0(reinterpret_cast<Cache_141071F30*>(pThis->aCache), pKey)->CopyFrom(tMessage);
    Pending_141071F30& tPending = pThis->tPending;
    const Iterator_141071F30 tFound = tPending.sub_0000000141072780(pKey);
    Node_141071F30* const pNode = tFound.pNode;
    if (pNode)
    {
        Array_140064770& tListeners = pNode->tListeners;
        Element_140064770* p = tListeners.pData;
        Element_140064770* pEnd = p + tListeners.nCount;
        for (; p != pEnd; ++p)
            (*p)(*pResult, tMessage);
        tPending.Erase(pNode, tFound.ppBucket);
    }
}
