# event streams (strings, imports, calls) per function for Debug and Release 91923
import sys; sys.path.insert(0,'.'); sys.path.insert(0,'/home/claude/scripts')
import struct,re,collections,pickle,bisect,pefile
def imports(path):
    p=pefile.PE(path,fast_load=True); p.parse_data_directories([1]); return {x.address-0x140000000:x.name.decode() if x.name else 'ord' for d in p.DIRECTORY_ENTRY_IMPORT for x in d.imports}, [(s.Name.rstrip(b'\0').decode(),s.VirtualAddress,s.Misc_VirtualSize) for s in p.sections]
D='/mnt/user-data/uploads/Downloads/'
def cstr(im,a,lo,hi):
    if not lo<=a<hi: return None
    e=im.find(b'\0',a,a+400); b=im[a:e] if e>0 else b''
    if len(b)>=5 and all(31<c<127 or c in(9,10,13) for c in b): return b.decode()
    w=im[a:a+200].split(b'\0\0')[0]
    if len(w)>=9 and all(w[k]==0 for k in range(1,len(w),2)) and all(31<c<127 for c in w[::2]): return 'L'+w[::2].decode()
def events(im,t0,t1,F,imp,lo,hi,thunk):
    st=[f[0] for f in F]; S=set(st); ev=collections.defaultdict(list)
    for m in re.finditer(rb'\xe8|[\x48\x4c]\x8d[\x05\x0d\x15\x1d\x25\x2d\x35\x3d]|\xff[\x15\x25]|\xe9',im[t0:t1]):
        a=m.start()+t0; g=m.group()
        n=7 if len(g)==3 else 6 if len(g)==2 else 5
        if a+n>t1: continue
        t=a+n+struct.unpack_from('<i',im,a+n-4)[0]
        if n==7:
            if t in S and t0<=t<t1: x=('f',t)
            else:
                s=cstr(im,t,lo,hi)
                if s is None: continue
                x=('s',s)
        elif n==6:
            if t not in imp: continue
            x=('i',imp[t])
        else:
            if not t0<=t<t1: continue
            t=thunk(t)
            if t not in S: continue
            x=('c',t)
        i=bisect.bisect_right(st,a)-1
        if i<0 or a>=F[i][1]: continue
        if g==b'\xe9' and st[i]==x[1]: continue
        ev[st[i]].append(x)
    return dict(ev)
if __name__=='__main__':
    import dbgfn
    ib,sb=imports(D+'d2r.exe'); 
    E1=events(dbgfn.im,dbgfn.T0,dbgfn.T1,dbgfn.F,ib,0x5b80000,0x5b80000+0x3dc179b,dbgfn.thunk); print('debug',len(E1),flush=True)
    import match311 as M
    im,fn,(t0,t1)=M.load(D+'d2r (1).exe'); ir,_=imports(D+'d2r (1).exe')
    E2=events(im,t0,t1,sorted(fn.items()),ir,0x154e000,0x154e000+0x34d6f4,lambda a:a); print('release',len(E2))
    pickle.dump((E1,E2,{a:b-a for a,b in dbgfn.F},{a:b-a for a,b in fn.items()}),open('ev.pkl','wb'))
