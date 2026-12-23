import itertools
C=open('/home/claude/iblis-2r/queue/matched/1407E5650/candidate.cpp').read().replace('\nbool sub_00000001407E5650(','\nstatic __declspec(noinline) bool sub_00000001407E5650(').replace('#include <emmintrin.h>\n','').strip()
H='''#include <atomic>
#include <emmintrin.h>
extern "C" unsigned char _BitScanReverse(unsigned long* pIndex, unsigned long nMask);
#pragma intrinsic(_BitScanReverse)
struct Place_14108E850 {};
inline void* operator new(unsigned long long, void* pWhere, Place_14108E850) noexcept { return pWhere; }
typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268;   // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
// iblis: differs called the way the allocation hook is called (size, alignment, flags), since it stands in for the hook
extern int g_0000000141D38140;   // 0x0000000141D38140

'''+C+'''
__declspec(noalias) unsigned int sub_00000001407E73C0(const void* key, unsigned int len, unsigned int seed);   // 0x00000001407E73C0
struct Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
};
struct SharedRef_0000000140614050
{
    Shared_0000000140614050* pShared;
};
void sub_000000014061D0E0(SharedRef_0000000140614050* pRef, Shared_0000000140614050* pShared);   // 0x000000014061D0E0

// The length of a shared text, 0 for none.
__forceinline unsigned int Length_14108E850(const Text_1407E5650& t) { return t.pBlock ? t.pBlock->nFlags & 0x3FFFFFFF : 0; }
// The characters of a shared text, which are in place or elsewhere, or null for none.
__forceinline const char* Data_14108E850(const Text_1407E5650& t)
{
    const char* pText = nullptr;
    if (t.pBlock)
    {
        pText = t.pBlock->aStorage;
        if ((int)t.pBlock->nFlags < 0)
            pText = *(const char* const*)pText;
    }
    return pText;
}
__forceinline unsigned int Hash_14108E850(const Text_1407E5650& t)
{
    const unsigned int nLength = Length_14108E850(t);
    const char* pText = Data_14108E850(t);
    return sub_00000001407E73C0(pText, nLength, nLength);
}

// A text and its value, negative for an empty place.
struct Entry_14108E850
{
    Text_1407E5650 tKey;                    // 0x00
    int nValue;                             // 0x08

    __forceinline Entry_14108E850(const Entry_14108E850& t)
    {
        const TextBlock_1407E5650* pBlock = t.tKey.pBlock;
        tKey.pBlock = pBlock;
        // The original counts with lock inc [rax+8].
        if (pBlock)
            ++*(std::atomic<int>*)&((Shared_0000000140614050*)pBlock)->nRefs;
        nValue = t.nValue;
    }
};
extern const Entry_14108E850 g_0000000141D38360;   // 0x0000000141D38360

struct Array_000000014108E6A0;
void sub_000000014108E6A0(Array_000000014108E6A0* pArray);   // 0x000000014108E6A0

__forceinline void* Allocate_14108E850(unsigned long long nSize)
{
    if (!nSize)
        return nullptr;
    if (g_0000000141DE7268)
        return g_0000000141DE7268(nSize, 16, 0);
    return sub_00000001407E2F70(nSize, 16, 0);
}
__forceinline unsigned int Log2_14108E850(unsigned int n)
{
    unsigned long nBit;
    if (!_BitScanReverse(&nBit, n))
        nBit = 0xFFFFFFFF;
    return nBit;
}

// Places for texts and values, found by the text's hash.
struct Table_14108E850
{
    Entry_14108E850* pData;                 // 0x00
    unsigned int nPlaces;                   // 0x08: a power of two
    unsigned int nCount;                    // 0x0C

    __forceinline Table_14108E850() : pData(nullptr), nPlaces(0), nCount(0) {}
    __forceinline ~Table_14108E850() { sub_000000014108E6A0((Array_000000014108E6A0*)this); }
%s
};

// Makes room for nWanted places, putting every entry in its place again. False when there is no memory.
// 0x000000014108E850
bool sub_000000014108E850(Table_14108E850* pTable, unsigned int nWanted)
{
    Table_14108E850 tNew;
%s
}
'''
ALLOC='''    __forceinline bool Allocate(unsigned int nWanted)
    {
        if (nWanted <= nPlaces)
            return true;
        unsigned int n = nWanted;
        if (n & (n - 1))
            n = (unsigned int)(n + 1 != 0) << (Log2_14108E850(n) + 1);
        pData = (Entry_14108E850*)Allocate_14108E850((unsigned long long)n * 16);
        if (pData)
        {
            nPlaces = n;
            Entry_14108E850* p = pData;
            for (unsigned int i = 0; i < n; ++i, ++p)
                new (p, Place_14108E850()) Entry_14108E850(g_0000000141D38360);
        }
        return nPlaces >= nWanted;
    }
'''
INS='''    __forceinline unsigned int Insert(const Entry_14108E850& t)
    {
        const unsigned int nMask = nPlaces - 1;
        unsigned int i = Hash_14108E850(t.tKey) & nMask;
        for (unsigned int nStep = 0; pData[i].nValue >= 0;)
        {
            if (sub_00000001407E5650(t.tKey, pData[i].tKey))
                return i;
            ++nStep;
            i = (i + nStep) & nMask;
        }
        Entry_14108E850* p = &pData[i];
        sub_000000014061D0E0((SharedRef_0000000140614050*)&p->tKey, (Shared_0000000140614050*)t.tKey.pBlock);
        p->nValue = t.nValue;
        ++nCount;
        return i;
    }
'''
BODY='''    if (!tNew.Allocate(nWanted))
        return false;
    for (unsigned int i = 0; i < pTable->nPlaces; ++i)
    {
        const Entry_14108E850& t = pTable->pData[i];
        if (t.nValue >= 0)
        {
            if (tNew.Insert(t) == (unsigned int)g_0000000141D38140)
                return false;
        }
    }
%s    return true;
'''
SW={'a':'''    Entry_14108E850* pOld = pTable->pData;
    const unsigned int nOldPlaces = pTable->nPlaces;
    const unsigned int nOldCount = pTable->nCount;
    pTable->pData = tNew.pData;
    pTable->nPlaces = tNew.nPlaces;
    pTable->nCount = tNew.nCount;
    tNew.pData = pOld;
    tNew.nPlaces = nOldPlaces;
    tNew.nCount = nOldCount;
''','b':'''    Swap_14108E850(pTable->pData, tNew.pData);
    Swap_14108E850(pTable->nPlaces, tNew.nPlaces);
    Swap_14108E850(pTable->nCount, tNew.nCount);
''','c':'''    Swap_14108E850(tNew.pData, pTable->pData);
    Swap_14108E850(tNew.nCount, pTable->nCount);
    Swap_14108E850(tNew.nPlaces, pTable->nPlaces);
'''}
SWF='template<class T> __forceinline void Swap_14108E850(T& a, T& b)\n{\n    T t = a;\n    a = b;\n    b = t;\n}\n'
X={'0':INS,'1':INS.replace('        const unsigned int nMask = nPlaces - 1;\n        unsigned int i = Hash_14108E850(t.tKey) & nMask;','        const unsigned int nHash = Hash_14108E850(t.tKey);\n        const unsigned int nMask = nPlaces - 1;\n        unsigned int i = nHash & nMask;'),
'2':INS.replace('for (unsigned int nStep = 0; pData[i].nValue >= 0;)','unsigned int nStep = 0;\n        while (pData[i].nValue >= 0)')}
LO='            Entry_14108E850* p = pData;\n            for (unsigned int i = 0; i < n; ++i, ++p)\n                new (p, Place_14108E850())'
assert LO in ALLOC
Y={'0':ALLOC,'1':ALLOC.replace(LO,'            for (unsigned int i = 0; i < nPlaces; ++i)\n                new (pData + i, Place_14108E850())'),'2':ALLOC.replace(LO,'            for (unsigned int i = 0; i < n; ++i)\n                new (pData + i, Place_14108E850())')}
def gen():
    for na,ss,w,x,y,z in itertools.product((0,1),(0,1),SW,X,'02',(0,1)):
        s=H%(Y[y]+X[x],BODY%SW[w])
        if w!='a': s=s.replace('// Places for texts',SWF+'\n// Places for texts',1)
        if z: s=s.replace('        const Entry_14108E850& t = pTable->pData[i];\n        if (t.nValue >= 0)\n        {\n            if (tNew.Insert(t)','        if (pTable->pData[i].nValue >= 0)\n        {\n            if (tNew.Insert(pTable->pData[i])')
        if na: s=s.replace('void sub_000000014061D0E0(','__declspec(noalias) void sub_000000014061D0E0(')
        if ss: s=s.replace('    const TextBlock_1407E5650* pA = tA.pBlock;','    // non-original: each text is stored back to itself, which leaves no code\n    const_cast<Text_1407E5650&>(tA).pBlock = tA.pBlock;\n    const_cast<Text_1407E5650&>(tB).pBlock = tB.pBlock;\n    const TextBlock_1407E5650* pA = tA.pBlock;')
        yield w+x+y+str(z)+str(na)+str(ss),s
