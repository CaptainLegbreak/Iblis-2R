// Attaches an owner to a scene node and registers it in the node's list.
struct Node_14093FC90
{
    char aPad0[0x208];
    char aList[0x8];
};

struct Host_14093FC90
{
    char aPad0[0x38];
    Node_14093FC90* pNode;
};

class Owner_14093FC90;

void sub_0000000140944680(Owner_14093FC90* pOwner, Node_14093FC90* pNode);   // 0x0000000140944680

struct Delegate_140944480
{
    Owner_14093FC90* pOwner;
    void (*pfnAttach)(Owner_14093FC90* pOwner, Node_14093FC90* pNode);
};

struct Event_140944480;
Event_140944480* sub_0000000140944480(Event_140944480* pThis, const Delegate_140944480* pHandler);   // 0x0000000140944480

// 0x000000014093FC90
void sub_000000014093FC90(Owner_14093FC90* pOwner, Host_14093FC90* pHost)
{
    sub_0000000140944680(pOwner, pHost->pNode);
    Delegate_140944480 tEntry;
    tEntry.pfnAttach = sub_0000000140944680;
    tEntry.pOwner = pOwner;
    sub_0000000140944480((Event_140944480*)pHost->pNode->aList, (const Delegate_140944480*)&tEntry);
}
