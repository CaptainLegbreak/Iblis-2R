#include <xmmintrin.h>

extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)

struct IAllocator_415AEB00;
struct IAllocatorVtbl_85FD60
{
    void* pSlots[4];
    void (*Free)(IAllocator_415AEB00* pThis, void* pMemory);
};
struct IAllocator_415AEB00
{
    IAllocatorVtbl_85FD60* pVtbl;
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Index_1404C7FE0
{
    char unk0x00[0x08];
    unsigned int** pPagesBegin;   // 0x08
    unsigned int** pPagesEnd;     // 0x10
};

struct Pool_1404C7FE0
{
    char unk0x00[0x20];
    Index_1404C7FE0* pIndex;      // 0x20
};

struct Registry_1404C7FE0
{
    Pool_1404C7FE0* pPoolsBegin;  // 0x00
    Pool_1404C7FE0* pPoolsEnd;    // 0x08
};

int sub_0000000140178130();   // 0x0000000140178130

int sub_0000000140178190();   // 0x0000000140178190

// The verified bodies of 0x0000000140177460 and 0x0000000140177510, here because the caller was compiled knowing them (LTCG).
// 0x0000000140177460
static __declspec(noinline) bool sub_0000000140177460(Registry_1404C7FE0* pRegistry, unsigned int nHandle)
{
    unsigned long long nType = (unsigned int)sub_0000000140178190();
    if (nType < (unsigned long long)(pRegistry->pPoolsEnd - pRegistry->pPoolsBegin))
    {
        Index_1404C7FE0* pIndex = pRegistry->pPoolsBegin[nType].pIndex;
        if (pIndex)
        {
            const unsigned long long nPage = (nHandle >> 8) & 0xFFF;
            if (nPage < (unsigned long long)(pIndex->pPagesEnd - pIndex->pPagesBegin))
            {
                const unsigned int* pSlots = pIndex->pPagesBegin[nPage];
                if (pSlots && (pSlots[nHandle & 0xFF] & 0xFFFFF) != 0xFFFFF)
                    return true;
            }
        }
    }
    return false;
}

// 0x0000000140177510
static __declspec(noinline) bool sub_0000000140177510(Registry_1404C7FE0* pRegistry, unsigned int nHandle)
{
    unsigned long long nType = (unsigned int)sub_0000000140178130();
    if (nType < (unsigned long long)(pRegistry->pPoolsEnd - pRegistry->pPoolsBegin))
    {
        Index_1404C7FE0* pIndex = pRegistry->pPoolsBegin[nType].pIndex;
        if (pIndex)
        {
            const unsigned long long nPage = (nHandle >> 8) & 0xFFF;
            if (nPage < (unsigned long long)(pIndex->pPagesEnd - pIndex->pPagesBegin))
            {
                const unsigned int* pSlots = pIndex->pPagesBegin[nPage];
                if (pSlots && (pSlots[nHandle & 0xFF] & 0xFFFFF) != 0xFFFFF)
                    return true;
            }
        }
    }
    return false;
}

int sub_000000014009AA70(const char* szName);   // 0x000000014009AA70
float sub_000000014009B960(int nIndex);   // 0x000000014009B960

struct Emitter_401B4880;
struct Source_401B4880;

// A string with a 0x9A-character buffer of its own; the capacity's top bit marks that buffer.
struct SoundName_401B4880
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10
    char aBuffer[0x9B];             // 0x18

    SoundName_401B4880(const Source_401B4880* pSource, const Emitter_401B4880* pEmitter);   // 0x0000000140170E40

    __forceinline ~SoundName_401B4880()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
            pAllocator->pVtbl->Free(pAllocator, p);
        }
    }
};

struct Vector_401B4880
{
    float x;
    float y;
    float z;

    float Length() const { return _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(x * x + y * y + z * z))); }
};

// Whether the sound at tOffset from the listener may be dropped: its entity already has one, or it is farther away than three and a
// half times the sound's radius.
// 0x0000000140176F30
bool sub_0000000140176F30(Registry_1404C7FE0* pRegistry, unsigned int nHandle, const Emitter_401B4880* pEmitter, const Source_401B4880* pSource, const Vector_401B4880& tOffset)
{
    if (sub_0000000140177460(pRegistry, nHandle) || sub_0000000140177510(pRegistry, nHandle))
        return true;
    SoundName_401B4880 tName(pSource, pEmitter);
    const float fDistance = tOffset.Length();
    return fDistance > sub_000000014009B960(sub_000000014009AA70((const char*)tName.pData)) * 3.5f;
}
