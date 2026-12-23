"""gen_eb.py: units for std::vector<T>::emplace_back<T> with its growth forced inline."""
import where
from gen_ad import *
P=open(where.HERE+'/g14C0.cpp').read()
def eb(va,E,src,inc='',change=None,umove='',args=None):
    t=P.replace('0x00000001408C14C0',h(va))
    a=t.index('struct Component_14089DB40'); b=t.index('// The standard allocator with')
    t=t[:a]+src+t[b:]
    a=t.index('template<> void std::vector<Component_14089DB40>::_Change_array'); b=t.index('template<> [[noreturn]]')
    cs='' if not change else t[a:b].replace('0x00000001408B7AD0',h(change))
    t=t[:a]+cs+t[b:]
    t=t.replace('// The library\'s own body, written',umove+'// The library\'s own body, written')
    t=t.replace('#include <vector>\n','#include <vector>\n'+inc,1)
    return t.replace('Component_14089DB40',E)
UM='''// Inlined at both calls in the original; the compiler's own choice here is a call.
template<> __forceinline {E}* std::vector<{E}>::_Umove({E}* pFirst, {E}* pLast, {E}* pTo)
{
    return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal());
}
'''
CA='''template<> __forceinline void std::vector<{E}>::_Change_array({E}* const pNew, const size_t nSize, const size_t nCapacity)
{
    {E}*& pFirst = _Mypair._Myval2._Myfirst;
    {E}*& pLast = _Mypair._Myval2._Mylast;
    {E}*& pEnd = _Mypair._Myval2._Myend;
    if (pFirst)
    {
        _Destroy(pFirst, pLast);
        _Getal().deallocate(pFirst, static_cast<size_t>(pEnd - pFirst));
    }
    pFirst = pNew;
    pLast = pNew + nSize;
    pEnd = pNew + nCapacity;
}
'''
def eb_part(va,E,change=None,umove=''):
    """The declarations and the emplace_back body for a caller's unit."""
    t=eb(va,E,'',change=change,umove=umove+('' if change else CA.replace('{E}',E)))
    i=t.index('template<> [[noreturn]]') if not change else t.index('template<> void std::vector')
    return t[i:]
