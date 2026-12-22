struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
void sub_0000000140BC8180(void* pList, char* pObject);   // 0x0000000140BC8180
unsigned int sub_0000000140B616D0(void* pTable, void* pEvent, int* pValue, int nMode);   // 0x0000000140B616D0

// Maps an item group to its display category.
// Internal here: the link knew which registers it leaves alone.
// 0x0000000140B31BB0
static __declspec(noinline) unsigned char sub_0000000140B31BB0(unsigned int nGroup)
{
    switch (nGroup)
    {
    case 0:
        return 0;
    case 2:
        return 6;
    case 3:
        return 7;
    case 4:
    case 10:
        return 3;
    case 5:
        return 5;
    case 7:
        return 10;
    case 9:
        return 11;
    case 12:
        return 9;
    case 13:
        return 15;
    case 15:
        return 2;
    case 21:
        return 12;
    case 11:
        return 16;
    case 23:
        return 18;
    default:
        return 1;
    }
}

struct Manager_140B3FB40
{
    char unk0x00[0xF0];
    char aTable[0x10];                      // 0xF0
};
struct Queue_140B3FB40
{
    char aList[0xA0 - 0x08];                // 0x00
    _RTL_SRWLOCK tLock;                     // 0x98

    void Add(void* pItem)
    {
        AcquireSRWLockExclusive(&tLock);
        sub_0000000140BC8180(aList, reinterpret_cast<char*>(pItem));
        ReleaseSRWLockExclusive(&tLock);
    }
};
struct Owner_140B3FB40
{
    void* pVtbl;                            // 0x00
    Queue_140B3FB40 tFinished;              // 0x08
    Manager_140B3FB40* pManager;            // 0xA8
};
struct Request_140B3FB40
{
    Owner_140B3FB40* pOwner;                // 0x00
    void (*pfnDone)(void* pContext, unsigned char bResult);   // 0x08
    void* pContext;                         // 0x10
};

inline unsigned int Apply(Manager_140B3FB40* pManager, void* pEvent)
{
    int nValue = 0;
    return sub_0000000140B616D0(pManager->aTable, pEvent, &nValue, 0);
}

// Finishes a request: applies its event, tells the caller how it went, and puts the request on the owner's finished list.
struct Arg2_L { void* v; };   // non-original wrapper of one argument
// 0x0000000140B3FB40
void sub_0000000140B3FB40(Request_140B3FB40* pRequest, void* pUnused, Arg2_L a2_L)
{
    const unsigned int nResult = Apply(pRequest->pOwner->pManager, a2_L.v);
    if (void (*pfnDone)(void*, unsigned char) = pRequest->pfnDone)
        pfnDone(pRequest->pContext, sub_0000000140B31BB0(nResult));
    pRequest->pOwner->tFinished.Add(pRequest);
}
