extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
extern "C" long _InterlockedExchange(long volatile* pDest, long nValue);
#pragma intrinsic(_InterlockedCompareExchange, _InterlockedExchange)
extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma function(memcpy)

struct Blob_1400CCC30
{
    void* p00;
    char* pData;                                   // 0x08
    unsigned int nSize;                            // 0x10
};

struct Slot_1400CCC30
{
    void* p00;
    char* pData;                                   // 0x08
    unsigned int nSize;                            // 0x10
    char pad14[0x04];
    volatile long nState;                          // 0x18: 1 ready, 2 writing, 3 done
};

struct Buffer;
struct Text_1400CCA10;
void sub_00000001400CCA10(Text_1400CCA10* pText, unsigned int nSize);   // 0x00000001400CCA10

struct Writer_1400CCC30
{
    void* p00;
    Slot_1400CCC30* pSlot;                         // 0x08
};

// Claims a ready slot; in mode 3 resizes it and copies the blob in, then marks the slot done.
// 0x00000001400CCC30
void sub_00000001400CCC30(Writer_1400CCC30* pWriter, Blob_1400CCC30** ppBlob, int* pMode)
{
    int nMode = *pMode;
    Slot_1400CCC30* pSlot = pWriter->pSlot;
    if (_InterlockedCompareExchange(&pSlot->nState, 2, 1) == 1)
    {
        if (nMode == 3)
        {
            sub_00000001400CCA10((Text_1400CCA10*)(reinterpret_cast<Buffer*>(pWriter->pSlot)), (*ppBlob)->nSize);
            memcpy(pWriter->pSlot->pData, (*ppBlob)->pData, pWriter->pSlot->nSize);
        }
        _InterlockedExchange(&pWriter->pSlot->nState, 3);
    }
}
