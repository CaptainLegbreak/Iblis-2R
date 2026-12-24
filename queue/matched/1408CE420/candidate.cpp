// Attaches an owner to a scene node and registers it in the node's list.
struct Node_1408CE420
{
    char aPad0[0x208];
    char aList[0x8];
};

struct Host_1408CE420
{
    char aPad0[0x38];
    Node_1408CE420* pNode;
};

class Owner_1408CE420;

void sub_00000001408D2D50(Owner_1408CE420* pOwner, Node_1408CE420* pNode);   // 0x00000001408D2D50

struct Delegate_1408D2B50
{
    Owner_1408CE420* pOwner;
    void (*pfnAttach)(Owner_1408CE420* pOwner, Node_1408CE420* pNode);
};

struct Event_1408D2B50;
Event_1408D2B50* sub_00000001408D2B50(Event_1408D2B50* pThis, const Delegate_1408D2B50* pHandler);   // 0x00000001408D2B50

// 0x00000001408CE420
void sub_00000001408CE420(Owner_1408CE420* pOwner, Host_1408CE420* pHost)
{
    sub_00000001408D2D50(pOwner, pHost->pNode);
    Delegate_1408D2B50 tEntry;
    tEntry.pfnAttach = sub_00000001408D2D50;
    tEntry.pOwner = pOwner;
    sub_00000001408D2B50((Event_1408D2B50*)pHost->pNode->aList, (const Delegate_1408D2B50*)&tEntry);
}
