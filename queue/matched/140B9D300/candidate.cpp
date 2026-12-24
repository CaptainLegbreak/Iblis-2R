struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Owned_140B9D300
{
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
};

// A generated message: vtable, metadata and has-bits, and an owned submessage.
struct Message
{
    const void* pVtbl;                      // 0x00
    char aMembers[0x10];                    // 0x08
    Owned_140B9D300* pOwned;         // 0x18
};
extern Message* ChannelId_default_instance_;   // 0x0000000141D207F0
extern void* g_00000001416E0F88[];   // 0x00000001416E0F88
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0

struct Node_140B9D300
{
    void* p00;                              // 0x00
    Node_140B9D300* pRight;                 // 0x08 (destroyed first, recursively)
    Node_140B9D300* pLeft;                  // 0x10
    char aGap18[0x08];
    char* pName;                            // 0x20
    unsigned long long nNameSize;           // 0x28
    long long nNameCapacity;                // 0x30, negative when the storage is not owned
    char aGap38[0x10];
    Message tMessage;             // 0x48
};

// Frees a subtree of map nodes (name to message): each node's message, its name and the node itself.
// 0x0000000140B9D300
void sub_0000000140B9D300(void* pTree, Node_140B9D300* pNode)
{ struct { Node_140B9D300* v; } pNodeHeld;   // non-original: a one-member struct decides the register
    pNodeHeld.v = pNode;
    if (!pNodeHeld.v)
        return;
    do
    {
        sub_0000000140B9D300(pTree, pNodeHeld.v->pRight);
        Node_140B9D300* pNext = pNodeHeld.v->pLeft;
        Message* pMessage = &pNodeHeld.v->tMessage;
        // non-original: the class's vtable store, written once per branch so it stays after the default-instance check
        if (pMessage != ChannelId_default_instance_)
        {
            pMessage->pVtbl = (const char*)g_00000001416E0F88;
            if (pMessage->pOwned)
                pMessage->pOwned->DeletingDestructor(1);
        }
        else
            pMessage->pVtbl = (const char*)g_00000001416E0F88;
        sub_0000000140A02FE0(&pMessage->aMembers[0x0]);
        pMessage->pVtbl = g_000000014167F0C8;
        if (pNodeHeld.v->nNameCapacity >= 0)
        {
            char* pName = pNodeHeld.v->pName;
            sub_0000000140B3AC60()->Free(pName);
        }
        sub_0000000140B3AC60()->Free(pNodeHeld.v);
        pNodeHeld.v = pNext;
    } while (pNodeHeld.v);
}
