// 0x0000000140D95FF0  reserves space for an object, its name and its children in a size counter, then lets each
// child add its own; returns the first child's error.

struct Counter_140D95FF0;
void sub_0000000140DB6C40(void* pCounter, int nUnused, int nAlign, int nSize);   // 0x0000000140DB6C40

struct Link_140D95FF0
{
    Link_140D95FF0* pNext;          // 0x00
    Link_140D95FF0* pPrev;          // 0x08
};

struct Child_140D95FF0
{
    virtual void v00() = 0;
    virtual int Measure(Counter_140D95FF0* pCounter) = 0;   // 0x08
    Link_140D95FF0 link;            // 0x08
};

struct List_140D95FF0
{
    char pad0x00[0x08];
    Link_140D95FF0 head;            // 0x08
};

struct Object_140D95FF0
{
    char pad0x00[0x50];
    List_140D95FF0* pChildren;      // 0x50
    char pad0x58[0x20];
    const char* szName;             // 0x78
};

// 0x0000000140D95FF0
int sub_0000000140D95FF0(Object_140D95FF0* pObject, Counter_140D95FF0* pCounter)
{
    sub_0000000140DB6C40(pCounter, 0, 0x40, 0x290);
    const char* szName = pObject->szName;
    if (szName != nullptr)
    {
        const char* pEnd = szName;
        while (*pEnd)
            ++pEnd;
        sub_0000000140DB6C40(pCounter, 0, 2, (int)(pEnd - szName) + 1);
    }
    if (pObject->pChildren != nullptr)
    {
        sub_0000000140DB6C40(pCounter, 0, 0x40, 0xA8);
        for (Link_140D95FF0* pLink = pObject->pChildren->head.pNext;
             pLink != (pObject->pChildren ? &pObject->pChildren->head : nullptr); pLink = pLink->pNext)
        {
            Child_140D95FF0* pChild = pLink ? (Child_140D95FF0*)((char*)pLink - 8) : nullptr;
            int nResult = pChild->Measure(pCounter);
            if (nResult != 0)
                return nResult;
        }
    }
    return 0;
}
