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

struct Object_140D095B0
{
    char pad0000[8];
    Node_0000000140CFAF10 tLink;       // 0x08
};

int sub_0000000140D095B0(Object_140D095B0* pObject, void* p2, void* p3, void* p4, void* p5, void* p6);   // 0x0000000140D095B0

inline bool IsRegistered_140CDA6C0(Node_0000000140CFAF10* pTarget)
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

// Inlined from the registry-checked API: 0x24 when the object is missing or not in the registry's list.
inline int Call_140CDA6C0(Object_140D095B0* pObject, void* pArg)
{
    if (!pObject || !IsRegistered_140CDA6C0(&pObject->tLink))
        return 0x24;
    return sub_0000000140D095B0(pObject, 0, 0, 0, 0, pArg);
}

struct Wrapper_140CDA6C0
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual bool IsValid();

    char pad08[0x18 - 0x08];
    Object_140D095B0* pObject;         // 0x18
};

// 0x0000000140CDA6C0
bool sub_0000000140CDA6C0(Wrapper_140CDA6C0* pThis, void* pArg)
{
    if (!pThis->IsValid())
        return false;
    return Call_140CDA6C0(pThis->pObject, pArg) == 0;
}
