extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedIncrement)

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

class RefObject_000000014152BCA0
{
public:
    virtual void Destroy(int nFlags);
    long volatile nRefCount;        // 0x08

    void AddRef()
    {
        _InterlockedIncrement(&nRefCount);
    }

    void Release()
    {
        if (_InterlockedExchangeAdd(&nRefCount, -1) == 1)
        {
            Destroy(0);
            if (g_0000000141CF8068)
                g_0000000141CF8068(this, 0);
            else
                sub_0000000140771F10(this, 0);
        }
    }
};

extern RefObject_000000014152BCA0* g_0000000141D3BC28;   // 0x0000000141D3BC28

// Holds one reference to a shared object; the last release destroys and frees it.
struct RefPtr_140E78F50
{
    RefObject_000000014152BCA0* pObject;            // 0x00

    RefPtr_140E78F50(RefObject_000000014152BCA0* pOther)
        : pObject(pOther)
    {
        if (pObject)
            pObject->AddRef();
    }

    RefPtr_140E78F50(const RefPtr_140E78F50& other)
        : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }

    ~RefPtr_140E78F50()
    {
        if (pObject)
            pObject->Release();
    }
};

struct Target_140ECCE00
{
    bool sub_0000000140ECCE00(int nIndex, RefPtr_140E78F50 tObject);   // 0x0000000140ECCE00
};

struct Owner_140E78F50
{
    char _unk0x0[0x178];
    Target_140ECCE00 tTarget;                        // 0x178
};

// 0x0000000140E78F50
bool sub_0000000140E78F50(Owner_140E78F50* pOwner)
{
    RefPtr_140E78F50 tObject(g_0000000141D3BC28);
    bool bResult = pOwner->tTarget.sub_0000000140ECCE00(-1, tObject);
    return bResult;
}
