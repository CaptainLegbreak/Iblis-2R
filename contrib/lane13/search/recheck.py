import json,sys,os; from perm import *
bad=[];good=[]
for l in open('/root/s/perm/out1.jsonl'):
    r=json.loads(l); v=r['va']; s=r.get('res') or ''
    if not s or any(os.path.isdir(f'{R}/queue/{q}/{v}') for q in('submitted','matched')): continue
    f=f'{R}/queue/attempted/{v}/best.cpp'
    if not os.path.exists(f) or not os.path.exists(f'{R}/work/{v}/permok.cpp'): print(v,'gone'); continue
    b=open(f,errors='replace').read(); t=open(f'{R}/work/{v}/permok.cpp').read(); d='/root/s/perm/w/chk'; os.makedirs(d,exist_ok=True)
    w=unclean(d,b,t); k=[x for x in('type_ret','type_field','restrict','volread','type_local') if x in s]
    if k==['type_local']: k=[]; w=w or None; print(v,'type_local: read')
    (bad if w or k else good).append(v); print(v,s.split()[0],w,k)
print('BAD',*bad); print('GOOD',*good); open('/root/s/perm/redo.txt','w').write('\n'.join(bad)+'\n')
