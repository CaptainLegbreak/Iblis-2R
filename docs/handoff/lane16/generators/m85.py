import itertools
C=open('/home/claude/iblis-2r/queue/matched/140774530/candidate.cpp').read().replace('\nbool sub_0000000140774530(','\nstatic __declspec(noinline) bool sub_0000000140774530(').replace('#include <emmintrin.h>\n','').strip()
H='''#include <atomic>
#include <emmintrin.h>
extern "C" unsigned char _BitScanReverse(unsigned long* pIndex, unsigned long nMask);
#pragma intrinsic(_BitScanReverse)
struct Place_14100A580 {};
inline void* operator new(unsigned long long, void* pWhere, Place_14100A580) noexcept { return pWhere; }
typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140772820 g_0000000141CF8060;   // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50
// iblis: differs called the way the allocation hook is called (size, alignment, flags), since it stands in for the hook
extern int g_0000000141C48F60;   // 0x0000000141C48F60

'''+C+'''
__declspec(noalias) unsigned int sub_00000001407762A0(const void* key, unsigned int len, unsigned int seed);   // 0x00000001407762A0
struct Shared_00000001405A5060
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
};
struct SharedRef_00000001405A5060
{
    Shared_00000001405A5060* pShared;
};
void sub_00000001405AD780(SharedRef_00000001405A5060* pRef, Shared_00000001405A5060* pShared);   // 0x00000001405AD780

// The length of a shared text, 0 for none.
__forceinline unsigned int Length_14100A580(const Text_140774530& t) { return t.pBlock ? t.pBlock->nFlags & 0x3FFFFFFF : 0; }
// The characters of a shared text, which are in place or elsewhere, or null for none.
__forceinline const char* Data_14100A580(const Text_140774530& t)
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
__forceinline unsigned int Hash_14100A580(const Text_140774530& t)
{
    const unsigned int nLength = Length_14100A580(t);
    const char* pText = Data_14100A580(t);
    return sub_00000001407762A0(pText, nLength, nLength);
}

// A text and its value, negative for an empty place.
struct Entry_14100A580
{
    Text_140774530 tKey;                    // 0x00
    int nValue;                             // 0x08

    __forceinline Entry_14100A580(const Entry_14100A580& t)
    {
        const TextBlock_140774530* pBlock = t.tKey.pBlock;
        tKey.pBlock = pBlock;
        // The original counts with lock inc [rax+8].
        if (pBlock)
            ++*(std::atomic<int>*)&((Shared_00000001405A5060*)pBlock)->nRefs;
        nValue = t.nValue;
    }
};
extern const Entry_14100A580 g_0000000141C49180;   // 0x0000000141C49180

struct Array_000000014100A3D0;
void sub_000000014100A3D0(Array_000000014100A3D0* pArray);   // 0x000000014100A3D0

__forceinline void* Allocate_14100A580(unsigned long long nSize)
{
    if (!nSize)
        return nullptr;
    if (g_0000000141CF8060)
        return g_0000000141CF8060(nSize, 16, 0);
    return sub_0000000140771E50(nSize, 16, 0);
}
__forceinline unsigned int Log2_14100A580(unsigned int n)
{
    unsigned long nBit;
    if (!_BitScanReverse(&nBit, n))
        nBit = 0xFFFFFFFF;
    return nBit;
}

// Places for texts and values, found by the text's hash.
struct Table_14100A580
{
    Entry_14100A580* pData;                 // 0x00
    unsigned int nPlaces;                   // 0x08: a power of two
    unsigned int nCount;                    // 0x0C

    __forceinline Table_14100A580() : pData(nullptr), nPlaces(0), nCount(0) {}
    __forceinline ~Table_14100A580() { sub_000000014100A3D0((Array_000000014100A3D0*)this); }
%s
};

// Makes room for nWanted places, putting every entry in its place again. False when there is no memory.
// 0x000000014100A580
bool sub_000000014100A580(Table_14100A580* pTable, unsigned int nWanted)
{
    Table_14100A580 tNew;
%s
}
'''
ALLOC='''    __forceinline bool Allocate(unsigned int nWanted)
    {
        if (nWanted <= nPlaces)
            return true;
        unsigned int n = nWanted;
        if (n & (n - 1))
            n = (unsigned int)(n + 1 != 0) << (Log2_14100A580(n) + 1);
        pData = (Entry_14100A580*)Allocate_14100A580((unsigned long long)n * 16);
        if (pData)
        {
            nPlaces = n;
            Entry_14100A580* p = pData;
            for (unsigned int i = 0; i < n; ++i, ++p)
                new (p, Place_14100A580()) Entry_14100A580(g_0000000141C49180);
        }
        return nPlaces >= nWanted;
    }
'''
INS='''    __forceinline unsigned int Insert(const Entry_14100A580& t)
    {
        const unsigned int nMask = nPlaces - 1;
        unsigned int i = Hash_14100A580(t.tKey) & nMask;
        for (unsigned int nStep = 0; pData[i].nValue >= 0;)
        {
            if (sub_0000000140774530(t.tKey, pData[i].tKey))
                return i;
            ++nStep;
            i = (i + nStep) & nMask;
        }
        Entry_14100A580* p = &pData[i];
        sub_00000001405AD780((SharedRef_00000001405A5060*)&p->tKey, (Shared_00000001405A5060*)t.tKey.pBlock);
        p->nValue = t.nValue;
        ++nCount;
        return i;
    }
'''
BODY='''    if (!tNew.Allocate(nWanted))
        return false;
    for (unsigned int i = 0; i < pTable->nPlaces; ++i)
    {
        const Entry_14100A580& t = pTable->pData[i];
        if (t.nValue >= 0)
        {
            if (tNew.Insert(t) == (unsigned int)g_0000000141C48F60)
                return false;
        }
    }
%s    return true;
'''
SW={'a':'''    Entry_14100A580* pOld = pTable->pData;
    const unsigned int nOldPlaces = pTable->nPlaces;
    const unsigned int nOldCount = pTable->nCount;
    pTable->pData = tNew.pData;
    pTable->nPlaces = tNew.nPlaces;
    pTable->nCount = tNew.nCount;
    tNew.pData = pOld;
    tNew.nPlaces = nOldPlaces;
    tNew.nCount = nOldCount;
''','b':'''    Swap_14100A580(pTable->pData, tNew.pData);
    Swap_14100A580(pTable->nPlaces, tNew.nPlaces);
    Swap_14100A580(pTable->nCount, tNew.nCount);
''','c':'''    Swap_14100A580(tNew.pData, pTable->pData);
    Swap_14100A580(tNew.nCount, pTable->nCount);
    Swap_14100A580(tNew.nPlaces, pTable->nPlaces);
'''}
SWF='template<class T> __forceinline void Swap_14100A580(T& a, T& b)\n{\n    T t = a;\n    a = b;\n    b = t;\n}\n'
X={'0':INS,'1':INS.replace('        const unsigned int nMask = nPlaces - 1;\n        unsigned int i = Hash_14100A580(t.tKey) & nMask;','        const unsigned int nHash = Hash_14100A580(t.tKey);\n        const unsigned int nMask = nPlaces - 1;\n        unsigned int i = nHash & nMask;'),
'2':INS.replace('for (unsigned int nStep = 0; pData[i].nValue >= 0;)','unsigned int nStep = 0;\n        while (pData[i].nValue >= 0)')}
LO='            Entry_14100A580* p = pData;\n            for (unsigned int i = 0; i < n; ++i, ++p)\n                new (p, Place_14100A580())'
assert LO in ALLOC
Y={'0':ALLOC,'1':ALLOC.replace(LO,'            for (unsigned int i = 0; i < nPlaces; ++i)\n                new (pData + i, Place_14100A580())'),'2':ALLOC.replace(LO,'            for (unsigned int i = 0; i < n; ++i)\n                new (pData + i, Place_14100A580())')}
def gen():
    for na,ss,w,x,y,z in itertools.product((0,1),(0,1),SW,X,'02',(0,1)):
        s=H%(Y[y]+X[x],BODY%SW[w])
        if w!='a': s=s.replace('// Places for texts',SWF+'\n// Places for texts',1)
        if z: s=s.replace('        const Entry_14100A580& t = pTable->pData[i];\n        if (t.nValue >= 0)\n        {\n            if (tNew.Insert(t)','        if (pTable->pData[i].nValue >= 0)\n        {\n            if (tNew.Insert(pTable->pData[i])')
        if na: s=s.replace('void sub_00000001405AD780(','__declspec(noalias) void sub_00000001405AD780(')
        if ss: s=s.replace('    const TextBlock_140774530* pA = tA.pBlock;','    // non-original: each text is stored back to itself, which leaves no code\n    const_cast<Text_140774530&>(tA).pBlock = tA.pBlock;\n    const_cast<Text_140774530&>(tB).pBlock = tB.pBlock;\n    const TextBlock_140774530* pA = tA.pBlock;')
        yield w+x+y+str(z)+str(na)+str(ss),s
