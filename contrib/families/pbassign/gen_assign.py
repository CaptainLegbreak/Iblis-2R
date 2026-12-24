#!/usr/bin/env python3
"""gen_assign.py <VA>: writes work/<VA>/candidate.cpp for a protobuf_AssignDesc function (run from the repo root)."""
import sys,re,json,os;sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import img,asg
from asg import cs
reg=json.load(open('build/registry.json'))
alls=dict(reg['functions']); alls.update(reg['data'])
va=int(sys.argv[1],16); opt=set(sys.argv[2:])
I,ev,news,info=asg.parse(va); n=asg.size(va)
def ref(i):
    m=re.search(r'\[rip ([+-]) (0x\w+)\]',i.op_str); return i.address+i.size+int(m.group(2),16)*(1 if m.group(1)=='+' else -1)
strs=[cs(ref(i)) for i in I if i.mnemonic=='lea' and 'rip' in i.op_str and i.op_str.split(',')[0] in('rax','rdx') and b'\0' in img.rd(ref(i),300)]
name=next(s for s in strs if s.endswith('.proto')); path=next(s for s in strs if s.startswith('D:'))
line=next(i.operands[1].imm for i in I if re.match(r'dword ptr \[rsp \+ 0x40\], 0x',i.op_str))
add=info['calls'][0]
base=open(os.path.join(os.path.dirname(os.path.abspath(__file__)),'template.cpp')).read()
base=base.replace('''struct Descriptor_1406A2350
{
    char unk0x00[0x38];
};''','''struct Descriptor_1406A2350
{
    char unk0x00[0x50];
    const Descriptor_1406A2350* nested_types_;      // 0x50
    char unk0x58[0x30];

    const Descriptor_1406A2350* nested_type(int nIndex) const { return nested_types_ + nIndex; }
};''')
decls=[]; seen={}
def decl(a,deft):
    if a in seen: return seen[a]
    e=alls.get('0x%016X'%a); nm='g_%016X'%a; t=deft
    if e and e['name'].split('::')[-1]=='default_instance_':
        t=e['proto'] or deft
        for x in re.findall(r'\b([A-Z]\w+|sub_\w+_\w+)\b',t):
            if not re.search(r'struct %s\b'%x,base+''.join(decls)): decls.append('struct %s;\n'%x)
        c='Message_%X'%a; decls.append('struct %s\n{\n    static %s default_instance_;   // 0x%016X\n};\n'%(c,t,a)); seen[a]=c+'::default_instance_'; return seen[a]
    if e:
        nm=e['name'].split('::')[-1]; t=e['proto'] or deft
        if nm in seen.values(): nm='g_%016X'%a
    for x in re.findall(r'\b([A-Z]\w+|sub_\w+_\w+)\b',t):
        if not re.search(r'struct %s\b'%x,base+''.join(decls)): decls.append('struct %s;\n'%x)
    arr=t.endswith('[]'); t2=t[:-2] if arr else t
    decls.append('extern %s %s%s;   // 0x%016X\n'%(re.sub(r'(\w+) const\b',r'const \1',t2),nm,'[]' if arr else '',a))
    seen[a]=nm; return nm
sg=lambda v:v-(1<<32) if v>=1<<31 else v
body=[]; 
def desc(v):
    k=0
    if v[0]=='+': k=v[2]; v=v[1]
    assert v[0]=='m' and v[2]==0x50 and k%0x88==0,v
    if v[1]==('call',0x140A06C70): return 'file->message_type(%d)'%(k//0x88)
    assert v[1][0]=='g',v
    return '((const Descriptor_1406A2350*)%s)->nested_type(%d)'%(decl(v[1][1],'void*'),k//0x88)
last=None
def imm(v): assert v[0]=='i'; return v[1]
ev=[e for e in ev if e[0] not in(0x141E3F448,0x141E3F510)]
adds={}
for k,e in enumerate(ev):
    if e[1][0]=='+':
        prev=ev[k-1][2] if k else 0
        A=[x.address-va for x in I if x.mnemonic=='add' and re.match(r'r\w+, 0x[0-9a-f]+$',x.op_str) and int(x.op_str.split(', ')[1],16)==e[1][2] and x.address-va<e[2]]
        adds[k]=bool(A) and A[-1]<prev
k=0
ocnt={}
def offs(a):
    ocnt[a]=ocnt.get(a,0)+1
    if ocnt[a]==1: return decl(a,'int const[]')
    n='g_%016X_%d'%(a,ocnt[a]); decls.append('extern const int %s[];   // 0x%016X\n'%(n,a)); return n
def new_(v,sep=0):
    N=news[v[1]]
    d=decl(N[8][1],'void*'); f=decl(N[0x10][1],'void*'); o=offs(N[0x20][1])
    assert 0x18 not in N and N[0]==('a',0x14167EDC8)
    return 'GeneratedMessageReflection_1406A2350(\n        (const Descriptor_1406A2350* const&)%s, (Message_1406A2350* const&)%s, (const int*)%s, 0x%X, 0x%X, %d,\n        DescriptorPool_1406A2350::generated_pool(), sub_00000001409F0070(), 0x%X)'%(d,f,o,imm(N[0x28]),imm(N[0x30]),sg(imm(N[0x34])),imm(N[0x38]))
while k<len(ev):
    g,v,a=ev[k]
    if v[0]=='new':
        nx=ev[k+1] if k+1<len(ev) else None
        if nx and nx[1]==('i',0) and nx[0]==g:
            body.append('    void* pMemory = GeneratedMessageReflection_1406A2350::operator new(sizeof(GeneratedMessageReflection_1406A2350));\n    if (pMemory)\n        %s = new (pMemory) %s;\n    else\n        %s = nullptr;\n'%(decl(g,'void*'),new_(v),decl(g,'void*'))); k+=2; continue
        if nx and adds.get(k+1):
            body.append('    GeneratedMessageReflection_1406A2350* pReflection%d = new %s;\n    void* pDescriptor%d = (void*)%s;\n    %s = pReflection%d;\n    %s = pDescriptor%d;\n'%(k,new_(v),k,desc(nx[1]),decl(g,'void*'),k,decl(nx[0],'void*'),k)); k+=2; continue
        body.append('    %s = new %s;\n'%(decl(g,'void*'),new_(v)))
    else:
        body.append('    %s = (void*)%s;\n'%(decl(g,'void*'),desc(v)))
    k+=1
if 'new (pMemory)' in ''.join(body): base=base.replace('    __forceinline static void* operator new(unsigned long long nSize) noexcept','    __forceinline static void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }\n    __forceinline static void* operator new(unsigned long long nSize) noexcept')
s=base+'''// protobuf_AddDesc of the file.
void sub_%016X();   // 0x%016X
// the messages' descriptors, reflections, default instances and field offsets
%s
// protobuf_AssignDesc: finds the file's descriptor and makes its messages' reflections.
// 0x%016X
void sub_%016X()
{
    sub_%016X();
    const FileDescriptor_1406A2350* file = DescriptorPool_1406A2350::generated_pool()->FindFileByName(ProtoName_1406A2350("%s"));
#line %d "%s"
    GOOGLE_CHECK(file != NULL);
%s}
'''%(add,add,''.join(decls),va,va,add,name,line,path.replace('\\','\\\\'),''.join(body))
os.makedirs('work/%X'%va,exist_ok=True); open('work/%X/candidate.cpp'%va,'w').write(s)
