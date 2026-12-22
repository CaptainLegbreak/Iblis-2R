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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Index_140536880
{
    char unk0x00[0x08];
    unsigned int** pPagesBegin;   // 0x08
    unsigned int** pPagesEnd;     // 0x10
};

struct Pool_140536880
{
    char unk0x00[0x20];
    Index_140536880* pIndex;      // 0x20
};

struct Registry_140536880
{
    Pool_140536880* pPoolsBegin;  // 0x00
    Pool_140536880* pPoolsEnd;    // 0x08
};

int sub_00000001401B5A80();   // 0x00000001401B5A80

int sub_00000001401B5AE0();   // 0x00000001401B5AE0

// The verified bodies of 0x00000001401B4DB0 and 0x00000001401B4E60, here because the caller was compiled knowing them (LTCG).
// 0x00000001401B4DB0
static __declspec(noinline) bool sub_00000001401B4DB0(Registry_140536880* pRegistry, unsigned int nHandle)
{
    unsigned long long nType = (unsigned int)sub_00000001401B5AE0();
    if (nType < (unsigned long long)(pRegistry->pPoolsEnd - pRegistry->pPoolsBegin))
    {
        Index_140536880* pIndex = pRegistry->pPoolsBegin[nType].pIndex;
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

// 0x00000001401B4E60
static __declspec(noinline) bool sub_00000001401B4E60(Registry_140536880* pRegistry, unsigned int nHandle)
{
    unsigned long long nType = (unsigned int)sub_00000001401B5A80();
    if (nType < (unsigned long long)(pRegistry->pPoolsEnd - pRegistry->pPoolsBegin))
    {
        Index_140536880* pIndex = pRegistry->pPoolsBegin[nType].pIndex;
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

int sub_00000001400AB7F0(const char* szName);   // 0x00000001400AB7F0
float sub_00000001400AC6E0(int nIndex);   // 0x00000001400AC6E0

struct Emitter_401B4880;
struct Source_401B4880;

// A string with a 0x9A-character buffer of its own; the capacity's top bit marks that buffer.
struct SoundName_401B4880
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10
    char aBuffer[0x9B];             // 0x18

    SoundName_401B4880(const Source_401B4880* pSource, const Emitter_401B4880* pEmitter);   // 0x00000001401AE790

    __forceinline ~SoundName_401B4880()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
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
// 0x00000001401B4880
bool sub_00000001401B4880(Registry_140536880* pRegistry, unsigned int nHandle, const Emitter_401B4880* pEmitter, const Source_401B4880* pSource, const Vector_401B4880& tOffset)
{
    if (sub_00000001401B4DB0(pRegistry, nHandle) || sub_00000001401B4E60(pRegistry, nHandle))
        return true;
    SoundName_401B4880 tName(pSource, pEmitter);
    const float fDistance = tOffset.Length();
    return fDistance > sub_00000001400AC6E0(sub_00000001400AB7F0((const char*)tName.pData)) * 3.5f;
}
