"""port.py SRC DST: the 95032 tree at SRC rewritten for 91923 into DST (a worktree of branch r91923)."""
import os,re,sys,json,pickle,subprocess,shutil,collections
SRC,DST=sys.argv[1:3]; B=0x140000000
to,near,M,amb,_=pickle.load(open('/home/claude/work311/port/map.pkl','rb')); M[0x182CC88]=0x173FF88; M[0x156F43C]=0x14E0DFC; fn=dict(to); fn.update({a:q[0] for a,q in near.items()})
pat=re.compile(r'(?<![0-9A-Fa-f])(0{7})?(14[0-2][0-9A-Fa-f]{6})(?![0-9A-Fa-f])'); un=collections.Counter()
def sub1(m):
    a=int(m.group(2),16)-B
    if a not in M:
        if a>0x1000: un[a]+=1
        return m.group(0)
    s='%09X'%(M[a]+B); s=s if m.group(2).upper()==m.group(2) else s.lower(); return (m.group(1) or '')+s
def text(t,other=True):
    if other and '93847' in t: return '\n'.join(l if '93847' in l else pat.sub(sub1,l) for l in t.split('\n'))
    return pat.sub(sub1,t)
SKIP=re.compile(r'^(work/|contrib/debug91923/|docs/(BUILD91923\.md|grid\.svg|index\.html)|build/(config|functions|missing|protected|units|callgraph|families|imports|start_values|registry|members|\.member_probes|verified_state|r91923)\.json|build/\.member|queue/claimed/|tools/survey\.py$|tools/common\.py$|tools/pair91923\.py|tools/setup\.py|refs/.*unpaired|refs/.*inline)')
files=subprocess.run(['git','ls-files'],cwd=SRC,capture_output=True,text=True).stdout.split('\n')[:-1]
c=collections.Counter()
for d in('queue','Source','refs'): 
    p=os.path.join(DST,d); q=p+'.old%d'%os.getpid()
    if os.path.isdir(p): os.rename(p,q); subprocess.run(['rm','-rf',q])
for f in files:
    if SKIP.match(f):
        if f.startswith('refs/'): 
            os.makedirs(os.path.dirname(os.path.join(DST,f)),exist_ok=True); shutil.copy(os.path.join(SRC,f),os.path.join(DST,f))
        c['skip']+=1; continue
    g=f; m=re.match(r'^(queue/(?:matched|attempted|submitted|equivalent|untried)/|refs/d2r93847/)([0-9A-F]{9})(.*)$',f)
    if m:
        a=int(m.group(2),16)-B
        if a not in fn:
            c['gone '+m.group(1)]+=1
            if m.group(1)=='queue/matched/' and m.group(3)=='/candidate.cpp': g='refs/d2r95032/%s.cpp'%m.group(2)      # as it was
            else: continue
            os.makedirs(DST+'/refs/d2r95032',exist_ok=True); shutil.copy(os.path.join(SRC,f),os.path.join(DST,g)); continue
        if re.match(r'/previous\d+\.cpp',m.group(3)): c['previous']+=1; continue
        g='%s%09X%s'%(m.group(1),fn[a]+B,m.group(3))
    if f.startswith(('tools/','contrib/')): g=pat.sub(sub1,f)
    p=os.path.join(SRC,f)
    if not os.path.exists(p): continue
    raw=open(p,'rb').read(); o=os.path.join(DST,g); os.makedirs(os.path.dirname(o),exist_ok=True)
    try: t=raw.decode('utf-8')
    except UnicodeDecodeError: open(o,'wb').write(raw); c['binary']+=1; continue
    if f=='build/d2r93847.json':
        j=json.loads(t); j['addresses']={k:v2 for k,v in j['addresses'].items() for v2 in[pat.sub(sub1,v)]}
        for q in j['pairs']: q['va']=pat.sub(sub1,q['va']); q.pop('source93847',None) if 0 else None
        j['pairs']=[q for q in j['pairs']]; t=json.dumps(j,indent=1)
    elif f=='build/d2r93847_compiled.json':
        j=json.loads(t); [v.__setitem__('va',pat.sub(sub1,v['va'])) for v in j['results'].values() if v.get('va')]; t=json.dumps(j,indent=1)
    elif f.startswith('refs/d2r93847/'): pass
    elif g.startswith('queue/') : t=pat.sub(sub1,t) if g.endswith('.json') else text(t)
    else: t=text(t)
    if g.startswith(('queue/','Source/')) and '3_4_0' in t: t=t.replace('3_4_0','3_1_1')
    open(o,'w',encoding='utf-8',newline='').write(t); c['ported']+=1
    if raw[:2]==b'#!' : shutil.copymode(p,o)
print(c); print('unmapped addresses kept',len(un),sum(un.values()))
