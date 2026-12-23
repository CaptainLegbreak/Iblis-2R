// Walks a bucket's singly linked chain for the node whose key matches (same id, and the same pair of ints in the key's
// descriptor, where a missing descriptor stands for the default one) and returns the node before it, or the last
// node visited when none matches (the bucket head itself when the chain is empty).
struct Descriptor_14110C260
{
    char pad00[0x18];
    int nA;                                 // +0x18
    int nB;                                 // +0x1C
};

struct Message
{
    char pad00[0x18];
    Descriptor_14110C260* pDescriptor;      // +0x18
};

struct Key_14110C260
{
    char pad00[0x18];
    Descriptor_14110C260* pDescriptor;      // +0x18
    int nId;                                // +0x20
};

struct Node_14110C260
{
    Node_14110C260* pNext;                  // +0x00
    char pad08[0x20 - 0x08];
    Descriptor_14110C260* pDescriptor;      // +0x20
    int nId;                                // +0x28
};

extern Message* ChannelId_default_instance_;   // 0x0000000141E0F9B8
// iblis: differs this unit's own view of the types; same registers and sizes

struct Table_14110C260
{
    Node_14110C260* FindBefore(Node_14110C260* pHead, const Key_14110C260* pKey);
};

__forceinline const Descriptor_14110C260* NodeDescriptor_14110C260(const Node_14110C260* pNode)
{
    return pNode->pDescriptor ? pNode->pDescriptor : ChannelId_default_instance_->pDescriptor;
}

__forceinline const Descriptor_14110C260* KeyDescriptor_14110C260(const Key_14110C260* pKey)
{
    return pKey->pDescriptor ? pKey->pDescriptor : ChannelId_default_instance_->pDescriptor;
}

__forceinline bool KeysEqual_14110C260(const Key_14110C260* pKey, const Node_14110C260* pNode)
{
    if (pKey->nId != pNode->nId)
        return false;
    const Descriptor_14110C260* pNodeDesc = NodeDescriptor_14110C260(pNode);
    const Descriptor_14110C260* pKeyDesc = KeyDescriptor_14110C260(pKey);
    return pKeyDesc->nA == pNodeDesc->nA && pKeyDesc->nB == pNodeDesc->nB;
}

// 0x000000014110C260
Node_14110C260* Table_14110C260::FindBefore(Node_14110C260* pHead, const Key_14110C260* pKey)
{
    Node_14110C260* pPrev = pHead;
    return [&]() -> Node_14110C260*
    {
        for (Node_14110C260* pNode = pHead->pNext; pNode; pNode = pNode->pNext)
        {
            if (KeysEqual_14110C260(pKey, pNode))
                return pPrev;
            pPrev = pNode;
        }
        return pPrev;
    }();
}
