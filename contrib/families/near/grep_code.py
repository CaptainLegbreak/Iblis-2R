# grep_code.py REGEX : functions of the image whose bytes match, with their queue state
import os as _o,sys as _s;_D=_o.path.dirname(_o.path.abspath(__file__));_R=_o.path.abspath(_D+'/../../..');_s.path[:0]=[_D,_R+'/tools'];_o.makedirs(_R+'/work/_near',exist_ok=True)
import re,sys,json,os,bisect
0
from img import secs,_i
F=sorted((int(f[0],16),f[1]) for f in json.load(open(_R+'/build/functions.json'))['functions'])
K=[a for a,_ in F]
def find(rx):
    res={}
    for s in secs:
        if not s[0].startswith(b'.text'): continue
        for m in re.finditer(rx,_i[s[4]:s[4]+s[3]],re.S):
            va=0x140000000+s[2]+m.start();i=bisect.bisect(K,va)-1;res.setdefault(K[i],(F[i][1],[]))[1].append(va-K[i])
    return res
def state(v):
    for q in ('matched','submitted'):
        if os.path.exists(_R+'/queue/%s/%X/candidate.cpp'%(q,v)): return q
    return '-'
if __name__=='__main__':
    r=find(sys.argv[1].encode())
    print(len(r))
    for v,(s,o) in sorted(r.items(),key=lambda x:x[1][0]): print('%X %d %s %s'%(v,s,state(v),[hex(x) for x in o[:3]]))
