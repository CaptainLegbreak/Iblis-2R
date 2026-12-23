# pt.py template regex : which variants' target function holds the pattern
import sys,os,re,itertools,random
sys.argv=['fv.py',sys.argv[1],sys.argv[2],sys.argv[3]]+sys.argv[4:]
R=eval("rb'''"+sys.argv[4]+"'''"); sys.argv=sys.argv[:4]
code=open('/home/claude/l15/fv.py').read().split("if os.environ.get('HC')")[0]
code=code.replace("return difflib","global HIT\n    if RX.search(d): HIT.append(k)\n    return difflib")
RX=re.compile(R,re.S); HIT=[]
exec(code)
with ThreadPoolExecutor(4) as ex: res=[r for r in ex.map(one,combos) if r]
res.sort(reverse=True); print(len(res),'of',tot,'%.0fs'%(time.time()-t0),'hits',len(HIT),HIT[:20]); 
for r in res[:6]: print(r)
H=set(HIT)
print('best hits',[r for r in res if r[1] in H][:4])
