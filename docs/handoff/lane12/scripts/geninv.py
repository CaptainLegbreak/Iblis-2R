import sys; sys.path.insert(0,'/root'); from sd import *
import os
sys.path.insert(0,'/home/claude/iblis-2r/tools')
SW={'byte':1,'word':2,'dword':4,'qword':8,'xmmword':16}
def fields(v):
    L=dis(v); va=int(v,16)
    j=[k for k,(a,t) in enumerate(L) if t=='call qword ptr [rax + 8]'][0]
    size=align=None
    for a,t in L[j-4:j]:
        m=re.match(r'mov edx, (0x[0-9a-f]+)',t); size=int(m[1],16) if m else size
    for a,t in L[j-4:j]:
        m=re.match(r'mov r8d, (0x[0-9a-f]+)',t); align=int(m[1],16) if m else align
        m=re.match(r'lea r8d, \[rdx - (0x[0-9a-f]+)\]',t); align=size-int(m[1],16) if m else align
    f=[]; calls=[]; src=None; k=j+1
    regoff={}
    while not L[k][1].startswith('lea rax, [rip'):
        t=L[k][1]
        m=re.match(r'(mov|movups|movsd|movzx|movss|movaps) (\w+), (byte|word|dword|qword|xmmword) ptr \[(r\w+)(?: \+ (0x[0-9a-f]+|\d+))?\]$',t)
        if m: f.append((int(m[5] or '0',0),SW[m[3]],m[1]))
        m=re.match(r'lea rcx, \[r\w+ \+ (0x[0-9a-f]+|\d+)\]$',t)
        if m: regoff['rcx']=int(m[1],0)
        m=re.match(r'mov rcx, rax',t)
        if m: regoff['rcx']=0
        m=re.match(r'call 0x([0-9a-f]+)$',t)
        if m: calls.append((regoff.get('rcx',0),int(m[1],16)))
        k+=1
    tail=L[k:]
    # addresses
    ad=[]
    for i,(a,t) in enumerate(L):
        m=re.match(r'lea (\w+), \[rip ([+-]) 0x([0-9a-f]+)\]',t)
        if m: ad.append((i,L[i+1][0]+va+(1 if m[2]=='+' else -1)*int(m[3],16)))
    c=[(i,int(re.match(r'call 0x([0-9a-f]+)',t)[1],16)) for i,(a,t) in enumerate(L) if re.match(r'call 0x',t)]
    al=[x for i,x in c[:8]]; cand=c[8][1]
    ops=[x for i,x in ad if i<j and i>c[8][0]][0]
    node=[x for i,x in c if i>=k][0]
    return dict(size=size,align=align,f=f,calls=calls,cand=cand,ops=ops,node=node,al=al,L=L)
A=lambda x:'%016X'%x
def body(v,d,mode=0,extra=None):
    S=v; val='Result_'+v; out=[]; size=d['size']
    decl=[]; mem=[]; pos=0
    if extra: decl,mem=extra(S)
    else:
      items=[]
      for o,c in d['calls']: items.append((o,'call',c))
      for o,wd,m in d['f']: items.append((o,wd,m))
      items.sort(key=lambda x:x[0])
      j=0
      while d['calls'] and j+1<len(items):
          if items[j][1]==8 and items[j+1][1]==4 and items[j+1][0]==items[j][0]+8: items[j:j+2]=[(items[j][0],12,'')]
          j+=1
      ends={0x140237810:0x58,0x140111C30:0xB8,0x140548BD0:0x48}
      if len(items)==1 and items[0][1]=='call' and items[0][2] not in ends:
        mem.append('    %s(const %s& other);   // 0x%s'%(val,val,A(items[0][2]))); mem.append('NEW'); mem.append('    unsigned long long aData[%d];'%(size//8))
      else:
        mem.append('NEW')
        n=0
        if not d['calls'] : # POD
            mem.append('    int aData[%d];'%(size//4))
        else:
          for o,k,x in items:
            if o>pos: mem.append('    char unk0x%02X[0x%X];'%(pos,o-pos))
            if k=='call':
                sz=ends[x]; nm='Part%d_%s'%(n,S); n+=1
                decl.append('struct %s\n{\n    %s(const %s& other);   // 0x%s\n\n    unsigned long long aData[%d];\n};\n'%(nm,nm,nm,A(x),sz//8))
                mem.append('    %s t%02X;'%(nm,o)); pos=o+sz
            elif k==8:
                if not any('Pair_' in q for q in decl): decl.append('struct Pair_%s\n{\n    float fX;\n    float fY;\n};\n'%S)
                mem.append('    Pair_%s t%02X;'%(S,o)); pos=o+8
            elif k==12:
                if not any('Triple_' in q for q in decl): decl.append('struct Triple_%s\n{\n    float aValue[3];\n};\n'%S)
                mem.append('    Triple_%s t%02X;'%(S,o)); pos=o+12
            elif k==16:
                if not any('Quad_' in q for q in decl): decl.append('struct Quad_%s\n{\n    float aValue[4];\n};\n'%S)
                mem.append('    Quad_%s t%02X;'%(S,o)); pos=o+16
            else:
                mem.append('    %s n%02X;'%({4:'int',1:'unsigned char',2:'short'}[k],o)); pos=o+k
    new='    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, %d); }\n    static void* operator new(size_t, void* pPlace) noexcept { return pPlace; }\n'%d['align']
    m='\n'.join(mem).replace('NEW',new)
    a=d['al']
    return f'''// EnTT 3.6 (MIT) internal::invoke for a function reflected with meta_factory::func: casts the four arguments, calls it
// and returns a copy of the object it gives by reference; the copy is too big for the any, so it goes on the heap.
// iblis: std:c++17
#include <new>
#include "entt/entt.hpp"

// D2R/Allocator.h's allocator with the current-allocator pointer local to this file: the link knew that nobody takes its
// address, so the load moves above the stores into the result.
extern "C" int __cdecl _purecall();   // 0x000000014156F44C
// iblis: differs the compiler declares it this way itself

struct IAllocator
{{
    virtual ~IAllocator() {{}}
    virtual void* Allocate(size_t nSize, size_t nAlignment) = 0;
    virtual void* Reallocate(void* pMemory, size_t nSize, size_t nAlignment) = 0;
    virtual int Slot3() = 0;
    virtual void Free(void* pMemory) = 0;
    virtual size_t GetSize(void* pMemory) = 0;
}};

struct DefaultAllocator : IAllocator
{{
    void* Allocate(size_t nSize, size_t nAlignment) override;                     // 0x0000000140BBCFD0
    void* Reallocate(void* pMemory, size_t nSize, size_t nAlignment) override;    // 0x0000000140BBD020
    int Slot3() override;                                                          // 0x0000000140087430
    void Free(void* pMemory) override;                                             // 0x0000000140BBD100
    size_t GetSize(void* pMemory) override;                                        // 0x0000000140BBD110
}};

extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
static IAllocator* g_pAllocator;              // 0x0000000141F2E780

inline IAllocator* GetAllocator()
{{
    if (!g_pAllocator)
        g_pAllocator = new (&g_DefaultAllocator) DefaultAllocator;
    return g_pAllocator;
}}

// Sized delete, which the compiler calls from deleting destructors (inlined everywhere in the image).
void operator delete(void* pMemory, size_t nSize) noexcept
{{
    IAllocator* pAllocator = GetAllocator();
    if (pMemory)
        pAllocator->Free(pMemory);
}}

struct Arg1_{S};
enum class Arg2_{S} : int;
struct Arg3_{S}
{{
    void* pValue;
}};
struct Arg4_{S}
{{
    unsigned long long nValue;
    Arg4_{S}(const Arg4_{S}& other) : nValue(other.nValue) {{}}
}};
'''+''.join(decl and ['\n'+x.rstrip('\n')+'\n' for x in decl])+f'''
struct {val}
{{
{m}
}};

template<> const void* entt::any::basic_vtable<{val}>(const operation, const any&, const void*);   // 0x{A(d['ops'])}
template<> entt::internal::meta_type_node* entt::internal::meta_node<{val}>::resolve() noexcept;   // 0x{A(d['node'])}

template<> bool entt::meta_any::allow_cast<Arg1_{S}*>();   // 0x{A(a[0])}
template<> bool entt::meta_any::allow_cast<Arg2_{S}>();   // 0x{A(a[1])}
template<> bool entt::meta_any::allow_cast<Arg3_{S}>();   // 0x{A(a[2])}
template<> bool entt::meta_any::allow_cast<Arg4_{S}>();   // 0x{A(a[3])}
template<> Arg1_{S}* const* entt::meta_any::try_cast<Arg1_{S}* const>();   // 0x{A(a[7])}
template<> const Arg2_{S}* entt::meta_any::try_cast<const Arg2_{S}>();   // 0x{A(a[6])}
template<> const Arg3_{S}* entt::meta_any::try_cast<const Arg3_{S}>();   // 0x{A(a[5])}
template<> const Arg4_{S}* entt::meta_any::try_cast<const Arg4_{S}>();   // 0x{A(a[4])}

const {val}& sub_{A(d['cand'])}(Arg1_{S}* pFirst, Arg2_{S} eSecond, Arg3_{S} tThird, Arg4_{S} tFourth);   // 0x{A(d['cand'])}

struct Type_{S};

// 0x{A(int(v,16)|0)}
template entt::meta_any entt::internal::invoke<Type_{S}, &sub_{A(d['cand'])}, entt::as_is_t, 0, 1, 2, 3>(entt::meta_handle, entt::meta_any*, std::index_sequence<0, 1, 2, 3>);
'''
if __name__=='__main__':
    for v in sys.argv[1:]:
        d=fields('0x'+v); print(v,{k:(hex(x) if isinstance(x,int) else x) for k,x in d.items() if k not in('L','al')})
        os.makedirs('/home/claude/iblis-2r/work/'+v,exist_ok=True)
        open('/home/claude/iblis-2r/work/%s/candidate.cpp'%v,'w').write(body(v,d))
