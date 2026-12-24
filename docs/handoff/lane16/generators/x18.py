import itertools
H='''#include <atomic>
struct Place_1407A6F20 {};
inline void* operator new(unsigned long long, void* pWhere, Place_1407A6F20) noexcept { return pWhere; }
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
extern unsigned int g_0000000141C48F60;   // 0x0000000141C48F60
// iblis: differs the number of no place, compared with places

// The characters of a shared text, after their count and length. The original changes the count with lock inc [p+8] and
// lock xadd [p+8], so it is a std::atomic<int>.
struct Shared_00000001405A5060
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
    int n0C;                                // 0x0C
    int nLength;                            // 0x10: the top bit says that the characters are elsewhere
    char aPad14[0xC];
    char aText[8];                          // 0x20: the characters, or the address of them

    __forceinline void AddRef() { ++*(std::atomic<int>*)&nRefs; }
    __forceinline void Release()
    {
        if ((*(std::atomic<int>*)&nRefs)-- == 1)
        {
            Destroy(0);
            if (g_0000000141CF8068)
                g_0000000141CF8068(this, 0);
            else
                sub_0000000140771F10(this, 0);
        }
    }
};
struct Text_1407A6F20
{
    Shared_00000001405A5060* pShared;       // 0x00

    __forceinline Text_1407A6F20(const Text_1407A6F20& t) : pShared(t.pShared)
    {
        if (pShared)
            pShared->AddRef();
    }
    __forceinline Text_1407A6F20(Text_1407A6F20&& t) : pShared(t.pShared) { t.pShared = nullptr; }
    __forceinline ~Text_1407A6F20()
    {
        if (pShared)
            pShared->Release();
    }
    __forceinline unsigned int Length() const { return pShared ? pShared->nLength & 0x3FFFFFFF : 0; }
    __forceinline const char* Data() const
    {
        const char* x = nullptr;
        if (pShared)
        {
%s
        }
        return x;
    }
};
// The characters of a text, and the text that owns them.
struct View_1407A6F20
{
    const char* pText;                      // 0x00
    unsigned int nLength;                   // 0x08

    __forceinline View_1407A6F20() {}
VCT};
struct Named_1407A6F20
{
    View_1407A6F20 tView;                   // 0x00
    Text_1407A6F20 tOwner;                  // 0x10

%s
    __forceinline Named_1407A6F20(Named_1407A6F20&& t) : tView(t.tView), tOwner((Text_1407A6F20&&)t.tOwner) {}
};
bool sub_0000000140774F60(const Text_1407A6F20* pText, const Named_1407A6F20* pNamed);   // 0x0000000140774F60
struct TripleArray_14077ED80;
bool sub_000000014077ED80(TripleArray_14077ED80* pArray, unsigned int nCount);   // 0x000000014077ED80

struct Index_1407A6F20
{
    unsigned int n;                         // 0x00

    __forceinline Index_1407A6F20(unsigned int nNew) : n(nNew) {}
};
struct Names_1407A6F20
{
    Named_1407A6F20* pData;                 // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C

    __forceinline Index_1407A6F20 IndexOf(const Text_1407A6F20& t) const
    {
        const unsigned int nNone = g_0000000141C48F60;
        const Named_1407A6F20* const p = pData;
        const unsigned int nItems = nSize;
        for (unsigned int i = 0; i < nItems; ++i)
        {
            if (sub_0000000140774F60(&t, &p[i]))
                return i;
        }
        return nNone;
    }
    __forceinline bool Grow(unsigned int n)
    {
        unsigned int nGrow;
        if (!n)
            nGrow = n + 8;
        else
        {
            nGrow = n + 8 + (n >> 1);
            if (nGrow < n)
                return false;
        }
        return sub_000000014077ED80((TripleArray_14077ED80*)this, nGrow);
    }
    __forceinline Index_1407A6F20 Add(Named_1407A6F20&& t)
    {
        const unsigned int nOld = nSize;
        const unsigned int n = nOld + 1;
        if (nOld >= nCapacity)
        {
            if (!Grow(n))
                return g_0000000141C48F60;
        }
        nSize = n;
        new (&pData[nOld], Place_1407A6F20()) Named_1407A6F20((Named_1407A6F20&&)t);
        return nOld;
    }
};
struct Owner_1407A6F20
{
    void* p00;                              // 0x00
    Names_1407A6F20 tNames;                 // 0x08
};

// Gives the index of a name, adding it when it isn't there yet. The number of no place when there is no room.
// 0x00000001407A6F20
Index_1407A6F20 sub_00000001407A6F20(Owner_1407A6F20* pThis, const Text_1407A6F20& tText)
{
%s
}
'''
D={'s':'            x = pShared->aText;\n            if (pShared->nLength < 0)\n                x = *(const char* const*)x;','q':'            const char* q = pShared->aText;\n            if (pShared->nLength < 0)\n                q = *(const char* const*)q;\n            x = q;'}
CT={'a':('','''    __forceinline Named_1407A6F20(const Text_1407A6F20& t) : tOwner(t)
    {
        const unsigned int n = t.Length();
        const char* p = t.Data();
        tView.pText = n ? p : nullptr;
        tView.nLength = n;
    }
'''),'b':('''    __forceinline View_1407A6F20(const Text_1407A6F20& t)
    {
        const unsigned int n = t.Length();
        const char* p = t.Data();
        pText = n ? p : nullptr;
        nLength = n;
    }
''','    __forceinline Named_1407A6F20(const Text_1407A6F20& t) : tView(t), tOwner(t) {}\n'),
'c':('''    __forceinline View_1407A6F20(const Text_1407A6F20& t)
    {
        const unsigned int n = t.Length();
        const char* p = t.Data();
        nLength = n;
        pText = n ? p : nullptr;
    }
''','    __forceinline Named_1407A6F20(const Text_1407A6F20& t) : tView(t), tOwner(t) {}\n'),
'd':('''    __forceinline View_1407A6F20(const char* p, unsigned int n) : pText(n ? p : nullptr), nLength(n) {}
    __forceinline View_1407A6F20(const Text_1407A6F20& t) : View_1407A6F20(t.Data(), t.Length()) {}
''','    __forceinline Named_1407A6F20(const Text_1407A6F20& t) : tView(t), tOwner(t) {}\n')}
B={'a':'''    Index_1407A6F20 tFound = pThis->tNames.IndexOf(tText);
    if (tFound.n == g_0000000141C48F60)
        tFound = pThis->tNames.Add(Named_1407A6F20(tText));
    return tFound;''','b':'''    Names_1407A6F20& tNames = pThis->tNames;
    Index_1407A6F20 tFound = tNames.IndexOf(tText);
    if (tFound.n == g_0000000141C48F60)
    {
        Named_1407A6F20 tNew(tText);
        tFound = tNames.Add((Named_1407A6F20&&)tNew);
    }
    return tFound;'''}
def gen():
    for d,c,b,m in itertools.product(D,CT,B,(0,1)):
        t=H%(D[d],CT[c][1],B[b]); t=t.replace('VCT',CT[c][0])
        t=t.replace('    Names_1407A6F20 tNames;                 // 0x08\n','    Names_1407A6F20 tNames;                 // 0x08\n\n    Index_1407A6F20 sub_00000001407A6F20(const Text_1407A6F20& tText);\n').replace('Index_1407A6F20 sub_00000001407A6F20(Owner_1407A6F20* pThis, const','Index_1407A6F20 Owner_1407A6F20::sub_00000001407A6F20(const').replace('pThis->','')
        if m: t=t.replace('(tFound.n == g_0000000141C48F60)','(tFound.n == nNone)').replace('    Index_1407A6F20 tFound =','    const unsigned int nNone = g_0000000141C48F60;\n    Index_1407A6F20 tFound =')
        yield d+c+b+str(m),t
