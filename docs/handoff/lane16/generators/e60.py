import itertools
H='''extern "C" int memcmp(const void*, const void*, unsigned long long);
#pragma function(memcmp)
// The characters of a shared text, after their count and length.
struct Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
    int n0C;                                // 0x0C
    int nLength;                            // 0x10: the top bit says that the characters are elsewhere
    char aPad14[0xC];
    char aText[8];                          // 0x20: the characters, or the address of them
};
struct Text_1407E6080
{
    Shared_0000000140614050* pShared;       // 0x00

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
    __forceinline bool Empty() const
    {
        const char* p = Data();
%s
    }
};
// Characters that need not end in a zero.
struct TextView_1407E6080
{
    const char* pText;                      // 0x00
    unsigned int nLength;                   // 0x08

    __forceinline bool Empty() const { return nLength == 0; }
};

// Tells whether a text holds the characters of a view. A missing text equals an empty view.
// 0x00000001407E6080
bool sub_00000001407E6080(const Text_1407E6080& tText, const TextView_1407E6080& tView)
{
%s
}
'''
D={'s':'            x = pShared->aText;\n            if (pShared->nLength < 0)\n                x = *(const char* const*)x;','q':'            const char* q = pShared->aText;\n            if (pShared->nLength < 0)\n                q = *(const char* const*)q;\n            x = q;'}
E={'0':'        return !p || !*p;','1':'        int n = 1;\n        if (p && *p)\n            n = 0;\n        return n != 0;','2':'        int n = 0;\n        if (p && *p)\n            n = 1;\n        return n == 0;','3':'        return !(p && *p);','4':'        if (p && *p)\n            return false;\n        return true;'}
Q='tText.Length() == tView.nLength && memcmp(tText.Data(), tView.pText, tView.nLength) == 0'
B={'a':'    if (tView.Empty() || tText.Empty())\n        return tText.Empty() == tView.Empty();\n    return %s;'%Q,
'b':'    if (!tView.Empty() && !tText.Empty())\n        return %s;\n    return tText.Empty() == tView.Empty();'%Q,
'c':'    if (tView.Empty() || tText.Empty())\n        return tView.Empty() == tText.Empty();\n    if (tText.Length() != tView.nLength)\n        return false;\n    return memcmp(tText.Data(), tView.pText, tView.nLength) == 0;',
'd':'    if (tView.Empty() || tText.Empty())\n        return !(tText.Empty() ^ tView.Empty());\n    return %s;'%Q,
'e':'    if (tView.Empty() || tText.Empty())\n        return !tText.Empty() ^ tView.Empty();\n    return %s;'%Q,
'f':'    if (tView.Empty() || tText.Empty())\n        return (!tText.Empty()) != tView.Empty();\n    return %s;'%Q}
def gen():
    for d,e,b,m in itertools.product(D,E,B,(0,1)):
        s=H%(D[d],E[e],B[b])
        if m: s=s.replace('memcmp(tText.Data(), tView.pText, tView.nLength)','!memcmp(tText.Data(), tView.pText, tView.nLength)').replace(') == 0',')').replace('!memcmp(tText.Data(), tView.pText, tView.nLength)','!memcmp(tText.Data(), tView.pText, tView.nLength)')
        yield d+e+b+str(m),s
