import re
C='    __forceinline TextView_141083170(const char* p, unsigned int n) : pText(p), nLength(n) {}\n'
CT={
'tmpl':'    template<unsigned long long nSize> __forceinline TextView_141083170(const char (&sz)[nSize]) : pText(sz), nLength((unsigned int)(nSize - 1)) {}\n',
'len':'    __forceinline TextView_141083170(const char* p) : pText(p), nLength(p ? (unsigned int)__builtin_strlen(p) : 0) {}\n',
'len2':'    __forceinline TextView_141083170(const char* p) : pText(p), nLength((unsigned int)strlen(p)) {}\n',
'body':'    __forceinline TextView_141083170(const char* p, unsigned int n) { pText = p; nLength = n; }\n',
'bodyr':'    __forceinline TextView_141083170(const char* p, unsigned int n) { nLength = n; pText = p; }\n',
'cref':'    __forceinline TextView_141083170(const char* const& p, const unsigned int& n) : pText(p), nLength(n) {}\n',
'copy':C+'    __forceinline TextView_141083170(const TextView_141083170& t) : pText(t.pText), nLength(t.nLength) {}\n',
'vec':C.replace('nLength(n) {}','nLength(p ? n : 0) {}'),
'end':'    __forceinline TextView_141083170(const char* p, const char* pEnd) : pText(p), nLength((unsigned int)(pEnd - p)) {}\n',
}
def variants(s):
    yield 'o',s
    for k,c in CT.items():
        x=s.replace(C,c); assert x!=s
        if k in('tmpl','len','len2'): x=re.sub(r'TextView_141083170\(("\w+"), \d+\)',r'TextView_141083170(\1)',x)
        if k=='end': x=re.sub(r'TextView_141083170\(("\w+"), (\d+)\)',r'TextView_141083170(\1, &\1[\2])',x)
        if k=='len2': x=x.replace('#include <atomic>\n','#include <atomic>\n#include <string.h>\n')
        yield k,x
    y=re.sub(r'(?<=[?:] )TextView_141083170\(("\w+"), (\d+)\)',r'Name(\1, \2)',s).replace('__forceinline bool Link(','__forceinline TextView_141083170 Name(const char* p, unsigned int n) { return TextView_141083170(p, n); }\n__forceinline bool Link(',1)
    yield 'fn',y
    yield 'fnt',re.sub(r'Name\(("\w+"), \d+\)',r'Name(\1)',y).replace('TextView_141083170 Name(const char* p, unsigned int n) { return TextView_141083170(p, n); }','TextView_141083170 Name(const char (&sz)[n]) { return TextView_141083170(sz, n - 1); }').replace('__forceinline TextView_141083170 Name','template<unsigned int n> __forceinline TextView_141083170 Name')
