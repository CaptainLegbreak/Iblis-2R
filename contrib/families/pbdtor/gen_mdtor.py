#!/usr/bin/env python3
"""gen_mdtor.py <VA> [a|b] [-p]: writes work/<VA>/m<a|b>.cpp for a generated protobuf message's destructor (run from the
repo root); a stores the vtable after the first string check, b before it; -p prints what it read."""
import sys,re,json,os;sys.path.insert(0,os.path.join(os.path.dirname(os.path.abspath(__file__)),'..','pbassign'))
import img,asg
from asg import canon
X=img.capstone.x86; md=img.md
va=int(sys.argv[1],16); style=sys.argv[2] if len(sys.argv)>2 else 'a'
n=asg.size(va); I=list(md.disasm(img.rd(va,n),va))
reg=json.load(open('build/registry.json')); A={**reg['functions'],**reg['data']}
EMPTY,BASE=0x141CFBD30,0x14167F0C8
def rip(i):
    for o in i.operands:
        if o.type==X.X86_OP_MEM and o.mem.base==X.X86_REG_RIP: return i.address+i.size+o.mem.disp
this={'rcx'}; val={}; acts=[]; vt=None; flags=False; lastlea=None; guard=None; skipto=0
for k,i in enumerate(I):
    o=i.operands; m=i.mnemonic
    if m=='mov' and o[0].type==X.X86_OP_REG:
        d=canon(md,o[0].reg)
        if o[1].type==X.X86_OP_REG:
            s=canon(md,o[1].reg)
            if s in this and k<14: this.add(d); val.pop(d,None); continue
            val[d]=val.get(s); 
            if d in this and d!='rcx' : this.discard(d)
            if d=='rcx' and s in this: this.add('rcx')
            elif d=='rcx': this.discard('rcx')
            continue
        if o[1].type==X.X86_OP_MEM:
            b=canon(md,o[1].mem.base) if o[1].mem.base and o[1].mem.base!=X.X86_REG_RIP else None
            if b in this and o[1].mem.disp>=8: val[d]=('f',o[1].mem.disp,k)
            elif b is None: val[d]=('g',rip(i))
            else: val[d]=None
            if d=='rcx': this.discard('rcx')
            if d=='rdx' and val[d] and val[d][0]=='f': acts.append(('D',val[d][1]))
            elif d=='rcx' and val[d] and val[d][0]=='f' and guard is not None: acts.append(('M',guard,val[d][1]))
            continue
        val[d]=None
    elif m=='mov' and o[0].type==X.X86_OP_MEM and o[1].type==X.X86_OP_REG:
        b=canon(md,o[0].mem.base) if o[0].mem.base and o[0].mem.base!=X.X86_REG_RIP else None
        v=val.get(canon(md,o[1].reg))
        if b in this and o[0].mem.disp==0 and v and v[0]=='a':
            if v[1]!=BASE: vt=v[1]
    elif m=='lea' and o[0].type==X.X86_OP_REG:
        d=canon(md,o[0].reg); b=o[1].mem.base
        if b==X.X86_REG_RIP: val[d]=('a',rip(i))
        elif canon(md,b) in this and d=='rcx': lastlea=o[1].mem.disp
        if d=='rcx': this.discard('rcx')
    elif m=='cmp':
        r=canon(md,o[0].reg) if o[0].type==X.X86_OP_REG else None
        if r and o[1].type in(X.X86_OP_MEM,X.X86_OP_REG):
            g=rip(i) if o[1].type==X.X86_OP_MEM else (val.get(canon(md,o[1].reg)) or (0,0))[1]
            if r in this and g: guard=g
            elif g==EMPTY and val.get(r) and val[r][0]=='f': acts.append(('S',val[r][1])); guard=None
        elif o[0].type==X.X86_OP_MEM and o[0].mem.base and canon(md,o[0].mem.base) in this and o[0].mem.disp==0x18: acts.append(('B',8))
    elif m=='test' and i.op_str.endswith(', 1'): flags=True
    elif m=='call' and o[0].type==X.X86_OP_IMM and lastlea is not None:
        acts.append(('C',o[0].imm,lastlea)); lastlea=None; guard=None
assert vt,'no vtable'
if '-p' in sys.argv: print(hex(vt),[tuple(hex(z) if isinstance(z,int) else z for z in a) for a in acts],flags); sys.exit()
V='%X'%va
base=[a for a in acts if a[0]=='B' or (a[0]=='C' and a[1]==0x140A02FE0)]; mem=[a for a in acts if a not in base]
src=open('queue/matched/1406A49B0/candidate.cpp').read()
head=src[:src.index('extern const char g_000000014165C5C0')]
_e=A.get('0x%016X'%vt); _t=(_e or {}).get('proto') or 'char[]'
vn=(_e['name'].split('::')[-1] if _e else 'g_%016X'%vt)
decl='extern %s%s %s[];   // 0x%016X\nextern const char g_000000014167F0C8[];   // 0x000000014167F0C8\n'%('const ' if _t=='char[]' and 'const' not in ((_e or {}).get('text') or 'const') or _t=='char[]' else '',_t[:-2],vn,vt)
seen=set(); names={}
def fn(a):
    e=A.get('0x%016X'%a)
    if a not in seen:
        seen.add(a)
        global decl
        if e and '::~' in e['name']:
            c=e['name'].split('::')[0]; decl+='struct %s\n{\n    ~%s();   // 0x%016X\n};\n'%(c,c,a); names[a]=(None,c); return names[a]
        t=e['text'] if e and e.get('text') and '::' not in e['name'] else 'void sub_%016X(void* pMember);'%a
        for x in re.findall(r'\b([A-Z]\w+)\b',t[t.index('('):]): decl+='struct %s;\n'%x if x not in decl and x not in head else ''
        decl+='%s   // 0x%016X\n'%(t,a); m=re.match(r'.*?(\w+)\((.*?)\)',t); p=m.group(2).strip(); p=re.sub(r'\s*\b\w+$','',p) if not p.endswith('*') and ' ' in p or re.search(r'\*\s*\w+$',p) else p
        names[a]=(m.group(1),p)
    return names[a]
fields={}
for a in mem:
    if a[0]=='S': fields[a[1]]='    ProtoString_14132B2C0* p%X;'%a[1]
    elif a[0]=='D': fields[a[1]]='    void* p%X;'%a[1]
    elif a[0]=='M': fields[a[2]]='    SubMessage_%s* p%X;'%(V,a[2])
    elif a[0]=='C': fields[a[2]]='    char a%X[8];'%a[2]
if any(a[0]=='M' for a in mem): decl+='struct SubMessage_%s\n{\n    virtual void* Delete(unsigned int nFlags);\n};\n'%V
g=[a[1] for a in mem if a[0]=='M']
def dflt(a):
    e=A.get('0x%016X'%a); 
    return e
if g:
    e=dflt(g[0]); t=(e['proto'] if e else 'void*'); nm=(e['name'].split('::')[-1] if e else 'g_%016X'%g[0])
    for x in re.findall(r'\b([A-Z]\w+|sub_\w+_\w+)\b',t): decl+='struct %s;\n'%x
    decl+='extern %s %s;   // 0x%016X\n'%(t,nm,g[0])
body=[]
VS='pVtbl = %s;'%vn
def act(a,first):
    if a[0]=='S':
        if first and style=='a': return '        // non-original: the class\'s vtable store, written once per branch so it stays after the first string check\n        if (p%X != g_0000000141CFBD30)\n        {\n            %s\n            delete p%X;\n        }\n        else\n            %s\n'%(a[1],VS,a[1],VS)
        return '        if (p%X != g_0000000141CFBD30)\n            delete p%X;\n'%(a[1],a[1])
    if a[0]=='D': return '        ::operator delete(p%X, (unsigned long long)8);\n'%a[1]
    if a[0]=='C' and fn(a[1])[0] is None: c=fn(a[1])[1]; return '        ((%s*)a%X)->~%s();\n'%(c,a[2],c)
    if a[0]=='C': f,p=fn(a[1]); return '        %s((%s)a%X);\n'%(f,p,a[2])
    if a[0]=='M': return '            if (p%X)\n                p%X->Delete(1);\n'%(a[2],a[2])
k=0; stored=False
if not(mem and mem[0][0]=='S' and style=='a'): body.append('        %s\n'%VS)
while k<len(mem):
    a=mem[k]
    if a[0]=='M':
        body.append('        if ((void*)this != (void*)%s)\n        {\n'%nm)
        while k<len(mem) and mem[k][0]=='M': body.append(act(mem[k],0)); k+=1
        body.append('        }\n'); continue
    body.append(act(a,k==0)); k+=1
bf=[]; bb=[]; end=8
for a in base:
    if a[0]=='B': bf.append('    ProtoString_14132B2C0 tUnknownFields;   // 0x08\n    char aBuffer20[0x10];                   // 0x20\n'); end=0x30
    else: bf.append('    char aMetadata[0x10];   // 0x08\n'); bb.append('        %s((%s)aMetadata);\n'%fn(0x140A02FE0)); end=0x18
s=head+decl
strbase=any(a[0]=='B' for a in base)
s+='\n// The base message: its destructor leaves the base vtable.\nstruct Base_%s\n{\n    const void* pVtbl;   // 0x00\n%s\n    ~Base_%s()\n    {\n%s        pVtbl = g_000000014167F0C8;\n    }\n};\n'%(V,'' if strbase else ''.join(bf),V,''.join(bb))
s+='\n// A generated message.\nstruct Message_%s : Base_%s\n{\n'%(V,V)
if strbase: s+=''.join(bf)
cur=end if base else 8
for o in sorted(fields):
    if o>cur: s+='    char aPad%X[0x%X];\n'%(cur,o-cur)
    s+=fields[o]+'   // 0x%X\n'%o; cur=o+8
s+='\n    ~Message_%s()\n    {\n%s    }\n};\n'%(V,''.join(body))
if flags:
    s+='''
// The scalar deleting destructor: destroys the message and frees it when bit 0 of nFlags is set.
// 0x%016X
Message_%s* sub_%016X(Message_%s* pMessage, unsigned int nFlags)
{
    pMessage->~Message_%s();
    if (nFlags & 1)
    {
        GetAllocator()->Free(pMessage);
    }
    return pMessage;
}
'''%(va,V,va,V,V)
else:
    s+='''
// The destructor.
// 0x%016X
void sub_%016X(Message_%s* pMessage)
{
    pMessage->~Message_%s();
}
'''%(va,va,V,V)
os.makedirs('work/'+V,exist_ok=True); open('work/%s/%s.cpp'%(V,'m'+style),'w').write(s)
