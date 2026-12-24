// Walks a bucket's singly linked chain for the node whose key matches (same id, and the same pair of ints in the key's
// descriptor, where a missing descriptor stands for the default one) and returns the node before it, or the last
// node visited when none matches (the bucket head itself when the chain is empty).
struct Descriptor_141087EA0
{
    char pad00[0x18];
    int nA;                                 // +0x18
    int nB;                                 // +0x1C
};

struct Message
{
    char pad00[0x18];
    Descriptor_141087EA0* pDescriptor;      // +0x18
};

struct Key_141087EA0
{
    char pad00[0x18];
    Descriptor_141087EA0* pDescriptor;      // +0x18
    int nId;                                // +0x20
};

struct Node_141087EA0
{
    Node_141087EA0* pNext;                  // +0x00
    char pad08[0x20 - 0x08];
    Descriptor_141087EA0* pDescriptor;      // +0x20
    int nId;                                // +0x28
};

extern Message* ChannelId_default_instance_;   // 0x0000000141D207F0

struct Table_141087EA0
{
    Node_141087EA0* FindBefore(Node_141087EA0* pHead, const Key_141087EA0* pKey);
};

__forceinline const Descriptor_141087EA0* NodeDescriptor_141087EA0(const Node_141087EA0* pNode)
{
    return pNode->pDescriptor ? pNode->pDescriptor : ChannelId_default_instance_->pDescriptor;
}

__forceinline const Descriptor_141087EA0* KeyDescriptor_141087EA0(const Key_141087EA0* pKey)
{
    return pKey->pDescriptor ? pKey->pDescriptor : ChannelId_default_instance_->pDescriptor;
}

__forceinline bool KeysEqual_141087EA0(const Key_141087EA0* pKey, const Node_141087EA0* pNode)
{
    if (pKey->nId != pNode->nId)
        return false;
    const Descriptor_141087EA0* pNodeDesc = NodeDescriptor_141087EA0(pNode);
    const Descriptor_141087EA0* pKeyDesc = KeyDescriptor_141087EA0(pKey);
    return pKeyDesc->nA == pNodeDesc->nA && pKeyDesc->nB == pNodeDesc->nB;
}

// 0x0000000141087EA0
Node_141087EA0* Table_141087EA0::FindBefore(Node_141087EA0* pHead, const Key_141087EA0* pKey)
{
    Node_141087EA0* pPrev = pHead;
    return [&]() -> Node_141087EA0*
    {
        for (Node_141087EA0* pNode = pHead->pNext; pNode; pNode = pNode->pNext)
        {
            if (KeysEqual_141087EA0(pKey, pNode))
                return pPrev;
            pPrev = pNode;
        }
        return pPrev;
    }();
}
