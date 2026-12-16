// Returns true when the slot at the index can be applied: the owner is ready, the index is in range, the target
// is still registered and has a session, and the session accepts the slot's object.
struct Node_0000000140D7F1E0
{
    Node_0000000140D7F1E0* pNext;      // 0x00
};

struct List_0000000140D7F1E0
{
    void* pUnk00;
    Node_0000000140D7F1E0 tHead;       // 0x08
};

struct Settings_0000000140D5E9C0;
struct Holder_0000000140D5E9C0 { void* pFirst; Settings_0000000140D5E9C0* pSettings; };
extern Holder_0000000140D5E9C0* g_0000000141998658;   // 0x0000000141998658

int sub_0000000140D95B50(void* pFrom, void* pTo);   // 0x0000000140D95B50

struct Target_140D5A6F0
{
    char pad0000[8];
    Node_0000000140D7F1E0 tLink;       // 0x08
    char pad0010[0x95B8 - 0x10];
    void* pSession;                    // 0x95B8
};

struct Slot_140D5A6F0
{
    void* pObject;                     // 0x00
    void* pUnk08;                      // 0x08
};

struct Owner_140D5A6F0
{
    virtual void vfunc0(); virtual void vfunc1(); virtual void vfunc2(); virtual void vfunc3(); virtual void vfunc4();
    virtual bool IsReady();            // +0x28
    char pad0008[0x18 - 0x08];
    Target_140D5A6F0* pTarget;         // 0x18
    char pad0020[0x158 - 0x20];
    Slot_140D5A6F0* pSlots;            // 0x158
    unsigned long long nSlots;         // 0x160
};

inline bool IsRegistered_140D5A6F0(Node_0000000140D7F1E0* pTarget)
{
    List_0000000140D7F1E0* pList = (List_0000000140D7F1E0*)g_0000000141998658->pFirst;
    Node_0000000140D7F1E0* pNode = pList->tHead.pNext;
    do
    {
        if (pNode == pTarget)
            return true;
        pNode = pNode->pNext;
    } while (pNode != &pList->tHead);
    return false;
}

// 0x0000000140D5A6F0
bool sub_0000000140D5A6F0(Owner_140D5A6F0* pThis, unsigned int nIndex)
{
    if (!pThis->IsReady())
        return false;
    if (nIndex >= pThis->nSlots)
        return false;
    Target_140D5A6F0* pTarget = pThis->pTarget;
    if (!pTarget || !IsRegistered_140D5A6F0(&pTarget->tLink))
        return false;
    if (!pTarget->pSession)
        return false;
    if (sub_0000000140D95B50(pTarget->pSession, pThis->pSlots[nIndex].pObject) != 0)
        return false;
    return true;
}
