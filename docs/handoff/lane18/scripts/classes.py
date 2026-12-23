import sys,os,re,collections,difflib,pickle
sys.argv=['x']; sys.path.insert(0,'/home/claude/scripts'); import perm; from perm import *
L=[l.split() for l in open('/home/claude/exp/near_list.txt')]; L=[v for d,v in L if os.path.exists(f'/home/claude/iblis-2r/queue/attempted/{v}/best.cpp') and int(d)<=int(os.environ.get('MAXD','14'))]
d=PW+'/w/cls'; os.makedirs(d,exist_ok=True); C=collections.defaultdict(list)
for k in range(0,len(L),45):
    fs=[]
    for v in L[k:k+45]:
        p=f'{d}/x{v}.cpp'; open(p,'w').write(open(f'queue/attempted/{v}/best.cpp',errors='replace').read()); fs.append(p)
    done=compile_units(fs)
    for v,p in zip(L[k:k+45],fs):
        if not done[p]: continue
        va='0x%016X'%int(v,16)
        try:
            o=Obj(done[p]); f=target_sym(o,p,va); defs,refs=markers(p); c=match.Comparer(img(),o,defs,refs)
            o2,_=ltcg.strip(o,f,c.marker_for,ltcg.table(False))
            if o2: o=o2; f=o.symbols[f['idx']]
            if pgo.interesting(o,f):
                o2,_=pgo.normalise(o,f)
                if o2: o=o2; f=o.symbols[f['idx']]
            sec,a,b=o.extent(f); X=norm(md.disasm(sec['data'][a:b],0)); A,_=imnorm(va)
        except Exception as e: continue
        dl=[l for l in difflib.ndiff(A,X) if l[0] in '+-']
        key=' ; '.join(re.sub(r'0x[0-9a-f]+','N',REG.sub('R',l)) for l in dl[:6])
        C[key].append((v,' ; '.join(dl[:4])))
pickle.dump(dict(C),open('/home/claude/exp/classes.pkl','wb'))
for k,x in sorted(C.items(),key=lambda x:-len(x[1]))[:45]: print(len(x),'|',k[:150],'||',' '.join(v for v,_ in x[:6]),'|',x[0][1][:150])
