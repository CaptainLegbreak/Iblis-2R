"""fieldrefs.py DISP... : every instruction of the image with that displacement that writes, locks or exchanges it (all with ALL=1)"""
import sys,bisect,os; X=sys.argv[1:]; sys.argv=['x']; exec(open('/home/claude/scripts/argcheck.py').read().split("if __name__=='__main__'")[0])
vs=sorted((int(k,16),F[k]['size']) for k in F); starts=[a for a,_ in vs]; data=IM.read(0x1000,0x15e0000)
for d in X:
    pat=int(d,16).to_bytes(4,'little'); p=data.find(pat); n=0
    while p>=0:
        va=BASE+0x1000+p; k=bisect.bisect(starts,va)-1; f,sz=vs[k]
        if va<f+sz:
            for i in dis('0x%016X'%f):
                if i.address<=va<i.address+i.size:
                    n+=1
                    if os.environ.get('ALL') or i.mnemonic.startswith(('lock','xchg')) or (i.op_str.split(',')[0].endswith(']') and i.mnemonic not in('cmp','test')): print(d,hex(f),hex(i.address),i.mnemonic,i.op_str)
                    break
        p=data.find(pat,p+1)
    print(d,'refs',n)
