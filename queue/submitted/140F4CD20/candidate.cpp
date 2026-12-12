// Drops the 32-bit counter at +0x1C0 atomically after a full memory fence.
extern "C" void _mm_mfence(void);
extern "C" long _InterlockedDecrement(long volatile* pnValue);

struct sub_0000000140F4CD20_Object
{
    char unk0x000[0x1C0];
    volatile long nCount;           // +0x1C0
};

// 0x0000000140F4CD20
void sub_0000000140F4CD20(sub_0000000140F4CD20_Object* pObject)
{
    _mm_mfence();
    _InterlockedDecrement(&pObject->nCount);
}
