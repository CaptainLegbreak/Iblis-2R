# the finished source, tidied: fin(s)
import re
def fin(s):
    a=s.index('template <class T> inline T* Create('); b=s.index('\n',a)+1
    while s[b:].startswith('template <class T> inline T* Create'): b=s.index('\n',b)+1
    N='''// Allocates an object and constructs it; the arguments are taken by reference, as a variadic helper takes them.
template <class T>
inline T* Create(struct ClassInfo* const& pClass, const char* const& szName, void* const& pValue)
{
    void* pMemory = AllocateObject(sizeof(T), 8);
    return pMemory ? new (pMemory) T(pClass, szName, pValue) : 0;
}

'''
    s=s[:a]+N+s[b:]
    s=re.sub(r'\ninline void\* operator new\(unsigned long long nSize, int\) noexcept[^\n]*\n','',s)
    s=re.sub(r'    template <class T>\n    T\* New2?\([^\n]*\n','',s); s=re.sub(r'template <class T> inline T\* Create4[^\n]*\n','',s)
    s=re.sub(r'\n\n\n+','\n\n',s)
    return s
