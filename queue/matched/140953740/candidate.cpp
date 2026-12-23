extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs the fallback free is called the same way as the free hook, with a zero flag in edx

struct Shared_0000000140614050
{
    virtual void* Destroy(unsigned int nFlags);
    long volatile nRefs;             // 0x08
};

struct SharedRef_0000000140614050
{
    Shared_0000000140614050* pShared;   // 0x00

    SharedRef_0000000140614050(const SharedRef_0000000140614050& tOther);
    ~SharedRef_0000000140614050()
    {
        Shared_0000000140614050* p = pShared;
        if (p && _InterlockedExchangeAdd(&p->nRefs, -1) == 1)
        {
            p->Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(p, 0);
            else
                sub_00000001407E3030(p, 0);
        }
    }
};

void sub_000000014061D0E0(SharedRef_0000000140614050* pRef, Shared_0000000140614050* pShared);   // 0x000000014061D0E0

struct Connection_1409538C0
{
    void Disconnect();   // 0x00000001409538C0
    char aUnk00[8];
    SharedRef_0000000140614050 tRef;    // 0x08
};


// Constructor: builds the base, takes a reference to the shared object, then drops the reference it was passed
// (destroying and freeing the object when that was the last one).
// 0x0000000140953740
Connection_1409538C0* sub_0000000140953740(Connection_1409538C0* pThis, SharedRef_0000000140614050 tSource)
{
    pThis->Disconnect();
    sub_000000014061D0E0(&pThis->tRef, tSource.pShared);
    return pThis;
}
