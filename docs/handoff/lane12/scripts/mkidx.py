import sys,json,re,pickle,multiprocessing as mp
sys.path.insert(0,'/home/claude/iblis-2r/tools')
import workqueue as w
from common import *
import capstone
def norm(m,o):
    o=re.sub(r'rip [+-] 0x[0-9a-f]+','rip',o)
    if m[0]=='j' or m=='call':
        if '[' not in o: o=''
    o=re.sub(r'\b0x14[0-9a-f]{7}\b','ADDR',o)
    return m+' '+o
regre=re.compile(r'\b(r[a-ds][xipl]|r[sd]i|rbp|r\d+[dwb]?|e[a-ds][xipl]|e[sd]i|ebp|[a-d]x|[a-d]l|[sd]il?|bpl?|xmm\d+)\b')
def cls(r):
    return 'X' if r.startswith('xmm') else 'R'
def work(ch):
    img=Image(settings()['image']); md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_64); out={}
    for va,size in ch:
        try: b=img.read(int(va,16)-0x140000000,size)
        except Exception as e:
            continue
        L=[];n=0
        for a,s,m,o in md.disasm_lite(bytes(b),int(va,16)):
            L.append(regre.sub(lambda k:cls(k.group(1)),norm(m,o)))
        g=set(hash_(tuple(L[i:i+4])) for i in range(len(L)-3))
        out[va]=(size,len(L),g)
    return out
import hashlib
def hash_(t): return int.from_bytes(hashlib.md5('|'.join(t).encode()).digest()[:6],'little')
if __name__=='__main__':
    funcs=w.functions(); st=w.queue_state(); op={x[0]:x for x in json.load(open('/root/open.json'))}
    todo=[]
    for va,f in funcs.items():
        s=f['size']
        if va in op and 100<=s<=1500: todo.append((va,s))
        elif st.get(va,(None,))[0] in('submitted','matched') and 100<=s<=2500: todo.append((va,s))
    print(len(todo),sum(x[1] for x in todo))
    ch=[todo[i:i+500] for i in range(0,len(todo),500)]
    res={}
    with mp.Pool(4) as p:
        for r in p.imap_unordered(work,ch): res.update(r)
    pickle.dump(res,open('/root/sim/g.pkl','wb')); print(len(res))
