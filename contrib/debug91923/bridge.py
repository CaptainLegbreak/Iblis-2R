import pickle,struct,re,collections,json,bisect,sys
sys.path.insert(0,'/home/claude/scripts'); B=0x140000000
import match311 as M
good,fnas,calls,lam=pickle.load(open('harvest.pkl','rb'))
im,fn,(t0,t1)=M.load('/mnt/user-data/uploads/Downloads/game93847_d2rloader_image.pe')
import pefile; p=pefile.PE('/mnt/user-data/uploads/Downloads/game93847_d2rloader_image.pe',fast_load=True)
for s in p.sections: print(s.Name,hex(s.VirtualAddress),hex(s.Misc_VirtualSize))
def st(a):
    a-=B
    if not 0<a<len(im): return None
    b=im[a:a+400].split(b'\0')[0]; return b.decode('latin1') if all(31<c<127 for c in b) else None
af=im.find(b'Assertion Failed\0')+B; pat=struct.pack('<Q',af); rec={}; i=im.find(pat)
while i>=0:
    f,l=struct.unpack_from('<QQ',im,i-24); e=struct.unpack_from('<Q',im,i+8)[0]
    if st(f) and st(e): rec[i-24]=(st(f),l,st(e))
    i=im.find(pat,i+8)
print('93847 records',len(rec),list(rec.values())[:2])
F=sorted(fn.items()); S=[a for a,_ in F]
def of(a):
    i=bisect.bisect_right(S,a)-1; return F[i][0] if i>=0 and a<F[i][1] else None
L={}; 
for m in re.finditer(rb'[\x48\x4c]\x8d[\x05\x0d\x15\x1d\x25\x2d\x35\x3d]',im[t0:t1]):
    a=m.start()+t0; t=a+7+struct.unpack_from('<i',im,a+3)[0]
    if t in rec: L[of(a) or a]=t
pf=collections.defaultdict(list)
for m in re.finditer(rb'[\xe8\xe9]',im[t0:t1]):
    a=m.start()+t0
    if a+5>t1: break
    t=a+5+struct.unpack_from('<i',im,a+1)[0]
    if t in L and of(a) and of(a)!=t: pf[of(a)].append(rec[L[t]])
print('lambdas',len(L),'functions',len(pf))
base=lambda f:f.replace('\\','/').split('/Source/')[-1].lower().split('/package_cache/')[-1]
key=lambda r:(base(r[0]),r[2].replace('BC_ASSERT: ',''))
D={f:[key(r[1:]) for r in v] for f,v in fnas.items()}; lineD={f:[(key(r[1:]),r[2]) for r in v] for f,v in fnas.items()}
idx=collections.defaultdict(set)
for f,v in D.items():
    for k in v: idx[k].add(f)
# within a file line shift is small: pick debug function whose asserts at nearest lines agree
out={}; amb=0
for a,v in pf.items():
    sc=collections.Counter()
    for r in v:
        if 'package_cache' in r[0]: continue
        for f in idx.get(key(r),()):
            d=min(abs(l-r[1]) for k,l in lineD[f] if k==key(r)); sc[f]+=1/(1+d/10)
    if sc:
        m=sc.most_common(2)
        if len(m)==1 or m[0][1]>1.5*m[1][1]: out[a]=(m[0][0],round(m[0][1],2))
        else: amb+=1
rv=collections.defaultdict(list)
for a,(f,s) in out.items(): rv[f].append((s,a))
one={a:f for a,(f,s) in out.items() if max(rv[f])[1]==a}
print('93847 functions paired to Debug',len(out),'one to one',len(one),'ambiguous',amb)
d=json.load(open('/home/claude/iblis-dev/build/d2r93847.json')); p95={int(x['va93847'],16)-B:(int(x['va'],16)-B,x['confidence']) for x in d['pairs']}
z={p95[a][0]:(f,a) for a,f in one.items() if a in p95}; print('95032 functions paired to Debug',len(z),collections.Counter(p95[a][1] for a in one if a in p95))
pickle.dump((one,z),open('bridge.pkl','wb'))
