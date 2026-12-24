# tries the seed-roll shapes of docs/MATCHING_LESSONS.md ("Seed rolls") on unfinished sources: python contrib/permute/seedroll.py OUTDIR [VA ...]
# With no VA: every queue/attempted source that rolls the seed in one `unsigned int f(D2SeedStrc* pSeed)` and isn't matched or submitted yet.
# Prints the distance before and the best one after; the better sources go to OUTDIR/<VA>.cpp. Judge them with tools/match.py as usual.
import os,sys,re,glob,time,multiprocessing as mp
H=os.path.dirname(os.path.abspath(__file__)); R=os.path.dirname(os.path.dirname(H)); sys.path[:0]=[H]; os.chdir(R)
import steps,automut
SIG=re.compile(r'(?:__forceinline|inline|static)[\w ]*unsigned int\s+(\w+)\(D2SeedStrc\* pSeed\)\n\{\n.*?\n\}\n',re.S)
USIG=re.compile(r'(?:__forceinline|inline)[\w ]*unsigned int\s+(\w+)\(D2UnitStrc\* pUnit\)\n\{\n.*?6AC690C5.*?\n\}\n',re.S)
UT='union D2SeedValue\n{\n    unsigned long long lSeed;\n    struct\n    {\n        unsigned int nLowSeed;\n        unsigned int nHighSeed;\n    };\n};\n'
E='0x6AC690C5ull * pSeed->nLowSeed + pSeed->nHighSeed'
def body(k):
    u,o,r=k
    if u=='u':
        H='    pSeed->nHighSeed = tSeed.nHighSeed;\n'; L='    pSeed->nLowSeed = tSeed.nLowSeed;\n'
        return f'    D2SeedValue tSeed;\n    tSeed.lSeed = {E};\n'+(H+L if o=='h' else L+H)+'    return '+{'m':'pSeed->nLowSeed','n':'tSeed.nLowSeed'}[r]+';\n'
    H='    pSeed->nHighSeed = (unsigned int)(nSeed >> 32);\n'; L='    pSeed->nLowSeed = (unsigned int)nSeed;\n'
    return f'    unsigned long long nSeed = {E};\n'+(H+L if o=='h' else L+H)+'    return '+{'m':'pSeed->nLowSeed','n':'(unsigned int)nSeed'}[r]+';\n'
KS=['uhm','ulm','uhn','phn','pln']
LIMS={'cur':'''    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return ROLL(pSeed) % (unsigned int)nMax;
    return ROLL(pSeed) & (nMax - 1);
''','r1':'''    if (nMax <= 0)
        return 0;
    const unsigned int nRoll = ROLL(pSeed);
    if ((nMax - 1) & nMax)
        return nRoll % (unsigned int)nMax;
    return nRoll & (nMax - 1);
'''}
def grid(s):
    m=[x for x in SIG.finditer(s) if '6AC690C5' in x[0]]
    if len(m)!=1: return []
    m=m[0]; nm=m[1]; out=[]
    s0=re.sub(r'union D2SeedValue\n\{.*?\n\};\n','',s,flags=re.S); m=[x for x in SIG.finditer(s0) if '6AC690C5' in x[0]][0]
    a,b=s0[:m.start()],s0[m.end():]
    um=USIG.search(b)
    if um: b=b[:um.start()]+f'__forceinline unsigned int {um[1]}(D2UnitStrc* pUnit)\n{{\n    return UROLL(&pUnit->pSeed);\n}}\n'+b[um.end():]
    else: b=re.sub(r'return '+nm+r'\(&pUnit->pSeed\);','return UROLL(&pUnit->pSeed);',b,count=1)
    # drop an existing limited helper that rolls on the seed
    lm=re.search(r'(?:__forceinline|inline)[\w ]*\s(\w+)\(D2SeedStrc\* pSeed, int nMax\)\n\{\n.*?\n\}\n',b,re.S)
    ln='SEED_RollLimitedRandomNumber'
    if lm: ln=lm[1]; b=b[:lm.start()]+b[lm.end():]
    site=re.compile(nm+r'\(((?:&?\w+(?:->\w+)*))\) % (\w+)')
    for k in KS:
        for uk in ('=','pln','uhm'):
            if uk==k: continue
            for lk in ('pct','cur','r1'):
                if lk=='pct' and lm: b2=b; use='cur'
                else: b2=b; use=lk
                d=UT+'__forceinline unsigned int '+nm+'(D2SeedStrc* pSeed)\n{\n'+body(k)+'}\n'
                if uk!='=': d+=f'__forceinline unsigned int {nm}Low(D2SeedStrc* pSeed)\n{{\n'+body(uk)+'}\n'
                if use!='pct' or lm: d+=f'__forceinline unsigned int {ln}(D2SeedStrc* pSeed, int nMax)\n{{\n'+LIMS['cur' if use=='pct' else use].replace('ROLL',nm)+'}\n'
                if lk!='pct': b2=site.sub(ln+r'(\1, \2)',b2)
                out.append(((k,uk,lk),a+d+b2.replace('UROLL',nm if uk=='=' else nm+'Low')))
    return out
def job(a):
    va,s=a; g=grid(s)
    if not g: return va,None
    r=steps.ev(automut.va_key('0x'+va),[(('base',),s)]+g); r.sort(key=lambda x:x[0])
    return va,r
if __name__=='__main__':
    out=os.path.abspath(sys.argv[1]); os.makedirs(out,exist_ok=True); os.makedirs(automut.TMP,exist_ok=True); want=[v.upper().replace('0X','').lstrip('0') for v in sys.argv[2:]]
    T=[]
    for f in glob.glob('queue/attempted/*/best.cpp'):
        v=f.split('/')[2]; s=open(f,errors='ignore').read()
        if want and v not in want or '6AC690C5' not in s: continue
        if not want and any(os.path.exists(f'queue/{q}/{v}') for q in ('matched','submitted')): continue
        if grid(s): T.append((v,s))
    print(len(T),'sources',flush=True)
    with mp.Pool(2) as P:
        for va,r in P.imap_unordered(job,sorted(T,key=lambda x:len(x[1]))):
            if not r: print(va,'nothing compiled'); continue
            base=[x[0] for x in r if x[1]==('base',)]
            print(va,'before',base,'best',r[0][0],r[0][1],flush=True)
            if r[0][1]!=('base',): open(f'{out}/{va}.cpp','w').write(r[0][2])
