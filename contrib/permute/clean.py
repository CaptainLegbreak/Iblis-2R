# takes barriers and hand-written volatile accesses out of the kept sources, which the verifier refuses in a target (2026-12-22): clean.py OUT.jsonl [VA ...]
# Each use is replaced by a loop that vanishes, or taken out; the closest result a function is written as {va, src, best, had}. Feed it to walk.py: IN=OUT.jsonl walk.py LIST OUT2.
# Without VAs: every open attempted function whose source has one.
import sys,os,re,json,multiprocessing as mp
H=os.path.dirname(os.path.abspath(__file__)); sys.path[:0]=[H]
import steps,automut
ONCE='for (int nOnce = 1; nOnce; --nOnce) {}'
def variants(s):
    B=r'_ReadWriteBarrier\(\)\s*;'
    def bar(t,r):
        t=re.sub(r'\{ *void\s*\* *(\w+); if \([^{};]*\) \1 = (?:0|nullptr); else \1 = [^;]*; if \(\1\) (?:\{ *)?'+B+r'(?: *\})? *\}',r,t)
        t=re.sub(r'if \((?:[^(){};]|\([^(){};]*\)|\((?:[^(){};]|\([^(){};]*\))*\))*\) (?:\{ *'+B+r' *\}|'+B+')',r,t)
        return re.sub(r'(?<!void\) )'+B,r,t)
    T=r'(?:const )?[\w:]+(?: [\w:]+)*'
    def vol(t):
        t=re.sub(r'if \(VanishingLoop\(\d\)(?: != 1)?\) \*reinterpret_cast<volatile char\*>\(3\) = 0;',ONCE,t)
        t=re.sub(r'\*\((?:const )?(?:volatile '+T+r'\**|'+T+r'\** ?volatile) ?\*\)&\(([^()]*)\)',r'(\1)',t)
        t=re.sub(r'\*\((?:const )?(?:volatile '+T+r'\**|'+T+r'\** ?volatile) ?\*\)&([\w.\->]+(?:\[[^\]]*\])?)',r'\1',t)
        return re.sub(r'\bvolatile\s+|\s+volatile\b','',t) if steps.banned(t) else t
    def smp(t): return re.sub(r'\b(?:Sample[AB]_E|LoadB)\(','(',re.sub(r'(?m)^template\s*<[^\n]*(?:SampleA_E|SampleB_E|LoadB)[^\n]*\n','',t))
    out=[]
    for r in (ONCE,''):
        t=vol(smp(bar(s,r))); out.append(t)
    return [('c%d'%i,t) for i,t in enumerate(out) if not steps.banned(t)]
def go(v):
    p=f'{automut.R}/queue/attempted/{v}/best.cpp'; s=open(p,errors='replace').read()
    if not steps.banned(s): return None
    r=steps.ev(automut.va_key('0x'+v),variants(s))
    r.sort(key=lambda x:x[0]); return dict(va=v,src=r[0][2],best=r[0][0],had=steps.banned(s)) if r else dict(va=v,src=None,best=None,had=steps.banned(s))
if __name__=='__main__':
    os.chdir(automut.R); os.makedirs(automut.TMP,exist_ok=True); L=sys.argv[2:]
    if not L:
        done=set(os.listdir('queue/matched'))|set(os.listdir('queue/submitted'))|{x.split('.')[0] for x in os.listdir('queue/claimed')}
        L=[v for v in sorted(os.listdir('queue/attempted')) if v not in done and os.path.exists(f'queue/attempted/{v}/best.cpp')]
    with mp.Pool(int(os.environ.get('JOBS','2'))) as P, open(sys.argv[1],'w') as o:
        for r in P.imap_unordered(go,L):
            if r: o.write(json.dumps(r)+'\n'); o.flush()
