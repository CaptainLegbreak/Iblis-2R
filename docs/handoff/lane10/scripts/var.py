#!/usr/bin/env python3
# var.py VA base.cpp [keep]: variants (name,[(old,new)..]) as a python list on stdin, tried 4 at a time in shadow roots.
import sys,subprocess,os,shutil,concurrent.futures as cf,queue,glob
va=sys.argv[1]; base=open(sys.argv[2]).read(); _t=sys.stdin.read()
if 'V=' in _t: _g={}; exec(_t,_g); V=_g['V']
else: V=eval(_t)
Q=queue.Queue(); [Q.put(i) for i in (1,2,3,4)]
os.makedirs('/tmp/v_'+va,exist_ok=True)
def run(x):
    k,(name,reps)=x; s=base; miss=''
    for a,b in reps:
        if a not in s: miss=' MISSING '+a[:40]
        s=s.replace(a,b)
    i=Q.get(); r='/home/claude/w%d'%i; w=r+'/work/'+va; os.makedirs(w,exist_ok=True)
    open(w+'/candidate.cpp','w').write(s); shutil.copy(w+'/candidate.cpp','/tmp/v_%s/%d.cpp'%(va,k))
    if os.path.exists(w+'/candidate.obj'): os.remove(w+'/candidate.obj')
    e={k2:v for k2,v in os.environ.items() if k2!='TMPDIR'}; e['TZ']='UTC'
    o=subprocess.run(['python3',r+'/tools/match.py','0x'+va,'--scratch'],capture_output=True,text=True,cwd=r,env=e); o=o.stdout+o.stderr
    L=o.splitlines()[1:]
    c=''
    if L and L[0].startswith('DIFF'):
        c=subprocess.run(['python3','/home/claude/s/cmp.py',va,'full','root='+r],capture_output=True,text=True).stdout; open('/tmp/v_%s/%d.txt'%(va,k),'w').write(c); c=c.splitlines()[:1]
        c=c[0] if c else ''
        d=[l for l in L if 'removed:' in l]; c+=' | '+(d[-1].split('removed:')[-1][:90] if d else L[1][:110] if len(L)>1 else '')
    elif L[1:2]: c=L[1][:200]+' '+(L[2][:200] if len(L)>2 and L[0]!='EQUAL' else '')
    Q.put(i); return '%d %s%s | %s | %s'%(k,name,miss,L[0] if L else o[:200],c)
with cf.ThreadPoolExecutor(4) as ex:
    for r in ex.map(run,enumerate(V)): print(r); sys.stdout.flush()
