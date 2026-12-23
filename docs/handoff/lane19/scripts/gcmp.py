# gcmp.py file.cpp VA [n] [filter]: compile once, rank every function in it against the original by instruction similarity
import sys; sys.path.insert(0,'/home/claude/iblis-2r/tools')
import common, struct, difflib, capstone
src,va=sys.argv[1],int(sys.argv[2],16); n=int(sys.argv[3]) if len(sys.argv)>3 else 12; flt=sys.argv[4] if len(sys.argv)>4 else 'Do@C'
out=src[:-4]+'.obj'; ok,o=common.compile_unit(src,out)
if not ok: print(o[-1500:]); sys.exit()
b=open(out,'rb').read()
nsec,_,sp,ns=struct.unpack_from('<HIII',b,2); strt=sp+18*ns
def nm(i):
    r=b[sp+18*i:sp+18*i+8]
    if r[:4]==b'\0\0\0\0':
        k=strt+struct.unpack('<I',r[4:])[0]; return b[k:b.index(b'\0',k)].decode()
    return r.rstrip(b'\0').decode()
i=0;S={}
while i<ns:
    v,sec,ty,cl,na=struct.unpack_from('<IhHBB',b,sp+18*i+8)
    if ty==0x20 and sec>0: S.setdefault(sec,nm(i))
    i+=1+na
import json
K={int(x[0],16):int(x[1]) for x in json.load(open('/home/claude/iblis-2r/build/functions.json'))['functions']}
img=open('/home/claude/image/d2r95032.pe','rb').read()
e=struct.unpack_from('<I',img,0x3c)[0]; m=struct.unpack_from('<H',img,e+6)[0]; oo=e+24+struct.unpack_from('<H',img,e+20)[0]
for k in range(m):
    vs,rva,rs,ro=struct.unpack_from('<8sIIII',img,oo+40*k)[1:5]
    if rva<=va-0x140000000<rva+rs: G=img[ro+va-0x140000000-rva:][:K[va]]
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_64); md.detail=False
import re
def ins(c,base):
    r=[]
    for x in md.disasm(c,base):
        s=x.mnemonic+' '+x.op_str
        s=re.sub(r'\[rip[^\]]*\]','[rip]',s)
        if x.mnemonic=='call' and 'ptr' not in s and s[5:6]=='0': s='call X'
        elif x.mnemonic[0]=='j': s=x.mnemonic
        r.append(s)
    return r
g=ins(G,va); R=[]
for s,name in S.items():
    if flt not in name: continue
    h=20+40*(s-1); sz,ro=struct.unpack_from('<II',b,h+16)
    c=ins(b[ro:ro+sz],0)
    q=difflib.SequenceMatcher(None,c,g,autojunk=False)
    R.append((sum(x.size for x in q.get_matching_blocks()),-abs(sz-len(G)),sz,name,c))
R.sort(reverse=True,key=lambda t:t[:2])
print('original',len(G),'bytes',len(g),'insns')
for x in R[:n]: print(x[0],x[2],x[3][:60], '***' if x[4]==g else '')
import os
if os.environ.get('PRO'):
    from collections import Counter
    C=Counter()
    for x in R:
        ck=any('X' in s for s in x[4]) and any(s.startswith('xor rax, rsp') for s in x[4])
        C[(ck,x[2],' ; '.join(x[4][:4]))]+=1
    for k,v in sorted(C.items(),key=str): print(v,k)
if os.environ.get('TAB'):
    for x in sorted(R,key=lambda t:t[3]):
        ck=any(s.startswith('xor rax, rsp') for s in x[4]); p='push' if x[4][0].startswith('push') else 'home%d'%sum('mov qword ptr [rsp' in s for s in x[4][:3])
        print(x[3].split('@n_')[1].split('@')[0],'C' if ck else '-',p,x[2],x[0])
if os.environ.get('SHOW'):
    for x in R:
        if os.environ['SHOW'] in x[3]:
            print(x[3][:60])
            for t in difflib.unified_diff(x[4],g,lineterm='',n=1): print('  ',t)
            break
if os.environ.get('DIST'):
    import pickle; pickle.dump([(x[0],x[2],x[3],x[4]) for x in R],open(src[:-4]+'.pkl','wb')); pickle.dump(g,open(src[:-4]+'.g','wb'))
