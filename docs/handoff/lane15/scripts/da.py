import where
import sys; import idx,json
fn={int(e[0],16):e[1] for e in json.load(open(where.REPO+'/build/functions.json'))['functions']}
for a in sys.argv[1:]:
    a,_,n=a.partition(':'); v=int(a,16); k=0
    print('==%X %d'%(v,fn.get(v,0)))
    for i in idx.md.disasm(idx.rd(v,fn.get(v,64)),v):
        print('%X %s %s'%(i.address,i.mnemonic,i.op_str)); k+=1
        if n and k>=int(n): break
