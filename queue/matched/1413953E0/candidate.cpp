// Source by chat 2r-whbo (claude), released as a near miss; it matches since match.py learned more of what link-time code generation does.
// Feeds a block through the stream's codec under its lock: copies it into the codec's input, then drains the codec in
// 0x2000-byte chunks to the stream's output callback until it produces nothing more. False when there is no codec,
// the block does not fit, or the codec fails.

struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* pSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* pSection);
extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)

struct Codec_1413953E0
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03(); virtual void Slot04();
    virtual bool Process(void* pOut, unsigned long long* pSize);        // 0x28
    virtual void Slot06(); virtual void Slot07(); virtual void Slot08();
    virtual void* InputBuffer();                                        // 0x48
    virtual unsigned long long InputCapacity();                         // 0x50
    virtual void SetInput(unsigned long long nSize);                    // 0x58
};

struct Callback_1413953E0
{
    virtual void Slot00();
    virtual void Invoke(const void** ppData, unsigned long long* pSize);   // 0x08
};

// Bit 0 set: the slot holds a heap pointer; clear: the callable lives in the slot itself.
struct CallbackSlot_1413953E0
{
    unsigned long long nValue;

    Callback_1413953E0* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (Callback_1413953E0*)(nValue & ~1ull) : (Callback_1413953E0*)this;
    }
};

struct Stream_1413953E0
{
    CallbackSlot_1413953E0 tOutput;         // 0x000
    char pad008[0x1B0];
    Codec_1413953E0* pCodec;                // 0x1B8
    char pad1C0[0x08];
    char aLock[0x28];                       // 0x1C8 (critical section)

    bool sub_00000001413953E0(const void* pData, unsigned long long nSize);
};

// 0x00000001413953E0
bool Stream_1413953E0::sub_00000001413953E0(const void* pData, unsigned long long nSize)
{
    _RTL_CRITICAL_SECTION* pLock = (_RTL_CRITICAL_SECTION*)aLock;
    EnterCriticalSection(pLock);
    bool bResult;
    if (!pCodec || nSize > pCodec->InputCapacity())
        bResult = false;
    else
    {
        memcpy(pCodec->InputBuffer(), pData, nSize);
        pCodec->SetInput(nSize);
        unsigned char aChunk[0x2000];
        unsigned long long nProduced;
        do
        {
            nProduced = 0x2000;
            if (!pCodec->Process(aChunk, &nProduced))
            {
                bResult = false;
                goto Done;
            }
            if (nProduced)
            {
                unsigned long long nCount = nProduced;
                const void* pChunk = aChunk;
                tOutput.Get()->Invoke(&pChunk, &nCount);
            }
        } while (nProduced != 0);
        bResult = true;
    }
Done:
    LeaveCriticalSection(pLock);
    return bResult;
}
