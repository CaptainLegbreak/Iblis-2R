import os as _o,sys as _s;_D=_o.path.dirname(_o.path.abspath(__file__));_R=_o.path.abspath(_D+'/../../..');_s.path[:0]=[_D,_R+'/tools'];_o.makedirs(_R+'/work/_near',exist_ok=True)
import json,sys,re;0
import img
fn=None
def size(v):
    global fn
    if fn is None: fn={int(e[0],16):e[1] for e in json.load(open('build/functions.json'))['functions']}
    return fn[v]
def rip(i):
    m=re.search(r'\[rip ([+-]) (0x\w+)\]',i.op_str)
    return None if not m else i.address+i.size+int(m.group(2),16)*(1 if m.group(1)=='+' else -1)
C={'eax':'rax','ecx':'rcx','edx':'rdx','ebx':'rbx','r8d':'r8','r9d':'r9','edi':'rdi','esi':'rsi'}
def parse(v):
    I=list(img.dis(v,size(v))); st=[]; reg={}; rd=None; calls=[]; args={}
    for i in I:
        t=rip(i)
        if i.mnemonic=='call' and i.op_str.startswith('0x'):
            c=int(i.op_str,16); calls.append((c,dict(args)));reg['rax']=('call',c,args.get('rcx')) ; continue
        if i.mnemonic=='lea' and t:
            r=i.op_str.split(',')[0]; args[r]=t; reg[r]=('a',t); continue
        if i.mnemonic=='xor': 
            r=i.op_str.split(', ')[0]; reg[C.get(r,r)]=('i',0); continue
        if i.mnemonic=='mov' and i.op_str.split(', ')[0] in list(C)+list(C.values()) :
            a,b=i.op_str.split(', ',1); reg[C.get(a,a)]=('i',int(b,0)) if re.match(r'(0x)?[0-9a-f]+$',b) else reg.get(C.get(b,b)) if not '[' in b else None; continue
        if i.mnemonic in('mov','movups','movdqu','movaps') and t and '[rip' in i.op_str.split(', ')[0]:
            s=i.op_str.split(', ')[-1]; w=i.op_str.split(' ptr')[0]
            st.append((t,w,('i',int(s,0)) if re.match(r'(0x)?[0-9a-f]+$',s) else ('x',s) if s.startswith('xmm') else reg.get(C.get(s,s)),i.address-v))
    return I,st,calls
if __name__=='__main__':
    for a in sys.argv[1:]:
        v=int(a,16); I,st,calls=parse(v)
        r9=[x[1].get('r9') for x in calls if x[0]==0x1406655A0][0]
        print('==',a,size(v),hex(r9))
        for t,w,val,o in sorted(st): 
            if 0<=t-r9<0x400: print('  e%d+%x %s %s @%x'%((t-r9)//0x30,(t-r9)%0x30,w,(val[0],hex(val[1]) if isinstance(val[1],int) else val[1],hex(val[2]) if len(val)>2 and val[2] else '') if val else None,o))
        print([(hex(c),{k:hex(z) for k,z in x.items()}) for c,x in calls if c not in(0x14156E2CC,0x14156E26C)])
