#include <cstring>

// A bit array whose words live inline unless the top bit of nWords says they were moved to the heap.
struct ProcessorBits_1407FE260
{
    int nWords;                     // 0x00
    char pad04[4];
    union
    {
        unsigned int* pHeap;        // 0x08
        char aInline[8];            // 0x08
    };

    const unsigned int* GetWords() const
    {
        if (nWords < 0)
        {
            return pHeap;
        }
        return reinterpret_cast<const unsigned int*>(((unsigned long long)aInline + 3) & ~3ull);
    }

    bool IsSet(unsigned int nBit) const
    {
        unsigned int nWord = nBit >> 5;
        if (nWord >= (unsigned int)(nWords & 0x7FFFFFFF))
        {
            return false;
        }
        return (GetWords()[nWord] & (1u << (nBit & 31))) != 0;
    }
};

struct ProcessorRange_1407FE260
{
    unsigned short nFirst;
    unsigned short nLast;
};

struct ProcessorSet_1407FE260
{
    unsigned int nCount;            // 0x00
    ProcessorRange_1407FE260 tRange;    // 0x04
    ProcessorBits_1407FE260 tBits;  // 0x08
};

struct GroupAffinity_1407FE260
{
    unsigned long long nMask;
    unsigned short nGroup;
    unsigned short aReserved[3];
};

typedef unsigned long (__stdcall* GetActiveProcessorCount_t)(unsigned short nGroup);
typedef int (__stdcall* SetThreadGroupAffinity_t)(void* hThread, const GroupAffinity_1407FE260* pAffinity, GroupAffinity_1407FE260* pPrevious);

extern "C" __declspec(dllimport) unsigned long long __stdcall SetThreadAffinityMask(void* hThread, unsigned long long nMask);
extern "C" __declspec(dllimport) unsigned long __stdcall SetThreadIdealProcessor(void* hThread, unsigned long nProcessor);
extern "C" __declspec(dllimport) int __stdcall SwitchToThread();

extern GetActiveProcessorCount_t g_0000000141DEA0A0;   // 0x0000000141DEA0A0
extern SetThreadGroupAffinity_t g_0000000141DEA088;    // 0x0000000141DEA088

inline unsigned long GetActiveProcessorCount_1407FE260( unsigned short const& nGroup)
{
    GetActiveProcessorCount_t pfnGetActiveProcessorCount = g_0000000141DEA0A0;
    return pfnGetActiveProcessorCount(nGroup);
}

inline int SetThreadGroupAffinity_1407FE260(void* hThread, const GroupAffinity_1407FE260* pAffinity, GroupAffinity_1407FE260* pPrevious)
{
    SetThreadGroupAffinity_t pfnSetThreadGroupAffinity = g_0000000141DEA088;
    return pfnSetThreadGroupAffinity(hThread, pAffinity, pPrevious);
}

// Moves the thread onto the processors in the set. With processor groups (Windows 7 and later) the first processor
// picks the group and the set is translated into that group's mask; otherwise the first 64 processors of the set
// make the affinity mask, and a single processor also becomes the thread's ideal processor.
// 0x00000001407FE260
bool sub_00000001407FE260(void* hThread, const ProcessorSet_1407FE260* pSet)
{
    if (!pSet->nCount)
    {
        return false;
    }

    bool bResult;
    ProcessorRange_1407FE260 tRange = pSet->tRange;
    if (g_0000000141DEA0A0)
    {
        unsigned int nFirst = tRange.nFirst;
        unsigned int nLast = tRange.nLast;
        GroupAffinity_1407FE260 tAffinity = {};
        unsigned int nOffset = 0;
        for (;;)
        {
            unsigned int nGroupCount = GetActiveProcessorCount_1407FE260(tAffinity.nGroup);
            if (nFirst - nOffset < nGroupCount)
            {
                break;
            }
            nOffset += nGroupCount;
            ++tAffinity.nGroup;
        }

        for (unsigned int i = nFirst; i <= nLast; ++i)
        {
            if (pSet->tBits.IsSet(i))
            {
                tAffinity.nMask |= 1ull << (i - nOffset);
            }
        }

        bResult = SetThreadGroupAffinity_1407FE260(hThread, &tAffinity, nullptr) != 0;
    }
    else
    {
        unsigned int nFirst = tRange.nFirst;
        unsigned long long nMask = 0;
        unsigned int nFound = 0;
        for (unsigned int i = nFirst; nFound < pSet->nCount && i < 64; ++i)
        {
            if (pSet->tBits.IsSet(i))
            {
                nMask |= 1ull << i;
                ++nFound;
            }
        }

        bResult = SetThreadAffinityMask(hThread, nMask) != 0;
        if (pSet->nCount == 1)
        {
            SetThreadIdealProcessor(hThread, pSet->tRange.nFirst);
        }
    }

    if (bResult)
    {
        SwitchToThread();
    }
    return bResult;
}
