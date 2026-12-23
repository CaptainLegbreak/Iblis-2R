# scanre.py REGEX [lo hi] : functions whose joined listing matches; prints state
import json,re,sys,os
sys.path.insert(0,'/root/scripts'); import scanmem as M
from multiprocessing import Pool
RX=re.compile(sys.argv[1]); lo=int(sys.argv[2],16) if len(sys.argv)>2 else 0; hi=int(sys.argv[3],16) if len(sys.argv)>3 else 1<<60
def job(f):
    va=int(f[0],16); n=f[1]
    if not lo<=va<hi or n>3000: return
    o=M.off(va-0x140000000); s='\n'.join(i.mnemonic+' '+i.op_str for i in M.md.disasm(M.data[o:o+n],va))
    if RX.search(s): return va,n
if __name__=='__main__':
    with Pool(4) as p: R=[r for r in p.imap(job,M.F,chunksize=200) if r]
    for va,n in R:
        k='%X'%va; st='matched' if os.path.isdir('queue/matched/'+k) else 'submitted' if os.path.isdir('queue/submitted/'+k) else 'attempted' if os.path.isdir('queue/attempted/'+k) else 'open'
        print(k,n,st)
