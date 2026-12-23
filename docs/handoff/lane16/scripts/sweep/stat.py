import sys,struct,json
sys.path.insert(0,'/root/sweep'); import xref as X
D=X.D;pe=X.pe; rva,sz=struct.unpack_from('<II',D,pe+24+112+24); o=X.off(rva); P={struct.unpack_from('<I',D,o+12*i)[0]+X.B for i in range(sz//12)}
F=json.load(open('/home/claude/iblis-2r/build/functions.json'))['functions']; n=sum(int(e[0],16) in P for e in F); print(n,len(F)-n)
p=json.load(open('/home/claude/iblis-2r/build/codex_pairs.json'))['pairs']; M={int(e[0],16) for e in F if e[2]=='missing'}
q=p if isinstance(p,list) else list(p.items()); print(q[0]); ks=[int(k,16) if isinstance(k,str) else 0 for k in (p if isinstance(p,dict) else [x.get('va') for x in p])]; print(len(set(ks)), len(set(ks)&M), len(set(ks)&{int(e[0],16) for e in F}))
