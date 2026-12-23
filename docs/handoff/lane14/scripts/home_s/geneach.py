# geneach.py VA: EnTT basic_view<...>::traverse<Last, Func> with std::apply out of line
import sys,os,re,json,subprocess
os.chdir('/home/claude/iblis-2r'); v=sys.argv[1]; lead=sys.argv[2] if len(sys.argv)>2 else None
n=[e[1] for e in json.load(open('build/functions.json'))['functions'] if int(e[0],16)==int(v,16)][0]
L=[l.split(' ',1)[1] for l in subprocess.run(['dis',v,str(n)],capture_output=True,text=True).stdout.split('\n') if ' ' in l]
viewoff=int(re.search(r'\[rcx \+ (0x\w+)\]',[l for l in L if l.startswith('cmp qword [rcx + ')][0])[1],16)
npool=viewoff//8
# component sizes by stack slot: symbolic walk from the tuple build
calls=[k for k,l in enumerate(L) if l.startswith('call 0x')]; f=L[calls[-1]].split('0x')[1].upper()
reg={'rbx':('this',),'rcx':('this',)}
sizes={}; ent=None
R64=lambda r: {'eax':'rax','ebx':'rbx','ecx':'rcx','edx':'rdx','esi':'rsi','edi':'rdi','ebp':'rbp'}.get(r, r[:-1] if re.fullmatch(r'r\d+d',r) else r)
st={}
for l in L[:calls[-1]]:
    m=re.match(r'mov (\w+), (\w+)$',l)
    if m: reg[R64(m[1])]=reg.get(R64(m[2]),('?',)); continue
    m=re.match(r'mov (\w+), qword \[(\w+)( \+ (0x\w+|\d+))?\]$',l)
    if m:
        b=reg.get(m[2],('?',)); o=int(m[4],0) if m[4] else 0
        if b==('this',): reg[m[1]]=('pool',o)
        elif b[0]=='pool' and o==0x38: reg[m[1]]=('raw',b[1])
        elif b[0]=='pool' and o==8: reg[m[1]]=('sparse',b[1])
        else: reg[m[1]]=('?',)
        continue
    m=re.match(r'mov (\w+), qword \[(\w+) \+ (\w+)\]$',l)
    if m: reg[m[1]]=('page',reg.get(m[2],('?',0))[-1]); continue
    m=re.match(r'mov (\w+), dword \[(\w+) \+ (\w+)\*4\]$',l)
    if m: reg[R64(m[1])]=('idx',reg.get(m[2],('?',0))[-1],1); continue
    m=re.match(r'imul (\w+), (\w+), (0x\w+|\d+)$',l)
    if m: r=reg.get(R64(m[2]),('?',0)); reg[R64(m[1])]=('idx',r[1] if len(r)>1 else 0,int(m[3],0)); continue
    m=re.match(r'shl (\w+), (\w+)$',l)
    if m: r=reg.get(m[1],('?',0,1)); reg[m[1]]=('idx',r[1],(r[2] if len(r)>2 else 1)<<int(m[2],0)); continue
    m=re.match(r'lea (\w+), \[(\w+) \+ (\w+)(\*(\d))?\]$',l)
    if m:
        a,b=reg.get(m[2],('?',0)),reg.get(m[3],('?',0)); sc=int(m[5] or 1)
        if a[0]=='raw' and b[0]=='idx': reg[m[1]]=('elem',a[1],b[2]*sc)
        elif b[0]=='raw' and a[0]=='idx': reg[m[1]]=('elem',b[1],a[2])
        elif a[0]=='idx' and a==b[:len(a)]: reg[m[1]]=('idx',a[1],a[2]*(1+sc))
        elif a[0]=='idx' and b[0]=='idx': reg[m[1]]=('idx',a[1],a[2]+b[2]*sc)
        else: reg[m[1]]=('?',)
        continue
    m=re.match(r'add (\w+), qword \[(\w+) \+ 0x38\]$',l)
    if m: r=reg.get(m[1],('?',0,0)); reg[m[1]]=('elem',reg.get(m[2],('?',0))[-1],r[2] if len(r)>2 else 0); continue
    m=re.match(r'mov qword \[rsp \+ (0x\w+)\], (\w+)$',l)
    if m and reg.get(m[2],('?',))[0]=='elem': st[int(m[1],16)]=reg[m[2]]; continue
    m=re.match(r'mov dword \[rsp \+ (0x\w+)\], ',l)
    if m: ent=int(m[1],16)
order=sorted(st)  # lowest slot = last component of the tuple
print(v,'pools',npool,'apply',f,[(hex(o),st[o]) for o in order],'entity',ent and hex(ent))
sz=[st[o][2] for o in order][::-1]; nc=len(sz)   # C0 .. Cn-1
nx=npool-nc
if not lead:
    # the lead pool is the one whose packed array is walked (+0x20/+0x28)
    r={}
    for l in L:
        m=re.match(r'mov (\w+), qword \[(rcx|rbx)( \+ (0x\w+|\d+))?\]$',l)
        if m: r[m[1]]=int(m[4],0) if m[4] else 0
        m=re.match(r'mov (\w+), qword \[(\w+) \+ 0x28\]$',l)
        if m and m[2] in r: lead=nc-1-r[m[2]]//8; break
lead=int(lead)
C=['C%d_%s'%(i,v) for i in range(nc)]; X=['X%d_%s'%(i,v) for i in range(nx)]
T='std::tuple<entt::entity, %s>'%', '.join('const '+c+'&' for c in C)
# the verified prototype of the out-of-line std::apply, if it is solved
q=subprocess.run(['vsrc',f],capture_output=True,text=True).stdout
m=re.search(r'// 0x0*%s\n(?:// iblis[^\n]*\n)*(void)\s+(\w+)\(([^)]*)\)'%f,q)
if m:
    ps=[x.strip() for x in m[3].split(',')]; fn=m[2]; ty=[re.sub(r'\s*\w+$','',x) for x in ps]
    fwd=''.join('struct %s;\n'%t for t in dict.fromkeys(re.sub(r'const|[&*\s]','',t) for t in ty) if t not in('void','char'))
    proto='void %s(%s)'%(fn,', '.join(ps))
    arg=lambda t,e: ('*' if t.endswith('&') else '')+'reinterpret_cast<%s>(&%s)'%(t.replace('&','*'),e)
    call='%s(%s, %s)'%(fn,arg(ty[0],'tVisit'),arg(ty[1],'tPack'))
else:
    fn='sub_0000000%s'%f; fwd=''; proto='void %s(Visit_%s& tVisit, %s&& tPack)'%(fn,v,T); call=fn+'(tVisit, std::move(tPack))'
decl=fwd+'''
// std::apply for the visit, which the original keeps out of line.
// noalias (non-original): link-time code generation knew that it keeps no pointer to the pack.
__declspec(noalias) %s;   // 0x0000000%s

namespace std
{
inline void apply(Visit_%s& tVisit, %s&& tPack)
{
    %s;
    // The visit may still write to the pools, so nothing read from them survives the call.
    _ReadWriteBarrier();
}
}

'''%(proto,f,v,T,call)
o='''// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<...>, Component...>::traverse: visits the entities of one component's pool
// that have every other component and none of the excluded ones, and calls the functor with the entity and its components.
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
'''
for c in C: o+='struct %s;\n'%c
o+='''
struct Visit_%s
{
    void* aCaptures[8];

    void operator()(entt::entity entity, %s) const;
};

DECL_HERE
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

'''%(v,', '.join('const %s& t%d'%(c,i) for i,c in enumerate(C)))
o=o.replace('DECL_HERE\n',decl)
for c,z in zip(C,sz): o+='struct %s { %s aData[%d]; };\n'%(c,'int' if z%4==0 else 'char',z//4 if z%4==0 else z)
for x in X: o+='struct %s { int nUnused; };\n'%x
VW='entt::basic_view<entt::entity, entt::exclude_t<%s>, %s>'%(', '.join(X),', '.join('const '+c for c in C))
o+='\n// 0x0000000%s\ntemplate void %s::traverse<%s, Visit_%s>(Visit_%s) const;\n'%(v,VW,'const '+C[lead],v,v)
open('work/%s/candidate.cpp'%v,'w').write(o); print('lead',lead,'excluded',nx)
