extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedIncrement)

typedef void (*Free_0000000140953530)(void* pMemory, int nFlags);
extern Free_0000000140953530 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called with the same (pointer, flags) pair as the free hook; the extra flags argument is ignored

class RefObject_0000000140953530
{
public:
    virtual void Destroy(int nFlags);
    long volatile nRefCount;        // 0x08
};

struct RefPtr_0000000140953530
{
    RefObject_0000000140953530* p;
    RefPtr_0000000140953530(RefObject_0000000140953530* pObject) : p(pObject)
    {
        if (p)
            _InterlockedIncrement(&p->nRefCount);
    }
    RefPtr_0000000140953530(const RefPtr_0000000140953530& other) : p(other.p)
    {
        if (p)
            _InterlockedIncrement(&p->nRefCount);
    }
    ~RefPtr_0000000140953530()
    {
        if (p && _InterlockedExchangeAdd(&p->nRefCount, -1) == 1)
        {
            p->Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(p, 0);
            else
                sub_00000001407E3030(p, 0);
        }
    }
};

void sub_0000000140F05150(RefObject_0000000140953530* pObject, bool bValue);   // 0x0000000140F05150

struct Owner_0000000140953530
{
    char pad00[0x18];
    RefPtr_0000000140953530 pObject;       // 0x18
    char pad20[0x14];
    bool bValue;                           // 0x34
};

// 0x0000000140953530
void sub_0000000140953530(Owner_0000000140953530* pThis, bool bValue)
{
    // non-original: a lambda around the body; the original probably inlined a helper here
    [&]() -> void
    {
        pThis->bValue = bValue;
        if (pThis->pObject.p)
        {
            RefPtr_0000000140953530 pObject(pThis->pObject);
            sub_0000000140F05150(pObject.p, pThis->bValue);
        }
    }();
}
