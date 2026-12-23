import sys; sys.path.insert(0,'/root'); from sd import *
import os
def info(v):
    L=dis('0x'+v); c=[(a,int(t[7:],16)) for a,t in L if re.match(r'call 0x',t)]
    sz=[int(m[1],16) for a,t in L for m in [re.match(r'add r(?:8|9|dx), -(0x[0-9a-f]+)$',t)] if m]
    neg=[int(m[1],16) for a,t in L for m in [re.match(r'lea r(?:8|9|dx), \[r\w+ - (0x[0-9a-f]+)\]$',t)] if m]
    return L,c,sz or neg

SZ={'140709490':4,'1406F3660':0x60,'14089A030':0x30}
def gen(v):
    L,c,sz=info(v); assure,fn=c[0][1],c[1][1]; sz=sz[0] if sz else SZ[v]
    t=[x for a,x in L[:14]]
    kind='c' if any('byte ptr [rbp + 0x67], 0' in x for x in t) else 'b' if 'mov qword ptr [rbp + 0x6f], rcx' in t else 'a'
    tup=any(re.match(r'lea rdx, \[rbp',x) for a,x in L[60:])
    S=v; el=f'    unsigned long long aData[{sz//8}];' if sz%8==0 else f'    int aData[{sz//4}];'
    extra={'a':'','b':f'    Loader_{S}** ppSelf;                       // 0x10\n','c':'    bool* pbFound;                              // 0x10\n'}[kind]
    init={'a':f'    Entry_{S}* pNext = pLoader->pEntries;\n    pLoader->pRegistry->View().each(Visit_{S}{{ pLoader, &pNext }});',
          'b':f'    Loader_{S}* pSelf = pLoader;\n    Entry_{S}* pNext = pLoader->pEntries;\n    pLoader->pRegistry->View().each(Visit_{S}{{ pLoader, &pNext, &pSelf }});',
          'c':f'    Entry_{S}* pNext = pLoader->pEntries;\n    bool bFound = false;\n    pLoader->pRegistry->View().each(Visit_{S}{{ pLoader, &pNext, &bFound }});'}[kind]
    ctx={'a':'the loader, and where its search goes on','b':'the loader, where its search goes on, and the loader again by reference','c':'the loader, where its search goes on, and a flag'}[kind]
    if tup:
        op='@@'
        sp=f"""
// std::apply(tVisit, tPack), which stayed out of line with the functor's body inside it.
void sub_{fn:016X}(Visit_{S}& tVisit, const std::tuple<entt::entity, Component_{S}&>& tPack);   // 0x{fn:016X}

// basic_view::each, with that call named.
inline void Each_{S}(const View_{S}& view, Visit_{S} tVisit)
{{
    for (const auto tPack : view.each())
        sub_{fn:016X}(tVisit, tPack);
}}
"""
        init=init.replace(f'pLoader->pRegistry->View().each(',f'Each_{S}(pLoader->pRegistry->View(), ')
    else:
        op=f'    void operator()(entt::entity entity, Component_{S}& tComponent) const;   // 0x{fn:016X}'; sp=''
    r=f"""// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component>::each for one component: calls a functor with each entity and
// its component, last first.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Component_{S}
{{
{el}
}};

using View_{S} = entt::basic_view<entt::entity, entt::exclude_t<>, Component_{S}>;

struct Registry_{S}
{{
    entt::storage_traits<entt::entity, Component_{S}>::storage_type* Assure();   // 0x{assure:016X}

    View_{S} View() {{ return {{ *Assure() }}; }}
}};

struct Entry_{S};

struct Loader_{S}
{{
    Registry_{S}* pRegistry;              // 0x00
    void* p08;                                  // 0x08
    Entry_{S}* pEntries;                  // 0x10
}};

// The functor each() calls: {ctx}.
struct Visit_{S}
{{
    Loader_{S}* pLoader;                  // 0x00
    Entry_{S}** ppNext;                   // 0x08
{extra}
{op}
}};
{sp}
// 0x{int(v,16):016X}
void sub_{int(v,16):016X}(Loader_{S}* pLoader)
{{
{init}
}}
"""
    return r.replace('\n\n@@','').replace('@@','')
if __name__=='__main__':
    for v in sys.argv[1:]:
        os.makedirs('/home/claude/iblis-2r/work/'+v,exist_ok=True)
        open('/home/claude/iblis-2r/work/%s/candidate.cpp'%v,'w').write(gen(v))
