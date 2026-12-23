# fresh.py N [skip]: smallest untouched functions whose callees are all known (declared in verified sources), with disassembly
import json,os,re,sys,subprocess
os.chdir('/home/claude/iblis-2r')
import pickle
f=json.load(open('build/functions.json'))['functions']
S=set()
for d in('matched','submitted','claimed','attempted'): S|=set(os.listdir('queue/'+d))
seen=set(open('/tmp/fresh_seen').read().split()) if os.path.exists('/tmp/fresh_seen') else set()
L=sorted((x[1],'%X'%int(x[0],16)) for x in f if x[2] not in('middleware','protected','stub','missing'))
out=[]
for n,v in L:
    if n<int(sys.argv[2]) or v in S or v in seen: continue
    out.append(v)
    if len(out)>=int(sys.argv[1]): break
open('/tmp/fresh_seen','a').write('\n'.join(out)+'\n')
print(' '.join(out))
