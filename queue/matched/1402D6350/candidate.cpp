// Forwards the key to the container helper and returns the container's first element.

struct Node;
void sub_00000001402D6220(Node** ppHead, Node* pKey);   // 0x00000001402D6220

struct Holder
{
    void* pOwner;
    Node** ppHead;
};

// 0x00000001402D6350
Node* sub_00000001402D6350(Holder* pHolder, Node** ppKey)
{
    sub_00000001402D6220(pHolder->ppHead, *ppKey);
    return *pHolder->ppHead;
}
