// Forwards the key to the container helper and returns the container's first element.

struct Node;
struct Array;
void sub_0000000140274D70(Array*a,unsigned long long required);   // 0x0000000140274D70

struct Holder
{
    void* pOwner;
    Node** ppHead;
};

// 0x00000001402785C0
Node* sub_00000001402785C0(Holder* pHolder, Node** ppKey)
{
    sub_0000000140274D70((Array*)pHolder->ppHead, (unsigned long long)(*ppKey));
    return *pHolder->ppHead;
}
