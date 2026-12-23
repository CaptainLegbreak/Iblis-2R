"""clus.py build | near lo hi : 4-gram sets of instruction kinds for all functions; near lists open functions and their closest solved one"""
import sys,os,pickle
mode=sys.argv[1]; A=sys.argv[2:]; sys.argv=['x']
sys.path.insert(0,'/home/claude/iblis-2r/tools'); os.chdir('/home/claude/iblis-2r')
exec(open('/home/claude/scripts/argcheck.py').read().split("if __name__=='__main__'")[0])
from workqueue import *
P='/home/claude/exp/grams.pkl'
def sig(va):
    try: I=list(dis(va))
    except Exception: return None
    m=[]
    for i in I:
        o=i.op_str; k=i.mnemonic
        if k in('nop','int3'): continue
        t='m' if '[' in o else ''
        d=o.split('[')[1].split(']')[0].split()[-1] if '[' in o and 'rsp' not in o else ''
        m.append(k+t+d)
    return m
def job(a):
    va=a; m=sig(va)
    return va,m
if mode=='build':
    from multiprocessing import Pool
    import glob
    M=[x for x in os.listdir('queue/matched') if len(x)==9]
    rows=open_functions({'min_size':200,'max_size':1200},'2r-l18v')
    O=[r[1] for r in rows]
    part,n=int(A[0]),int(A[1])
    L=(['0x0000000'+x for x in M]+O)[part::n]
    R={}
    for va in L:
        m=sig(va)
        if m and 40<=len(m)<=400: R[va[-9:].upper()]=m
    pickle.dump(R,open(f'{P}.{part}','wb')); print(part,len(R))
