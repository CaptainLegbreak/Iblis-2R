# cold.py VA... : loop heads padded or not (profile-cold functions have no padding and skip the global load sharing)
import sys; sys.path.insert(0,'/root/scripts'); import scanmem as M
F={int(f[0],16):f[1] for f in M.F}
def info(va):
    n=F[va]; o=M.off(va-0x140000000); L=list(M.md.disasm(M.data[o:o+n],va)); heads=set()
    for i in L:
        if i.mnemonic.startswith('j') and i.op_str.startswith('0x'):
            t=int(i.op_str,16)
            if va<=t<i.address: heads.add(t)
    pad=al=0
    for k,i in enumerate(L):
        if i.address in heads:
            if k and L[k-1].mnemonic=='nop': pad+=1
            elif i.address%16==0: al+=1
    return n,len(heads),pad,al
if __name__=='__main__':
    for v in sys.argv[1:]:
        va=int(v,16); print('%X size %d loops %d padded %d aligned %d'%((va,)+info(va)))
