# region.py LO HI [MAXSIZE]: open functions of a region with callees, share known, size; * = has attempts
import json,os,re,sys,subprocess
sys.path.insert(0,'/home/claude/s')
os.chdir('/home/claude/iblis-2r')
f=json.load(open('build/functions.json'))['functions']
lo,hi=int(sys.argv[1],16),int(sys.argv[2],16); mx=int(sys.argv[3]) if len(sys.argv)>3 else 900
D={d:set(os.listdir('queue/'+d)) for d in('matched','submitted','claimed','attempted')}
o=[]
for x in f:
    v=int(x[0],16); h='%X'%v
    if not lo<=v<hi or x[2] in('middleware','protected','stub','missing') or x[1]>mx: continue
    if h in D['matched'] or h in D['submitted'] or h+'.json' in D['claimed'] or h in D['claimed']: continue
    o.append((x[1],h,'*' if h in D['attempted'] else ''))
o.sort(); print(len(o),' '.join('%s%s:%d'%(h,a,s) for s,h,a in o))
