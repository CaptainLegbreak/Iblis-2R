#!/usr/bin/env python3
"""A test of tools/equiv.py on verified functions: equiv_test.py [seconds] [seed]

Each verified function should be equivalent to itself (or refused as something the check does not model); then copies of its
bytes with two neighbouring instructions swapped or one register changed are checked, and every accepted one is printed. Read those:
each has to be a change that does nothing (two independent instructions swapped, a register that holds the same value).
Prints instructions of the image: never commit its output."""
import sys,os,random,shutil,json,struct
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); os.chdir(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
import equiv as E, capstone
from common import *
img=Image(settings()['image']); F=functions(); random.seed(int(sys.argv[2]) if len(sys.argv)>2 else 1)
c=[d for d in os.listdir('queue/matched') if d[0]=='1' and 200<F[va_key(d)]['size']<900]; random.shuffle(c)
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_64); md.detail=True
os.makedirs('work/equiv_test',exist_ok=True); why={}; ok=n=0; mt=me=0; surv=[]
import time; t0=time.time()
for d in c:
    if time.time()-t0>float(sys.argv[1] if len(sys.argv) > 1 else 300): break
    src='work/equiv_test/%s.cpp'%d; shutil.copy('queue/matched/%s/candidate.cpp'%d,src)
    n+=1
    try: r=E.compare(va_key(d),src,img); ok+=1
    except E.Refused as e:
        k=str(e); import re; k=re.sub(r'0x[0-9a-f]+|\d+','#',k)[:90]; why[k]=why.get(k,0)+1; why.setdefault('ex '+k,d); continue
    except Exception as e: why['CRASH '+repr(e)[:90]]=why.get('CRASH '+repr(e)[:90],0)+1; why.setdefault('ex '+repr(e)[:30],d); continue
    text=open(src).read(); defs,refs=markers(src); o=Obj(src[:-4]+'.obj'); t=[k for k,v in defs.items() if va_key(v)==va_key(d)][0]
    f=[s for s in o.functions() if undecorate_base(s['name']).split('::')[-1]==t.split('::')[-1]][0]
    for q in range(12):
        info={}
        def mut(data,fields):
            ins=list(md.disasm(bytes(data),0)); kind=random.choice(['swap','reg','reg'])
            for _ in range(200):
                if kind=='swap':
                    k=random.randrange(len(ins)-1); a,b=ins[k],ins[k+1]
                    if a.group(1) or a.group(2) or a.group(3) or b.group(1) or b.group(2) or b.group(3) or a.bytes==b.bytes: continue
                    s=a.address; fa=[(x-a.address,v) for x,v in fields.items() if a.address<=x<a.address+a.size]; fb=[(x-b.address,v) for x,v in fields.items() if b.address<=x<b.address+b.size]
                    for x,_v in fa: del fields[a.address+x]
                    for x,_v in fb: del fields[b.address+x]
                    data[s:s+a.size+b.size]=b.bytes+a.bytes
                    for x,v in fb: fields[s+x]=v
                    for x,v in fa: fields[s+b.size+x]=v
                    info['m']='swap %s %s | %s %s'%(a.mnemonic,a.op_str,b.mnemonic,b.op_str); return
                k=random.randrange(len(ins)); a=ins[k]
                if a.modrm and a.modrm_offset and not a.group(1) and a.mnemonic!='nop':
                    p=a.address+a.modrm_offset; m=data[p]; bit=random.choice([1,2,4]); 
                    if m>>6==3 and random.random()<.5: new=m^bit
                    else: new=m^(bit<<3)
                    old=bytes(data[a.address:a.address+a.size]); data[p]=new
                    z=list(md.disasm(bytes(data[a.address:a.address+a.size]),0))
                    if len(z)==1 and z[0].mnemonic==a.mnemonic and z[0].size==a.size: info['m']='reg %s %s -> %s'%(a.mnemonic,a.op_str,z[0].op_str); return
                    data[a.address:a.address+a.size]=old
        mt+=1
        try: E.compare_object(va_key(d),o,f,defs,refs,text,img,mut); surv.append((d,info.get('m')))
        except E.Refused: pass
        except Exception as e: why['MCRASH '+repr(e)[:80]]=why.get('MCRASH '+repr(e)[:80],0)+1
    for x in ('.cpp','.obj'): os.path.exists(src[:-4]+x) and os.remove(src[:-4]+x)
print('verified functions',n,'equivalent to themselves',ok); 
for k,v in sorted(why.items(),key=lambda x:str(x[1])): print('  ',v,k)
print('mutants',mt,'accepted',len(surv))
for s in surv: print('  ',s)
