"""w4.py file... : warnings that the verifier sends back (unused locals, code that can't be reached, uninitialised reads, missing returns)"""
import sys,re,os,shutil
import judge
BADW='C4189 C4101 C4700 C4701 C4702 C4703 C4715 C4716'.split()
def check(p):
    q=f'/tmp/w4_{os.getpid()}.cpp'; shutil.copy(p,q)
    ok,o=judge.common.compile_unit(q,q[:-4]+'.obj',['/W4'])
    T=open(p,errors='replace').read().split('\n'); r=[]
    for m in re.finditer(r'\((\d+)\)\s*: warning (C\d+): ([^\n]*)',o):
        if m[2] in BADW: r.append((m[2],int(m[1]),m[3][:90],T[int(m[1])-1].strip()[:110] if int(m[1])<=len(T) else ''))
    return sorted(set(r))
if __name__=='__main__':
    from multiprocessing import Pool
    for p,r in zip(sys.argv[1:],Pool(3).imap(check,sys.argv[1:])):
        print(p.split('/')[-2] if p.endswith('candidate.cpp') or p.endswith('best.cpp') else p,len(r))
        for x in r[:6]: print('    ',x)
