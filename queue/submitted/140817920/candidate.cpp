typedef void (*Free_0000000140614050)(void*, int);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs the default free function takes the memory and flags of the free hook, as 496 matched units declare it
extern "C" long _InterlockedIncrement(long volatile*);
extern "C" long _InterlockedExchangeAdd(long volatile*, long);
#pragma intrinsic(_InterlockedIncrement, _InterlockedExchangeAdd)

struct Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
};
struct SharedRef_0000000140614050
{
    Shared_0000000140614050* pShared;       // 0x00

    explicit SharedRef_0000000140614050(int) {}
    SharedRef_0000000140614050(const SharedRef_0000000140614050& tOther)
    {
        if (tOther.pShared)
            _InterlockedIncrement(&tOther.pShared->nRefs);
        pShared = tOther.pShared;
    }
    ~SharedRef_0000000140614050()
    {
        if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
        {
            Shared_0000000140614050* p = pShared;
            p->Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(p, 0);
            else
                sub_00000001407E3030(p, 0);
        }
    }
};

__declspec(noalias) void sub_000000014061D0E0(SharedRef_0000000140614050* pRef, Shared_0000000140614050* pShared);   // 0x000000014061D0E0
__declspec(noalias) SharedRef_0000000140614050* sub_00000001407E4980(SharedRef_0000000140614050* pString, const char* pText, int nLength);   // 0x00000001407E4980
// iblis: differs returns the address of the text pointer it fills; other callers read it from rax

struct TextView_140817920
{
    const char* pText;                      // 0x00
    unsigned int nLength;                   // 0x08

    TextView_140817920() : pText(nullptr), nLength(0) {}
};
__declspec(noalias) unsigned int sub_0000000140817A50(const char* pText, unsigned int nLength, unsigned int nType, TextView_140817920* pView, unsigned int* pFlags);   // 0x0000000140817A50

// Reads a quoted text and puts it in *pValue. Returns the number of characters read, 0 on an error.
// 0x0000000140817920
unsigned int sub_0000000140817920(const char* pText, unsigned int nLength, unsigned int nType, SharedRef_0000000140614050* pValue, unsigned int* pFlags)
{
    TextView_140817920 tView;
    const unsigned int nRead = sub_0000000140817A50(pText, nLength, 0, &tView, pFlags);
    if (!nRead)
        return 0;
    SharedRef_0000000140614050 tNew(0);
    sub_00000001407E4980(&tNew, tView.pText, tView.nLength);
    if (tNew.pShared)
    {
        SharedRef_0000000140614050 tOld(tNew);
        Shared_0000000140614050* p = pValue->pShared;
        pValue->pShared = tOld.pShared;
        tOld.pShared = p;
        sub_000000014061D0E0(&tOld, nullptr);
    }
    return nRead;
}
