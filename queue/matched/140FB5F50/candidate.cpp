extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called with the same (pointer, flags) pair as the free hook; the extra flags argument is ignored

class RefObject_140FB5F50
{
public:
    virtual void Destroy(int nFlags);
    long volatile nRefCount;        // 0x08
};

struct Holder_140FB5F50
{
    RefObject_140FB5F50* pObject;

    void sub_0000000140FB5FB0();   // 0x0000000140FB5FB0
    void Release();
};

// 0x0000000140FB5F50
void Holder_140FB5F50::Release()
{
    sub_0000000140FB5FB0();
    RefObject_140FB5F50* pRef = pObject;
    if (pRef && _InterlockedExchangeAdd(&pRef->nRefCount, -1) == 1)
    {
        pRef->Destroy(0);
        if (g_0000000141DE7278)
        {
            g_0000000141DE7278(pRef, 0);
        }
        else
        {
            sub_00000001407E3030(pRef, 0);
        }
    }
}
