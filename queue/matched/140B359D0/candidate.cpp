typedef struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned long long SpinCount;
} CRITICAL_SECTION;

extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(CRITICAL_SECTION* lpCriticalSection);   // 0x00000001415DCA58

struct sub_0000000140B359D0_Link
{
    sub_0000000140B359D0_Link* pNext;   // 0x00
    sub_0000000140B359D0_Link* pPrev;   // 0x08
};

struct sub_0000000140B359D0_Object
{
    char aPad0[0x10];
    char aPart10[0x1B8 - 0x10];             // 0x10
    char aPart1B8[0x3F8 - 0x1B8];           // 0x1B8
    sub_0000000140B359D0_Link tList;        // 0x3F8
    CRITICAL_SECTION tLock;                 // 0x408
};

struct sub_0000000140B35BE0_Obj;
void sub_0000000140B35BE0(sub_0000000140B35BE0_Obj* pThis);   // 0x0000000140B35BE0
struct Archive_140B42660
{
    ~Archive_140B42660();   // 0x0000000140B42660
};
void sub_0000000140B46A30(void* pPart);   // 0x0000000140B46A30

// 0x0000000140B359D0
void sub_0000000140B359D0(sub_0000000140B359D0_Object* pObject)
{
    sub_0000000140B35BE0((sub_0000000140B35BE0_Obj*)pObject);
    DeleteCriticalSection(&pObject->tLock);

    sub_0000000140B359D0_Link* pHead = &pObject->tList;
    sub_0000000140B359D0_Link* pLink = pHead->pNext;
    while (pLink != pHead)
    {
        sub_0000000140B359D0_Link* pNext = pLink->pNext;
        pLink->pNext = pLink;
        pLink->pPrev = pLink;
        pLink = pNext;
    }
    pHead->pPrev = pHead;
    pHead->pNext = pHead;

    ((Archive_140B42660*)(pObject->aPart1B8))->~Archive_140B42660();
    sub_0000000140B46A30(pObject->aPart10);
}
