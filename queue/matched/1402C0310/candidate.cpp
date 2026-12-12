// Forwards the key to the container helper and returns the container's first element.

struct Node;
void sub_00000001402BD020(Node** ppHead, Node* pKey);   // 0x00000001402BD020

struct Holder
{
    void* pOwner;
    Node** ppHead;
};

// 0x00000001402C0310
Node* sub_00000001402C0310(Holder* pHolder, Node** ppKey)
{
    sub_00000001402BD020(pHolder->ppHead, *ppKey);
    return *pHolder->ppHead;
}
