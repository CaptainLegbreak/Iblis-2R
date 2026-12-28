extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void* pLock);

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};

struct Entry_14108E7F0
{
    Tagged14005F1C0 tValue;                 // 0x00
    char pad08[0x20];                       // 0x08
};

struct List_14108E7F0
{
    Entry_14108E7F0* pData;                 // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity;           // 0x10
};

struct Owner_14108E7F0
{
    char pad000[0x3b8];
    void* pLock;                            // 0x3b8
    List_14108E7F0 tSource;                 // 0x3c0
    List_14108E7F0 tList;                   // 0x3d8
};

struct Vtbl_14108E7F0
{
    void (*Slot0)(void* pObject, int nValue);   // 0x00
    void (*Slot1)(void* pObject);               // 0x08
};

void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
void sub_0000000141095890(List_14108E7F0* pDest, List_14108E7F0* pSource);   // 0x0000000141095890
void sub_000000014108E5C0(Owner_14108E7F0* pThis);   // 0x000000014108E5C0

// 0x000000014108E7F0
void sub_000000014108E7F0(Owner_14108E7F0* pThis)
{
    AcquireSRWLockExclusive(&pThis->pLock);
    List_14108E7F0* pList = &pThis->tList;
    sub_0000000141095890(pList, &pThis->tSource);
    ReleaseSRWLockExclusive(&pThis->pLock);

    Entry_14108E7F0* pEnd = pList->pData + pList->nCount;
    for (Entry_14108E7F0* p = pList->pData; p != pEnd; ++p)
    {
        void* pObject;
        if (p->tValue.bHeap)
            pObject = (void*)(p->tValue.nValue & ~1ull);
        else
            pObject = p;
        (*(Vtbl_14108E7F0**)pObject)->Slot1(pObject);
    }

    pEnd = pList->pData + pList->nCount;
    for (Entry_14108E7F0* p = pList->pData; p != pEnd; ++p)
    {
        void* pObject;
        if (p->tValue.bHeap)
            pObject = (void*)(p->tValue.nValue & ~1ull);
        else
            pObject = p;
        if (pObject)
        {
            (*(Vtbl_14108E7F0**)pObject)->Slot0(pObject, 0);
            sub_000000014005EF70(&p->tValue);
        }
    }
    pList->nCount = 0;
    sub_000000014108E5C0(pThis);
}
