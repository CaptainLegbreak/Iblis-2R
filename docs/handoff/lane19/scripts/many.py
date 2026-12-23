# many.py [N] VA...: matches /home/claude/new/VA.cpp for several functions at once; prints the count and N differing lines each (default 16)
import sys,subprocess,os,shutil,concurrent.futures as cf,queue
A=sys.argv[1:]; n=16
if A[0].isdigit() and len(A[0])<4: n=int(A.pop(0))
Q=queue.Queue(); [Q.put(i) for i in (1,2,3,4)]
def run(va):
    i=Q.get(); r='/home/claude/w%d'%i; w=r+'/work/'+va; os.makedirs(w,exist_ok=True); shutil.copy('/home/claude/new/%s.cpp'%va,w+'/candidate.cpp')
    if os.path.exists(w+'/candidate.obj'): os.remove(w+'/candidate.obj')
    e={k:v for k,v in os.environ.items() if k!='TMPDIR'}; e['TZ']='UTC'
    o=subprocess.run(['python3',r+'/tools/match.py','0x'+va,'--scratch'],capture_output=True,text=True,cwd=r,env=e); L=(o.stdout+o.stderr).splitlines()[1:]
    s='== %s %s'%(va,L[0] if L else '?')
    if L and L[0].startswith('DIFF'):
        c=subprocess.run(['python3','/home/claude/s/cmp.py',va,'full','root='+r],capture_output=True,text=True).stdout.splitlines()
        s+=' | '+(c[0] if c else '')+'\n'+'\n'.join(l[:112] for l in [x for x in c[1:] if x.startswith(' *')][:n])
        s+=''.join('\n'+l[:250] for l in L[1:8] if 'NOT REVIEWED' in l or 'removed' in l)
    elif L and L[0]!='EQUAL': s+='\n'+'\n'.join(l[:330] for l in L[1:9] if 'bodies not' not in l)
    Q.put(i); return s
with cf.ThreadPoolExecutor(4) as ex:
    for r in ex.map(run,A): print(r); sys.stdout.flush()
