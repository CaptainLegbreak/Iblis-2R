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

struct Object_140D8D880
{
    char pad0000[8];
    Node_0000000140D7F1E0 tLink;       // 0x08
};

int sub_0000000140D8D880(Object_140D8D880* pObject, void* p2, void* p3, void* p4, void* p5, void* p6);   // 0x0000000140D8D880

inline bool IsRegistered_140D5E920(Node_0000000140D7F1E0* pTarget)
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

// Inlined from the registry-checked API: 0x24 when the object is missing or not in the registry's list.
inline int Call_140D5E920(Object_140D8D880* pObject, void* pArg)
{
    if (!pObject || !IsRegistered_140D5E920(&pObject->tLink))
        return 0x24;
    return sub_0000000140D8D880(pObject, 0, 0, 0, 0, pArg);
}

struct Wrapper_140D5E920
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual bool IsValid();

    char pad08[0x18 - 0x08];
    Object_140D8D880* pObject;         // 0x18
};

// 0x0000000140D5E920
bool sub_0000000140D5E920(Wrapper_140D5E920* pThis, void* pArg)
{
    if (!pThis->IsValid())
        return false;
    return Call_140D5E920(pThis->pObject, pArg) == 0;
}
