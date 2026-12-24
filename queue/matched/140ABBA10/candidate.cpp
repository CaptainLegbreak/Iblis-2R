typedef struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned long long SpinCount;
} CRITICAL_SECTION;

extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(CRITICAL_SECTION* lpCriticalSection);   // 0x000000014154EA40

struct sub_0000000140ABBA10_Link
{
    sub_0000000140ABBA10_Link* pNext;   // 0x00
    sub_0000000140ABBA10_Link* pPrev;   // 0x08
};

struct sub_0000000140ABBA10_Object
{
    char aPad0[0x10];
    char aPart10[0x1B8 - 0x10];             // 0x10
    char aPart1B8[0x3F8 - 0x1B8];           // 0x1B8
    sub_0000000140ABBA10_Link tList;        // 0x3F8
    CRITICAL_SECTION tLock;                 // 0x408
};

struct sub_0000000140ABBC20_Obj;
void sub_0000000140ABBC20(sub_0000000140ABBC20_Obj* pThis);   // 0x0000000140ABBC20
struct Archive_140AC86A0
{
    ~Archive_140AC86A0();   // 0x0000000140AC86A0
};
void sub_0000000140ACCAD0(void* pPart);   // 0x0000000140ACCAD0

// 0x0000000140ABBA10
void sub_0000000140ABBA10(sub_0000000140ABBA10_Object* pObject)
{
    sub_0000000140ABBC20((sub_0000000140ABBC20_Obj*)pObject);
    DeleteCriticalSection(&pObject->tLock);

    sub_0000000140ABBA10_Link* pHead = &pObject->tList;
    sub_0000000140ABBA10_Link* pLink = pHead->pNext;
    while (pLink != pHead)
    {
        sub_0000000140ABBA10_Link* pNext = pLink->pNext;
        pLink->pNext = pLink;
        pLink->pPrev = pLink;
        pLink = pNext;
    }
    pHead->pPrev = pHead;
    pHead->pNext = pHead;

    ((Archive_140AC86A0*)(pObject->aPart1B8))->~Archive_140AC86A0();
    sub_0000000140ACCAD0(pObject->aPart10);
}
