# vars.py VA varfile.py : varfile defines V = {name: [(old,new),...]} applied to work/<VA>/candidate.cpp; scratch match of each, 4 at a time,
# best first; the candidate itself is left alone. Sources in /tmp/vars/<VA>/<name>.cpp
import sys,subprocess,runpy,re,os
from concurrent.futures import ThreadPoolExecutor
v=sys.argv[1]; base=open(f'work/{v}/candidate.cpp').read(); V=runpy.run_path(sys.argv[2])['V']
D=f'/tmp/vars/{v}'; os.makedirs(D,exist_ok=True)
def job(it):
    n,r=it; s=base
    for a,b in r:
        if a not in s: return (9e9,n,'MISSING '+a[:60],'')
        s=s.replace(a,b)
    f=f'{D}/{n}.cpp'; open(f,'w').write(s)
    o=subprocess.run(['python3','tools/match.py','0x'+v,'--scratch','--src',f],capture_output=True,text=True).stdout.splitlines()
    o=[l for l in o if 'scratch' not in l and 'bodies not' not in l]
    t=' '.join(o[1:2]); q0=next((l for l in o if 'dropped-argument setup(s) removed' in l and 'differ' in l),None); t=q0.split('removed:')[1] if q0 else t; m=re.search(r'(\d+) byte\(s\) differ',t); q=re.search(r'ours is (\d+) bytes, the original is (\d+)',t)
    k=0 if o and o[0].startswith(('EQUAL','INCONS')) else int(m[1]) if m else 1000+abs(int(q[1])-int(q[2])) if q else 5000
    if k>=1000 and k<9e8:
        r=subprocess.run(['python3','-I',os.path.join(os.path.dirname(os.path.abspath(__file__)),'dd.py'),v],capture_output=True,text=True,env=dict(os.environ,DDP=f[:-4])).stdout
        m=re.search(r'ratio ([\d.]+)',r)
        if m: k=1000+round(1000*(1-float(m[1])),1)
    return (k,n,o[0] if o else '?',t[:170])
with ThreadPoolExecutor(4) as ex:
    for k,n,a,b in sorted(ex.map(job,V.items()))[:25]: print(k,n,'|',a,'|',b)
