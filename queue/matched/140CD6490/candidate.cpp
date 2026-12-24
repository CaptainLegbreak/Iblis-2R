// Returns true when the slot at the index can be applied: the owner is ready, the index is in range, the target
// is still registered and has a session, and the session accepts the slot's object.
struct Node_0000000140CFAF10
{
    Node_0000000140CFAF10* pNext;      // 0x00
};

struct List_0000000140CFAF10
{
    void* pUnk00;
    Node_0000000140CFAF10 tHead;       // 0x08
};

struct Settings_0000000140CDA760;
struct Holder_0000000140CDA760 { void* pFirst; Settings_0000000140CDA760* pSettings; };
extern Holder_0000000140CDA760* g_00000001418A95B8;   // 0x00000001418A95B8

int sub_0000000140D11880(void* pFrom, void* pTo);   // 0x0000000140D11880

struct Target_140CD6490
{
    char pad0000[8];
    Node_0000000140CFAF10 tLink;       // 0x08
    char pad0010[0x95B8 - 0x10];
    void* pSession;                    // 0x95B8
};

struct Slot_140CD6490
{
    void* pObject;                     // 0x00
    void* pUnk08;                      // 0x08
};

struct Owner_140CD6490
{
    virtual void vfunc0(); virtual void vfunc1(); virtual void vfunc2(); virtual void vfunc3(); virtual void vfunc4();
    virtual bool IsReady();            // +0x28
    char pad0008[0x18 - 0x08];
    Target_140CD6490* pTarget;         // 0x18
    char pad0020[0x158 - 0x20];
    Slot_140CD6490* pSlots;            // 0x158
    unsigned long long nSlots;         // 0x160
};

inline bool IsRegistered_140CD6490(Node_0000000140CFAF10* pTarget)
{
    List_0000000140CFAF10* pList = (List_0000000140CFAF10*)g_00000001418A95B8->pFirst;
    Node_0000000140CFAF10* pNode = pList->tHead.pNext;
    do
    {
        if (pNode == pTarget)
            return true;
        pNode = pNode->pNext;
    } while (pNode != &pList->tHead);
    return false;
}

// 0x0000000140CD6490
bool sub_0000000140CD6490(Owner_140CD6490* pThis, unsigned int nIndex)
{
    if (!pThis->IsReady())
        return false;
    if (nIndex >= pThis->nSlots)
        return false;
    Target_140CD6490* pTarget = pThis->pTarget;
    if (!pTarget || !IsRegistered_140CD6490(&pTarget->tLink))
        return false;
    if (!pTarget->pSession)
        return false;
    if (sub_0000000140D11880(pTarget->pSession, pThis->pSlots[nIndex].pObject) != 0)
        return false;
    return true;
}
