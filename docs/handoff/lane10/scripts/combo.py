# combo.py VA [SECS] [-a axesfile]: tries every combination of small source axes on /home/claude/new/VA.cpp; keeps the best in /tmp/combo/VA.cpp
import sys,subprocess,os,shutil,itertools,time,random,concurrent.futures as cf,queue,hashlib,re
va=sys.argv[1]; secs=int(sys.argv[2]) if len(sys.argv)>2 and sys.argv[2].isdigit() else 60
base=open('/home/claude/new/%s.cpp'%va).read()
AX=[]
def ax(*alts): AX.append(alts)   # each alt a list of (old,new); first alternative is the source as it stands
R0='    unsigned long long nSeed = 0x6AC690C5ull * pSeed->nLowSeed + pSeed->nHighSeed;\n'
ax([],*[[(R0,x)] for x in ('    unsigned long long nSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;\n',
'    const unsigned int nHigh = pSeed->nHighSeed;\n    unsigned long long nSeed = 0x6AC690C5ull * pSeed->nLowSeed + nHigh;\n',
'    unsigned long long nSeed = pSeed->nHighSeed;\n    nSeed += 0x6AC690C5ull * pSeed->nLowSeed;\n',
'    unsigned long long nSeed = pSeed->nLowSeed;\n    nSeed = nSeed * 0x6AC690C5ull + pSeed->nHighSeed;\n',
'    const D2SeedStrc tSeed = *pSeed;\n    unsigned long long nSeed = 0x6AC690C5ull * tSeed.nLowSeed + tSeed.nHighSeed;\n',
'    const unsigned int nLow = pSeed->nLowSeed;\n    const unsigned int nHigh = pSeed->nHighSeed;\n    unsigned long long nSeed = 0x6AC690C5ull * nLow + nHigh;\n')])
S0='    pSeed->nHighSeed = (unsigned int)(nSeed >> 32);\n    pSeed->nLowSeed = (unsigned int)nSeed;\n'
ax([],[(S0,'    pSeed->nLowSeed = (unsigned int)nSeed;\n    pSeed->nHighSeed = (unsigned int)(nSeed >> 32);\n')])
if 'const unsigned long long nDifficulty = ' in base: ax([],[('const unsigned long long nDifficulty = ','const unsigned char nDifficulty = ')])
elif 'const unsigned char nDifficulty = ' in base: ax([],[('const unsigned char nDifficulty = ','const unsigned long long nDifficulty = ')])
if '    D2_ASSERT(pUnit);\n    D2' in base or base.count('    D2_ASSERT(pUnit);\n')>1:
    i=base.rindex('// 0x'); t=base[i:]
    if '    D2_ASSERT(pUnit);\n' in t: ax([],[(t,t.replace('    D2_ASSERT(pUnit);\n','',1))])
if 'const int bCombat = pAiTickParam->bCombat;' in base: ax([],[('    const int bCombat = pAiTickParam->bCombat;\n',''),('(bCombat)','(pAiTickParam->bCombat)'),('(!bCombat)','(!pAiTickParam->bCombat)')])
Z='''inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)'''
if '    return ITEMS_RollRandomNumber(pUnit) % 100;' in base: ax([],[('    return ITEMS_RollRandomNumber(pUnit) % 100;','    D2_ASSERT(pUnit);\n    return SEED_RollRandomNumber(&pUnit->pSeed) % 100;')],[('inline int RollPercent','inline unsigned int RollPercent'),('(RollPercent(pUnit) <','((int)RollPercent(pUnit) <')])
if '-a' in sys.argv: exec(open(sys.argv[sys.argv.index('-a')+1]).read())
C=list(itertools.product(*[range(len(a)) for a in AX])); random.seed(1)
C.sort(key=lambda c:(sum(1 for x in c if x),random.random()))
Q=queue.Queue(); [Q.put(i) for i in (1,2,3,4)]
seen={}; best=(-1,None,''); t0=time.time(); done=0
def run(c):
    s=base
    for a,x in zip(AX,c):
        for o,n in a[x]: s=s.replace(o,n)
    h=hashlib.md5(s.encode()).hexdigest()
    if h in seen or time.time()-t0>secs: return c,None,None,s
    seen[h]=1
    i=Q.get(); r='/home/claude/w%d'%i; w=r+'/work/'+va; os.makedirs(w,exist_ok=True); open(w+'/candidate.cpp','w').write(s)
    if os.path.exists(w+'/candidate.obj'): os.remove(w+'/candidate.obj')
    e={k:v for k,v in os.environ.items() if k!='TMPDIR'}; e['TZ']='UTC'
    o=subprocess.run(['python3',r+'/tools/match.py','0x'+va,'--scratch'],capture_output=True,text=True,cwd=r,env=e); L=(o.stdout+o.stderr).splitlines()[1:]
    n=0; msg=L[0] if L else '?'
    if msg.startswith('DIFF'):
        g=subprocess.run(['python3','/home/claude/s/cmp.py',va,'full','root='+r],capture_output=True,text=True).stdout.splitlines()
        m=re.search(r'(\d+) equal',g[0]) if g else None; n=int(m.group(1)) if m else 0; m2=re.search(r'ours (\d+) bytes, original (\d+)',g[0]) if g else None
        n=n*10-(min(9,abs(int(m2.group(1))-int(m2.group(2)))) if m2 else 9); msg=g[0] if g else ''
        dr=[l for l in L if 'removed' in l]
        if dr and 'differ' in dr[0]: msg+=' | '+dr[0][-60:]
    elif msg.startswith(('EQUAL','INCONS')): n=10**6
    Q.put(i); return c,n,msg,s
with cf.ThreadPoolExecutor(4) as ex:
    fs=[ex.submit(run,c) for c in C]
    for f in cf.as_completed(fs):
        c,n,m,s=f.result()
        if n is None: continue
        done+=1
        if n>best[0]: best=(n,c,m); os.makedirs('/tmp/combo',exist_ok=True); open('/tmp/combo/%s.cpp'%va,'w').write(s)
        if n>=10**6: secs=0
print(va,'%d/%d'%(done,len(C)),best[1],best[2])
