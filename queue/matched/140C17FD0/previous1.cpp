struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Owned_140C17FD0
{
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
};

// A generated message: vtable, metadata and has-bits, and an owned submessage.
struct Message_140C17FD0
{
    const void* pVtbl;                      // 0x00
    char aMembers[0x10];                    // 0x08
    Owned_140C17FD0* pOwned;         // 0x18
};
extern Message_140C17FD0* g_0000000141E0F9B8;   // 0x0000000141E0F9B8
// iblis: differs the default instance of this message, compared with the object being destroyed
extern const char g_00000001417CE390[];   // 0x00000001417CE390
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

struct Node_140C17FD0
{
    void* p00;                              // 0x00
    Node_140C17FD0* pRight;                 // 0x08 (destroyed first, recursively)
    Node_140C17FD0* pLeft;                  // 0x10
    char aGap18[0x08];
    char* pName;                            // 0x20
    unsigned long long nNameSize;           // 0x28
    long long nNameCapacity;                // 0x30, negative when the storage is not owned
    char aGap38[0x10];
    Message_140C17FD0 tMessage;             // 0x48
};

// Frees a subtree of map nodes (name to message): each node's message, its name and the node itself.
// 0x0000000140C17FD0
void sub_0000000140C17FD0(void* pTree, Node_140C17FD0* pNode)
{ struct { Node_140C17FD0* v; } pNodeHeld;   // non-original: a one-member struct decides the register
    pNodeHeld.v = pNode;
    if (!pNodeHeld.v)
        return;
    do
    {
        sub_0000000140C17FD0(pTree, pNodeHeld.v->pRight);
        Node_140C17FD0* pNext = pNodeHeld.v->pLeft;
        Message_140C17FD0* pMessage = &pNodeHeld.v->tMessage;
        // non-original: the class's vtable store, written once per branch so it stays after the default-instance check
        if (pMessage != g_0000000141E0F9B8)
        {
            pMessage->pVtbl = g_00000001417CE390;
            if (pMessage->pOwned)
                pMessage->pOwned->DeletingDestructor(1);
        }
        else
            pMessage->pVtbl = g_00000001417CE390;
        sub_0000000140A7CCF0(&pMessage->aMembers[0x0]);
        pMessage->pVtbl = g_000000014176C5F0;
        if (pNodeHeld.v->nNameCapacity >= 0)
        {
            char* pName = pNodeHeld.v->pName;
            sub_0000000140BB4BD0()->Free(pName);
        }
        sub_0000000140BB4BD0()->Free(pNodeHeld.v);
        pNodeHeld.v = pNext;
    } while (pNodeHeld.v);
}
