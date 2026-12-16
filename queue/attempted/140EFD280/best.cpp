extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedIncrement)

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

class RefObject_00000001415BA440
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
            if (g_0000000141DE7278)
                g_0000000141DE7278(this, 0);
            else
                sub_00000001407E3030(this, 0);
        }
    }
};

extern RefObject_00000001415BA440* g_0000000141E2AED8;   // 0x0000000141E2AED8

// Holds one reference to a shared object; the last release destroys and frees it.
struct RefPtr_140EFD280
{
    RefObject_00000001415BA440* pObject;            // 0x00

    RefPtr_140EFD280(RefObject_00000001415BA440* pOther)
        : pObject(pOther)
    {
        if (pObject)
            pObject->AddRef();
    }

    RefPtr_140EFD280(const RefPtr_140EFD280& other)
        : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }

    ~RefPtr_140EFD280()
    {
        if (pObject)
            pObject->Release();
    }
};

struct Target_140F51130
{
    bool sub_0000000140F51130(int nIndex, RefPtr_140EFD280 tObject);   // 0x0000000140F51130
};

struct Owner_140EFD280
{
    char _unk0x0[0x178];
    Target_140F51130 tTarget;                        // 0x178
};

// 0x0000000140EFD280
bool sub_0000000140EFD280(Owner_140EFD280* pOwner)
{
    RefPtr_140EFD280 tObject(g_0000000141E2AED8);
    bool bResult = pOwner->tTarget.sub_0000000140F51130(-1, tObject);
    return bResult;
}
