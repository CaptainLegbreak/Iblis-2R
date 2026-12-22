extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedIncrement)

typedef void (*Free_000000014094B550)(void* pMemory, int nFlags);
extern Free_000000014094B550 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called with the same (pointer, flags) pair as the free hook; the extra flags argument is ignored

class RefObject_000000014094B550
{
public:
    virtual void Destroy(int nFlags);
    long volatile nRefCount;        // 0x08
    void Update();   // 0x000000014092ABE0
};

struct RefPtr_000000014094B550
{
    RefObject_000000014094B550* p;
    RefPtr_000000014094B550(RefObject_000000014094B550* pObject) : p(pObject)
    {
        if (p)
            _InterlockedIncrement(&p->nRefCount);
    }
    ~RefPtr_000000014094B550()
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

extern RefObject_000000014094B550* g_0000000141E2AED8;   // 0x0000000141E2AED8
// iblis: differs this unit's own view of the types; same registers and sizes

// 0x000000014094B550
bool sub_000000014094B550()
{
    RefPtr_000000014094B550 pObject(g_0000000141E2AED8);
    return [&]() -> bool
    {
        pObject.p->Update();
        return true;
    }();
}
