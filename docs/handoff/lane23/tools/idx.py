import os,sys,re,json,struct,pickle,collections,multiprocessing as mp
from where import REPO as R
import capstone
img=open(json.load(open(os.path.expanduser('~/.iblis-2r.json')))['image'],'rb').read()
pe=struct.unpack_from('<I',img,0x3c)[0]; ns=struct.unpack_from('<H',img,pe+6)[0]; opt=struct.unpack_from('<H',img,pe+20)[0]
secs=[struct.unpack_from('<8sIIII',img,pe+24+opt+i*40) for i in range(ns)]
def rd(va,n):
    rva=va-0x140000000
    for s in secs:
        if s[2]<=rva<s[2]+max(s[1],s[3]): o=rva-s[2]+s[4]; return img[o:o+n]
    return b''
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_64)
REG=re.compile(r'\b(r(?:[abcd]x|[sd]i|bp|\d+)|e(?:[abcd]x|[sd]i|bp)|r\d+[dwb]|[abcd][lx]|[sd]il?|bpl?|xmm\d+)\b')
def cls(m):
    s=m.group(1)
    return 'X' if s[0]=='x' else 'R'
def body(a):
    va,n=a; toks=[]; refs=set()
    for i in md.disasm(rd(va,n),va):
        s=i.op_str
        m=re.search(r'\[rip ([+-]) (0x[0-9a-f]+)\]',s)
        if m:
            t=i.address+i.size+(int(m[2],16) if m[1]=='+' else -int(m[2],16)); refs.add(t); s=s.replace(m[0],'[G%X]'%t)
        if i.mnemonic=='call' and s.startswith('0x'): refs.add(int(s,16)); s='F'+s[2:].upper()
        elif i.mnemonic[0]=='j' and s.startswith('0x'):
            t=int(s,16)
            if not va<=t<va+n: refs.add(t); s='F'+s[2:].upper()
            else: s='T'
        s=REG.sub(cls,s); s=re.sub(r'\[rsp[^\]]*\]|\[rbp[^\]]*\]','[S]',s)
        toks.append(i.mnemonic+' '+s)
    return va,toks,refs
if __name__=='__main__':
    fn=json.load(open(R+'/build/functions.json'))['functions']
    l=[(int(e[0],16),e[1]) for e in fn if 40<=e[1]<=6000]
    with mp.Pool(4) as p: r=p.map(body,l,chunksize=200)
    pickle.dump({v:(t,x) for v,t,x in r},open(os.path.expanduser('~/idx.pkl'),'wb'))
    print(len(r))
