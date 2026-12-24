typedef void (*Free_00000001405A5060)(void*, int);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs the default free function takes the memory and flags of the free hook, as 496 matched units declare it
extern "C" long _InterlockedIncrement(long volatile*);
extern "C" long _InterlockedExchangeAdd(long volatile*, long);
#pragma intrinsic(_InterlockedIncrement, _InterlockedExchangeAdd)

struct Shared_00000001405A5060
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
};
struct SharedRef_00000001405A5060
{
    Shared_00000001405A5060* pShared;       // 0x00

    explicit SharedRef_00000001405A5060(int) {}
    SharedRef_00000001405A5060(const SharedRef_00000001405A5060& tOther)
    {
        if (tOther.pShared)
            _InterlockedIncrement(&tOther.pShared->nRefs);
        pShared = tOther.pShared;
    }
    ~SharedRef_00000001405A5060()
    {
        if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
        {
            Shared_00000001405A5060* p = pShared;
            p->Destroy(0);
            if (g_0000000141CF8068)
                g_0000000141CF8068(p, 0);
            else
                sub_0000000140771F10(p, 0);
        }
    }
};

__declspec(noalias) void sub_00000001405AD780(SharedRef_00000001405A5060* pRef, Shared_00000001405A5060* pShared);   // 0x00000001405AD780
__declspec(noalias) SharedRef_00000001405A5060* sub_0000000140773860(SharedRef_00000001405A5060* pString, const char* pText, int nLength);   // 0x0000000140773860
// iblis: differs returns the address of the text pointer it fills; other callers read it from rax

struct TextView_1407A6800
{
    const char* pText;                      // 0x00
    unsigned int nLength;                   // 0x08

    TextView_1407A6800() : pText(nullptr), nLength(0) {}
};
__declspec(noalias) unsigned int sub_00000001407A6930(const char* pText, unsigned int nLength, unsigned int nType, TextView_1407A6800* pView, unsigned int* pFlags);   // 0x00000001407A6930

// Reads a quoted text and puts it in *pValue. Returns the number of characters read, 0 on an error.
// 0x00000001407A6800
unsigned int sub_00000001407A6800(const char* pText, unsigned int nLength, unsigned int nType, SharedRef_00000001405A5060* pValue, unsigned int* pFlags)
{
    TextView_1407A6800 tView;
    const unsigned int nRead = sub_00000001407A6930(pText, nLength, 0, &tView, pFlags);
    if (!nRead)
        return 0;
    SharedRef_00000001405A5060 tNew(0);
    sub_0000000140773860(&tNew, tView.pText, tView.nLength);
    if (tNew.pShared)
    {
        SharedRef_00000001405A5060 tOld(tNew);
        Shared_00000001405A5060* p = pValue->pShared;
        pValue->pShared = tOld.pShared;
        tOld.pShared = p;
        sub_00000001405AD780(&tOld, nullptr);
    }
    return nRead;
}
