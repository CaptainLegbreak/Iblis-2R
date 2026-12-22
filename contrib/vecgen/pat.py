# pat.py REGEX [dir...] : which solved functions (my sent sources, or queue dirs) have REGEX in the original's listing
import sys,os,re,glob,subprocess
os.chdir(os.path.join(os.path.dirname(os.path.abspath(__file__)),'..','..'))
from concurrent.futures import ThreadPoolExecutor
D=sys.argv[2:] or ['queue/submitted']
vs=sorted({os.path.basename(x)[-13:-4] if x.endswith('.cpp') else os.path.basename(x)[-9:] for d in D for x in glob.glob(d+'/*')})
os.makedirs('/tmp/asmc',exist_ok=True)
def job(v):
    p='/tmp/asmc/'+v
    if not os.path.exists(p):
        open(p,'w').write(subprocess.run(['python3',os.path.join(os.path.dirname(os.path.abspath(__file__)),'asm.py'),v],capture_output=True,text=True).stdout)
    m=re.search(sys.argv[1],open(p).read().replace('\n',' '))
    return (v,m and m[0][:100])
with ThreadPoolExecutor(8) as ex:
    for v,m in ex.map(job,vs):
        if m: print(v,m)
