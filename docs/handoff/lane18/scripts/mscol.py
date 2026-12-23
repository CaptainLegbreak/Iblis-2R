import json,difflib,os,sys
R='/home/claude/iblis-2r'
seen=set(open('/tmp/msseen').read().split()) if os.path.exists('/tmp/msseen') else set()
n=0;imp=[]
for l in open(sys.argv[1] if len(sys.argv)>1 else '/root/s/perm/ms.jsonl'):
    r=json.loads(l); n+=1
    if r.get('b0') and r['best']<r['b0'] and not r.get('res'): imp.append((r['best'],r['va']))
    if not r.get('res') or r['va'] in seen: continue
    v=r['va']; open('/tmp/msseen','a').write(v+'\n'); print('==',v,r['res'][:260])
    p=f'{R}/queue/attempted/{v}/best.cpp'
    if any(os.path.isdir(f'{R}/queue/{q}/{v}') for q in('matched','submitted')) or not os.path.exists(p): print('   gone'); continue
    a=open(f'{R}/queue/attempted/{v}/best.cpp',errors='replace').read().replace('\r','').split('\n'); b=open(f'{R}/work/{v}/mem.cpp').read().split('\n')
    print('\n'.join(x[:200] for x in difflib.unified_diff(a,b,lineterm='',n=0) if x[0] in '+-' and x[:3] not in('+++','---') and 'memset(' in x or x[:1]=='-' and x[:3]!='---'))
imp.sort(); print(n,'improved',len(imp),imp[:25])
