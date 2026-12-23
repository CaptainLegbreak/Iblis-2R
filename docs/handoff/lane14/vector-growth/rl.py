# rl.py: units on Microsoft's std::vector with the game's allocator (after lane 15's gen_ad.py)
import sys; sys.path.insert(0,'/home/claude/s'); from vt2 import put
ALLOC='''// The game's allocator object: Allocate is its second function, Free its fifth.
struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0

'''
VEC='''// The standard allocator with the game's memory behind it.
template <>
class std::allocator<{E}>
{
public:
    typedef {E} value_type;
    allocator() {}
    {E}* allocate(size_t n) { return static_cast<{E}*>(sub_00000001406DC3E0()->Allocate(n * sizeof({E}), alignof({E}))); }
    void deallocate({E}* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
'''
D='// iblis: differs the standard library\'s own name for it\n'
def a16(a): return '0x0000000'+a
def vec(E,umove='inline',change=None,umine=None,ucopy=None,xlen=True,destroy=None,drange=None):
    t=VEC
    if drange: t+=f'''struct Record_{drange};
void sub_0000000{drange}(Record_{drange}* pFirst, Record_{drange}* pLast);   // 0x0000000{drange}
template<> __forceinline void std::_Destroy_range<std::allocator<{E}>>({E}* pFirst, {E}* const pLast, std::allocator<{E}>&)
{{
    sub_0000000{drange}(reinterpret_cast<Record_{drange}*>(pFirst), reinterpret_cast<Record_{drange}*>(pLast));
}}
'''
    if isinstance(umove,tuple):   # the loop as a called function of three arguments
        f=umove[0]; t+=f'''{E}* sub_0000000{f}({E}* pFirst, {E}* pLast, {E}* pDest);   // 0x0000000{f}
template<> __forceinline {E}* std::vector<{E}>::_Umove({E}* pFirst, {E}* pLast, {E}* pTo) {{ return sub_0000000{f}(pFirst, pLast, pTo); }}
'''
        if umove[-1]=='null': t=t.replace(f'{E}* sub_0000000{f}({E}* pFirst',f'{E}* sub_0000000{f}(void* pUnused, {E}* pFirst').replace(f'return sub_0000000{f}(',f'return sub_0000000{f}(nullptr, ')
        elif len(umove)>1: t+=f'''template<> __forceinline void std::vector<{E}>::_Umove_if_noexcept({E}* pFirst, {E}* pLast, {E}* pTo) {{ sub_0000000{f}(pFirst, pLast, pTo); }}
'''
        umove=None
    if umove=='inline': t+='''// Inlined at both calls in the original; the compiler's own choice here is a call.
template<> __forceinline {E}* std::vector<{E}>::_Umove({E}* pFirst, {E}* pLast, {E}* pTo)
{
    return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal());
}
'''
    elif umove: t+='template<> {E}* std::vector<{E}>::_Umove({E}* pFirst, {E}* pLast, {E}* pTo);   // '+a16(umove)+'\n'+D
    if umine=='inline': t+='''template<> __forceinline void std::vector<{E}>::_Umove_if_noexcept({E}* pFirst, {E}* pLast, {E}* pTo)
{
    std::_Uninitialized_copy(pFirst, pLast, pTo, _Getal());
}
'''
    elif isinstance(umine,tuple):
        f=umine[0]; t+=f'''void sub_0000000{f}(void* pUnused, const {E}* pFirst, const {E}* pLast, {E}* pDest);   // 0x0000000{f}
template<> __forceinline void std::vector<{E}>::_Umove_if_noexcept({E}* pFirst, {E}* pLast, {E}* pTo) {{ sub_0000000{f}(nullptr, pFirst, pLast, pTo); }}
'''
    elif umine: t+='template<> void std::vector<{E}>::_Umove_if_noexcept({E}* pFirst, {E}* pLast, {E}* pTo);   // '+a16(umine)+'\n'+D
    if change=='inline': t+='''template<> __forceinline void std::vector<{E}>::_Change_array({E}* const pNew, const size_t nSize, const size_t nCapacity)
{
    {E}*& pFirst = _Mypair._Myval2._Myfirst;
    {E}*& pLast = _Mypair._Myval2._Mylast;
    {E}*& pEnd = _Mypair._Myval2._Myend;
    if (pFirst)
    {
        _Destroy(pFirst, pLast);
        _Getal().deallocate(pFirst, static_cast<size_type>(pEnd - pFirst));
    }
    pFirst = pNew;
    pLast = pNew + nSize;
    pEnd = pNew + nCapacity;
}
'''
    elif change: t+='template<> void std::vector<{E}>::_Change_array({E}* const pNew, const size_t nSize, const size_t nCapacity);   // '+a16(change)+'\n'+D
    if destroy: t+='template<> void std::vector<{E}>::_Destroy({E}* pFirst, {E}* pLast);   // '+a16(destroy)+'\n'+D
    t+='template<> [[noreturn]] void std::vector<{E}>::_Xlength();   // 0x00000001401B4B70\n'+D
    return t.replace('{E}',E)
def unit(v,E,src,inst,desc,inc='',**k):
    return f'''// {desc}
// iblis: std:c++17
#define _HAS_EXCEPTIONS 0
#include <vector>
{inc}
'''+ALLOC+src+'\n'+vec(E,**k)+'\n'+('// '+a16(v)+'\n'+(inst(v) if callable(inst) else inst)+'\n').replace('// '+a16(v)+'\n\x00','').replace('{E}',E)
GR='''// The growth is inlined in the original; the compiler's own choice here is a call.
template<> template<> __forceinline {E}* std::vector<{E}>::_Emplace_reallocate<{A}>({E}* const pWhere, {P} tValue)
{
    {E}*& pFirst = _Mypair._Myval2._Myfirst;
    {E}*& pLast = _Mypair._Myval2._Mylast;
    const size_t nWhere = static_cast<size_t>(pWhere - pFirst);
    const size_t nOldSize = static_cast<size_t>(pLast - pFirst);
    if (nOldSize == max_size())
        _Xlength();
    const size_t nNewSize = nOldSize + 1;
    const size_t nNewCapacity = _Calculate_growth(nNewSize);
    {E}* const pNew = _Getal().allocate(nNewCapacity);
    std::allocator_traits<std::allocator<{E}>>::construct(_Getal(), pNew + nWhere, std::forward<{A}>(tValue));
    if (pWhere == pLast)
        _Umove_if_noexcept(pFirst, pLast, pNew);
    else
    {
        _Umove(pFirst, pWhere, pNew);
        _Umove(pWhere, pLast, pNew + nWhere + 1);
    }
    _Change_array(pNew, nNewSize, nNewCapacity);
    return pNew + nWhere;
}

template decltype(auto)
// {V}
std::vector<{E}>::emplace_back<{A}>({P} tValue);'''
def _eb(a,p): return lambda v: '\x00'+GR.replace('{A}',a).replace('{P}',p).replace('{V}',a16(v))
EB=_eb('const {E}&','const {E}&'); EM=_eb('{E}','{E}&&')
RC='template {E}* std::vector<{E}>::_Emplace_reallocate<const {E}&>({E}* const pWhere, const {E}& tValue);'
RM='template {E}* std::vector<{E}>::_Emplace_reallocate<{E}>({E}* const pWhere, {E}&& tValue);'
DB='std::vector<T>::emplace_back with the game\'s allocator, its growth inlined.'
DR='Microsoft\'s std::vector<T>::_Emplace_reallocate, with the game\'s allocator: grows the vector and puts the new element in place.'
