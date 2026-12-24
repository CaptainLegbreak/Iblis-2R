extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedIncrement)

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called with the same (pointer, flags) pair as the free hook; the extra flags argument is ignored

class RefObject_000000014152BCA0
{
public:
    virtual void Destroy(int nFlags);
    long volatile nRefCount;        // 0x08
    void Update();   // 0x00000001408B9610
};

struct RefPtr_00000001408D9C20
{
    RefObject_000000014152BCA0* p;
    RefPtr_00000001408D9C20(RefObject_000000014152BCA0* pObject) : p(pObject)
    {
        if (p)
            _InterlockedIncrement(&p->nRefCount);
    }
    ~RefPtr_00000001408D9C20()
    {
        if (p && _InterlockedExchangeAdd(&p->nRefCount, -1) == 1)
        {
            p->Destroy(0);
            if (g_0000000141CF8068)
                g_0000000141CF8068(p, 0);
            else
                sub_0000000140771F10(p, 0);
        }
    }
};

extern RefObject_000000014152BCA0* g_0000000141D3BC28;   // 0x0000000141D3BC28

// 0x00000001408D9C20
bool sub_00000001408D9C20()
{
    RefPtr_00000001408D9C20 pObject(g_0000000141D3BC28);
    return [&]() -> bool
    {
        pObject.p->Update();
        return true;
    }();
}
