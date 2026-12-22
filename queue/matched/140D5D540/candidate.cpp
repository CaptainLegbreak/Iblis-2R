// Reads a window's size through a weak handle: while the device is not ready (virtual slot 54) the cached size is
// returned and the call reports false; otherwise the size is queried (0x140D809D0) and cached on success.
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
// std::atomic as the compiler sees it: a plain access and a barrier the compiler may not move memory accesses across.
template<class T> struct Atomic
{
    T tValue;

    __forceinline operator T() const
    {
        _ReadWriteBarrier();
        const T t = tValue;
        _ReadWriteBarrier();
        return t;
    }
    __forceinline T operator=(T t)
    {
        _ReadWriteBarrier();
        tValue = t;
        _ReadWriteBarrier();
        return t;
    }
    __forceinline T volatile* operator&() { return &tValue; }
    __forceinline T const volatile* operator&() const { return &tValue; }
};
struct Window_140D5D540
{
    unsigned long long nHandle;             // 0x00
    char pad_0008[0x64 - 0x08];
    int nWidth;                             // 0x64
    int nHeight;                            // 0x68
};

struct Counter_140D5D540
{
    char pad_0000[0x8];                     // 0x00
    Atomic<int> nCount;                    // 0x08
};

struct Block_140D5D540
{
    char pad_0000[0x8];                     // 0x00
    Counter_140D5D540* pCounter;            // 0x08
    Window_140D5D540* pTarget;              // 0x10
};

struct Handle_140D5D540
{
    Block_140D5D540* pBlock;                // 0x00
};

inline bool IsExpired_140D5D540(Block_140D5D540* pBlock)
{
    return pBlock->pCounter ? pBlock->pCounter->nCount == 0 : true;
}

int sub_0000000140D809D0(unsigned long long nHandle, int* pFirst, int* pSecond);   // 0x0000000140D809D0

struct Device_140D5D540
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03(); virtual void Slot04();
    virtual void Slot05(); virtual void Slot06(); virtual void Slot07(); virtual void Slot08(); virtual void Slot09();
    virtual void Slot10(); virtual void Slot11(); virtual void Slot12(); virtual void Slot13(); virtual void Slot14();
    virtual void Slot15(); virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20(); virtual void Slot21(); virtual void Slot22(); virtual void Slot23(); virtual void Slot24();
    virtual void Slot25(); virtual void Slot26(); virtual void Slot27(); virtual void Slot28(); virtual void Slot29();
    virtual void Slot30(); virtual void Slot31(); virtual void Slot32(); virtual void Slot33(); virtual void Slot34();
    virtual void Slot35(); virtual void Slot36(); virtual void Slot37(); virtual void Slot38(); virtual void Slot39();
    virtual void Slot40(); virtual void Slot41(); virtual void Slot42(); virtual void Slot43(); virtual void Slot44();
    virtual void Slot45(); virtual void Slot46(); virtual void Slot47(); virtual void Slot48(); virtual void Slot49();
    virtual void Slot50(); virtual void Slot51(); virtual void Slot52(); virtual void Slot53();
    virtual bool IsReady(Handle_140D5D540* pHandle);   // slot 54

    bool GetSize(Handle_140D5D540* pHandle, int* pWidth, int* pHeight);
};

// 0x0000000140D5D540
bool Device_140D5D540::GetSize(Handle_140D5D540* pHandle, int* pWidth, int* pHeight)
{
    if (!pHandle->pBlock || IsExpired_140D5D540(pHandle->pBlock))
        return false;
    Window_140D5D540* pWindow = pHandle->pBlock->pTarget;
    if (!pWindow)
        return false;
    bool bResult = false;
    if (!IsReady(pHandle))
    {
        *pWidth = pWindow->nWidth;
        *pHeight = pWindow->nHeight;
    }
    else
    {
        int nError = sub_0000000140D809D0(pWindow->nHandle, pWidth, pHeight);
        if (nError == 0)
        {
            pWindow->nWidth = *pWidth;
            pWindow->nHeight = *pHeight;
        }
        bResult = nError == 0;
    }
    return bResult;
}
