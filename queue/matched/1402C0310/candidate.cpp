// Forwards the key to the container helper and returns the container's first element.

struct Node;
struct Array;
void sub_00000001402BD020(Array*a,unsigned long long required);   // 0x00000001402BD020

struct Holder
{
    void* pOwner;
    Node** ppHead;
};

// 0x00000001402C0310
Node* sub_00000001402C0310(Holder* pHolder, Node** ppKey)
{
    sub_00000001402BD020((Array*)pHolder->ppHead, (unsigned long long)(*ppKey));
    return *pHolder->ppHead;
}
