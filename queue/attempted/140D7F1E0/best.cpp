// Sets three float parameters on a registered object: 0x24 when the object is missing or not in the registry's
// list, 0x25 when a value is out of range (first and third must not be negative, second must be positive), else 0.

struct Node_0000000140D7F1E0
{
    Node_0000000140D7F1E0* pNext;      // 0x00
};

struct List_0000000140D7F1E0
{
    void* pUnk00;
    Node_0000000140D7F1E0 tHead;       // 0x08
};

struct Registry_0000000140D7F1E0
{
    List_0000000140D7F1E0* pList;      // 0x00
};
extern Registry_0000000140D7F1E0* g_0000000141998658;   // 0x0000000141998658

struct Object_0000000140D7F1E0
{
    char pad0000[8];
    Node_0000000140D7F1E0 tLink;       // 0x08
    char pad0010[0x93A4];
    float fSecond;                     // 0x93B4
    float fThird;                      // 0x93B8
    float fFirst;                      // 0x93BC
};

inline bool IsRegistered_0000000140D7F1E0(Node_0000000140D7F1E0* pTarget)
{
    List_0000000140D7F1E0* pList = g_0000000141998658->pList;
    Node_0000000140D7F1E0* pNode = pList->tHead.pNext;
    do
    {
        if (pNode == pTarget)
            return true;
        pNode = pNode->pNext;
    } while (pNode != &pList->tHead);
    return false;
}

// 0x0000000140D7F1E0
int sub_0000000140D7F1E0(Object_0000000140D7F1E0* pObject, float fFirst, float fSecond, float fThird)
{
    if (!pObject || !IsRegistered_0000000140D7F1E0(&pObject->tLink))
        return 0x24;
    if (fFirst < 0.0f || fSecond <= 0.0f || fThird < 0.0f)
        return 0x25;
    pObject->fFirst = fFirst;
    pObject->fSecond = fSecond;
    pObject->fThird = fThird;
    return 0;
}
