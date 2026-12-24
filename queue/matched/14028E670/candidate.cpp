// Forwards the key to the container helper and returns the container's first element.

struct Node;
struct Array;
void sub_000000014028E540(Array*a,unsigned long long required);   // 0x000000014028E540

struct Holder
{
    void* pOwner;
    Node** ppHead;
};

// 0x000000014028E670
Node* sub_000000014028E670(Holder* pHolder, Node** ppKey)
{
    sub_000000014028E540((Array*)pHolder->ppHead, (unsigned long long)(*ppKey));
    return *pHolder->ppHead;
}
