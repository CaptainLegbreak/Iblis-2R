// Forwards the key to the container helper and returns the container's first element.

struct Node;
struct Array;
void sub_0000000140275010(Array*a,unsigned long long required);   // 0x0000000140275010

struct Holder
{
    void* pOwner;
    Node** ppHead;
};

// 0x0000000140278570
Node* sub_0000000140278570(Holder* pHolder, Node** ppKey)
{
    sub_0000000140275010((Array*)pHolder->ppHead, (unsigned long long)(*ppKey));
    return *pHolder->ppHead;
}
