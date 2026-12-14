extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)

class IAllocator_1406577E0
{
public:
    virtual void vfunc0();
    virtual void* Alloc(unsigned long long nSize, int nAlignment);
    virtual void vfunc2();
    virtual void vfunc3();
    virtual void Free(void* pMemory);
};

extern char g_0000000141A87F18[];   // 0x0000000141A87F18

struct Buffer_1406577E0
{
    char unk0x00[0x10];
    void* pData;                            // 0x10
};

// Replaces the buffer with a new allocation of nSize bytes and copies pSource into it.
// 0x00000001406577E0
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize)
{
    // the allocator is declared opaque so the virtual call is not devirtualized
    IAllocator_1406577E0* pAllocator = reinterpret_cast<IAllocator_1406577E0*>(g_0000000141A87F18);
    void* pNew = pAllocator->Alloc(nSize, 1);
    void* pOld = pBuffer->pData;
    pBuffer->pData = pNew;
    if (pOld)
        pAllocator->Free(pOld);
    memcpy(pBuffer->pData, pSource, nSize);
}
