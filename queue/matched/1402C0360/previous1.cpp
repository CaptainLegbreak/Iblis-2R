// Forwards the key to the container helper and returns the container's first element.

struct Node;
void sub_00000001402BCD80(Node** ppHead, Node* pKey);   // 0x00000001402BCD80

struct Holder
{
    void* pOwner;
    Node** ppHead;
};

// 0x00000001402C0360
Node* sub_00000001402C0360(Holder* pHolder, Node** ppKey)
{
    sub_00000001402BCD80(pHolder->ppHead, *ppKey);
    return *pHolder->ppHead;
}
