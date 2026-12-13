extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_00000001407EC470)(void* pMemory, int nFlags);
extern Free_00000001407EC470 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs the hook and this fallback are called with the same (pointer, 0) pair here; edx is zeroed for both

struct Counted_1409B2840
{
    virtual ~Counted_1409B2840();
    long volatile nRefs;            // 0x08
};

struct Handle_1409B2840
{
    Counted_1409B2840* pObject;     // 0x00
};

void sub_00000001409B2D60(Handle_1409B2840* pHandle);   // 0x00000001409B2D60

// 0x00000001409B2840
void sub_00000001409B2840(Handle_1409B2840* pHandle)
{
    sub_00000001409B2D60(pHandle);
    Counted_1409B2840* pObject = pHandle->pObject;
    if (pObject && _InterlockedExchangeAdd(&pObject->nRefs, -1) == 1)
    {
        pObject->~Counted_1409B2840();
        if (g_0000000141DE7278)
        {
            g_0000000141DE7278(pObject, 0);
        }
        else
        {
            sub_00000001407E3030(pObject, 0);
        }
    }
}
