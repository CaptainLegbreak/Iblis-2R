#!/usr/bin/env python3
# adgen.py VA [out]: protobuf 2.6's generated protobuf_AddDesc_<file> from the original's code
import os as _o,sys as _s;_D=_o.path.dirname(_o.path.abspath(__file__));_R=_o.path.abspath(_D+'/../../..');_s.path[:0]=[_D,_R+'/tools'];_o.makedirs(_R+'/work/_near',exist_ok=True)
import sys,re,os,json
0; os.chdir(_R)
from nport import dis,F
from img import rd
from mfgen import HEAD,REG,cstr,Bail
_t=open('queue/matched/1413E8110/candidate.cpp').read()
ALLOC=_t[_t.index('struct IAllocator\n'):_t.index('struct ProtoString_1413B9650\n')]
HD=HEAD.replace('#define GOOGLE_CHECK_NE(A, B) GOOGLE_CHECK((A) != (B))\n','')
def R(i):
    m=re.search(r'\[rip ([+-]) (0x[0-9a-f]+)\]',i.op_str); return m and i.address+i.size+(1 if m[1]=='+' else -1)*int(m[2],16)
def name(a):
    e=REG['functions'].get('0x%016X'%a); return e['name'] if e and '::' not in e['name'] else 'sub_%016X'%a
def gen(v):
    I=dis(v,F[v]); A={i.address:k for k,i in enumerate(I)}
    chk=[(cstr(R(i)),k) for k,i in enumerate(I) if i.mnemonic=='lea' and R(i) and 0x1415dc000<=R(i)<0x141d00000 and rd(R(i),12)==b'CHECK failed']
    if len(chk)!=2: raise Bail('checks %d'%len(chk))
    file=next(cstr(R(i)) for i in I if i.mnemonic=='lea' and R(i) and cstr(R(i)).endswith('.pb.cc') and '\\' in cstr(R(i)))
    lines=[int(m[1],16) for i in I if i.mnemonic=='mov' and (m:=re.fullmatch(r'dword ptr \[rbp - 0x40\], (0x[0-9a-f]+)',i.op_str))]
    if len(lines)!=2: raise Bail('lines %s'%lines)
    k=next((k for k,i in enumerate(I) if i.mnemonic=='test' and i.op_str=='sil, 2'),None)
    if k is None: raise Bail('flags')
    q=A[int(I[k+1].op_str,16)]; zero=next((m[1] for i in I[:20] if i.mnemonic=='xor' and (m:=re.fullmatch(r'(r\d+)d, \1d',i.op_str))),None)
    ev=[]; reg={}; obj=None
    while q<len(I):
        i=I[q]; o=i.op_str; mn=i.mnemonic
        if mn=='lea' and R(i): reg[o.split(',')[0]]=('A',R(i))
        elif mn=='mov' and re.fullmatch(r'edx, 0x[0-9a-f]+',o): reg['rdx']=('I',int(o.split(',')[1],16))
        elif mn=='call' and o.startswith('0x'):
            a=int(o,16)
            if a==0x14156deb0: break
            if a==0x140a808c0: ev.append(('file',reg['rcx'][1],reg['rdx'][1]))
            elif a==0x140a69d80: ev.append(('fac',))
            elif a==0x140a69e20: ev.append(('types',reg['rdx'][1],reg['r8'][1]))
            elif a==0x140a6c280: ev.append(('shut',reg['rcx'][1]))
            elif not ev or ev[-1][0]=='dep': ev.append(('dep',a))
            else: raise Bail('call %x at +%x'%(a,i.address-v))
            reg={}
        elif mn=='mov' and R(i) and o.startswith('rcx, qword') and R(i)==0x141f2e780:   # new Message
            z=q
            while not (I[z].mnemonic=='call' and I[z].op_str.startswith('qword')): z+=1
            size=next(int(m[1],16) for y in I[q:z] if (m:=re.fullmatch(r'edx, (0x[0-9a-f]+)',y.op_str)))
            z+=1; st=[]; b=None; r2={}
            while True:
                y=I[z]; yo=y.op_str
                if y.mnemonic=='test': 
                    b=yo.split(',')[0]; z+=1; skip=int(I[z].op_str,16); z+=1; break
                if y.mnemonic=='mov' and yo.endswith(', rax'): z+=1; continue
                raise Bail('new at +%x %s %s'%(y.address-v,y.mnemonic,yo))
            while I[z].mnemonic!='jmp':
                y=I[z]; yo=y.op_str
                if y.mnemonic=='lea' and R(y): r2[yo.split(',')[0]]=('V',R(y))
                elif y.mnemonic=='lea': raise Bail('ctor lea %s'%yo)
                elif y.mnemonic=='call': 
                    if not yo.startswith('0x'): raise Bail('ctor ind')
                    st.append(('call',int(yo,16))); r2={}
                elif y.mnemonic in('mov','movups','movsd','movss') and R(y) and not re.match(r'(qword|dword|byte) ptr \[rip',yo): r2[yo.split(',')[0]]=('G',R(y))
                elif (m:=re.fullmatch(r'(qword|dword|word|byte|xmmword) ptr \[%s(?: \+ (0x[0-9a-f]+|\d))?\], (\w+)'%b,yo)):
                    s=m[3]; val=0 if s=='0' or (zero and s.startswith(zero)) else r2.get(s) or (int(s,0) if s[0].isdigit() else r2.get('r'+s[1:],s))
                    st.append(('st',m[1],int(m[2] or '0',0),val))
                elif y.mnemonic=='xorps' or y.mnemonic=='xor' and len(set(yo.split(', ')))==1: r2[yo.split(',')[0]]=0; r2['r'+yo.split(',')[0][1:]]=0
                elif y.mnemonic=='mov' and re.fullmatch(r'\w+, 0x[0-9a-f]+|\w+, \d+',yo): r2[yo.split(',')[0]]=int(yo.split(',')[1],0)
                elif y.mnemonic=='mov' and yo in('rcx, rax','rcx, %s'%b): r2['rcx']=('this',)
                else: raise Bail('ctor +%x %s %s'%(y.address-v,y.mnemonic,yo))
                z+=1
            ev.append(('new',size,st)); q=int(I[z].op_str,16); q=A[q]; reg={b:'obj'}; objr=b; continue
        elif mn=='mov' and (m:=re.fullmatch(r'qword ptr \[rip [+-] 0x[0-9a-f]+\], (\w+)',o)): ev.append(('setdef',R(i)))
        elif mn=='mov' and (m:=re.fullmatch(r'(\w+), qword ptr \[rip [+-] 0x[0-9a-f]+\]',o)): ev.append(('ld',m[1],R(i)))
        else: ev.append(('?',mn,o)) if mn not in('mov','lea') or 'rsp' not in o else None
        q+=1
    return ev,file,lines
if __name__=='__main__':
    for x in sys.argv[1:]:
        try: e=gen(int(x,16)); print(x,e[2]); [print('  ',[hex(z) if isinstance(z,int) and z>9 else z for z in y]) for y in e[0]]
        except Bail as b: print(x,'BAIL',b)
