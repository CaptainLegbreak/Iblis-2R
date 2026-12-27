"""evidence of every function of both programs: calls, data, strings, constants -> ev2.pkl"""
import sys,os,re,json,struct,pickle,collections,time
from multiprocessing import Pool
import gen,judge
from judge import R,FN,common
import capstone
BASE=0x140000000
D=common.Image('/root/image/d2r91923-debug.exe'); I=judge.IMG
def flist(img,which):
    if which=='R': return [(int(k,16)-BASE,v['size']) for k,v in FN.items() if v.get('size')]
    return [(int(x[0],16)-BASE,x[1]) for x in json.load(open(gen.DBG+'/build/functions.json'))['functions']]
def imps(img):
    out={}; rva,_=img.dirs[1]; o=0
    try:
        while True:
            a,_,_,n,b=struct.unpack('<5I',img.read(rva+o,20)); o+=20
            if not n: break
            i=0
            while True:
                q=struct.unpack('<Q',img.read((a or b)+8*i,8))[0]
                if not q: break
                if not q>>63: out[b+8*i]=img.cstr((q&0x7fffffff)+2,120)
                i+=1
    except Exception as e: print('imports',e)
    return out
def thunk(img,t):
    try:
        k=0
        while img.read(t,1)==b'\xe9' and k<3: t=t+5+struct.unpack('<i',img.read(t+1,4))[0]; k+=1
    except ValueError: pass
    return t
def work(a):
    which,fs=a; img=I if which=='R' else D; md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_64); out={}
    text=[(va,va+max(vs,rs)) for n,va,vs,rp,rs in img.secs if n.startswith('.text') or n=='.itext']
    isc=lambda t: any(x<=t<y for x,y in text)
    for f,z in fs:
        if z>60000: z=60000
        c=[]
        for ad,sz,mn,op in md.disasm_lite(img.read(f,z),BASE+f):
            ad-=BASE
            if mn=='call' or (mn[0]=='j'):
                if op.startswith('0x'):
                    t=int(op,16)-BASE
                    if not f<=t<f+z:
                        t=thunk(img,t)
                        c.append(('c',t))
                    continue
            m=re.search(r'\[rip ([+-]) (0x[0-9a-f]+|\d+)\]',op)
            if m:
                t=ad+sz+(int(m[2],0) if m[1]=='+' else -int(m[2],0))
                if isc(t):
                    t=thunk(img,t)
                    c.append(('f',t))
                else: c.append(('d',t))
            else:
                for x in re.findall(r'0x[0-9a-f]{3,16}\b',op):
                    v=int(x,16)
                    if '[' in op and x in op[op.index('['):op.index(']')]: 
                        if v>=0x100 and 'rsp' not in op and 'rbp' not in op: c.append(('o',v))
                    elif v>=0x100 and mn not in('sub','add') or v>0x10000: c.append(('i',v))
        out[f]=c
    return which,out
def main():
    t=time.time(); jobs=[]
    for w,img in (('R',I),('D',D)):
        l=flist(img,w); l.sort(); l=[l[i:i+400] for i in range(0,len(l),400)]; jobs+=[(w,x) for x in l]
    E={'R':{},'D':{}}
    with Pool(3) as p:
        for w,o in p.imap_unordered(work,jobs): E[w].update(o)
    pickle.dump((E['R'],E['D'],imps(I),imps(D)),open('ev2.pkl','wb')); print(len(E['R']),len(E['D']),time.time()-t)
if __name__=='__main__': main()
