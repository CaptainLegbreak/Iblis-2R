from atom import w,W
import glob,re
v='1408C46A0'; T='Element_'+v
E=open(f'{W}{v}/e1.cpp').read()
a0=E.index("template<> __forceinline %s* std::vector<%s>::_Umove("%(T,T)); b0=E.index("\n",a0)
A=f"std::allocator<{T}>"
C=f"template<> template<> __forceinline void std::_Normal_allocator_traits<{A}>::construct<{T}, {T}>({A}& tAllocator, {T}* const pWhere, {T}&& tValue) {{ EXPR; }}\n"
X=["",C.replace("EXPR",f"::new (static_cast<void*>(pWhere)) {T}(static_cast<{T}&&>(tValue))"),C.replace("EXPR",f"sub_00000001408B7500(pWhere, &tValue)")]
import itertools
S=[E[a0:b0]]
for f in ['b0','b1','b3','b5']+[f'c{i}' for i in(0,1,2,3,4,6,7,10)]:
    s=open(f'{W}{v}/{f}.cpp').read()
    i=s.find("__forceinline %s* MoveRange"%T)
    if i<0: i=s.index("template<> __forceinline %s* std::vector<%s>::_Umove("%(T,T))
    j=s.index("template<> __forceinline void std::vector<%s>::_Umove_if"%T)
    S.append(s[i:j].rstrip("\n"))
n=0
for x,u in itertools.product(X,S):
    w(v,f'f{n:02d}',E[:a0]+x+u+E[b0:]); n+=1
