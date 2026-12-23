#!/usr/bin/env python3
"""collect.py: polish newly solved farm/twin results into pw/new and print their diffs; collect.py ok VA... approves (to pw/hits), no VA... drops"""
import sys,os,json,subprocess,difflib,shutil
R='/home/claude/iblis-2r'; PW='/home/claude/pw'; os.chdir(R); os.makedirs(PW+'/new',exist_ok=True); os.makedirs(PW+'/dropped',exist_ok=True)
a=sys.argv[1:]
if a and a[0] in('ok','no'):
    L=a[1:] or [x[:-4] for x in os.listdir(PW+'/new') if x.endswith('.cpp')]
    for v in L:
        s=open(f'{PW}/new/{v}.cpp').read()
        if a[0]=='ok': open(f'{PW}/hits/{v}.cpp','w').write('//keep\n'+s); os.remove(f'{PW}/new/{v}.cpp')
        else: shutil.move(f'{PW}/new/{v}.cpp',f'{PW}/dropped/{v}.cpp')
    sys.exit()
seen=set(open(PW+'/seen.txt').read().split()) if os.path.exists(PW+'/seen.txt') else set()
for f in ('out','twin'):
    p=f'/root/s/perm/{f}.jsonl'
    if not os.path.exists(p): continue
    for l in open(p):
        r=json.loads(l); v=r['va']
        if not (r.get('res') or '').startswith(('EQUAL','INCONSISTENT')) or v in seen: continue
        open(PW+'/seen.txt','a').write(v+'\n'); seen.add(v)
        if any(os.path.exists(f'queue/{q}/{v}') for q in('matched','submitted')) : continue
        base=f'queue/attempted/{v}/best.cpp' if f=='out' else f'work/{v}/n0.cpp'
        if not os.path.exists(f'work/{v}/permok.cpp'): shutil.copy(base,f'work/{v}/permok.cpp') if os.path.isdir(f'work/{v}') else None
        subprocess.run(['python3','/root/s/polish.py',v])
        if not os.path.exists(f'work/{v}/ok.cpp'): print(v,'no ok.cpp',r['res']); continue
        shutil.copy(f'work/{v}/ok.cpp',f'{PW}/new/{v}.cpp')
        d=[x for x in difflib.unified_diff(open(base,errors='replace').read().replace('\r','').split('\n'),open(f'work/{v}/ok.cpp').read().split('\n'),lineterm='',n=0) if x[0] in '+-' and x[:3] not in('+++','---')]
        print('==',v,f,r.get('tw',''),r['res'][:200]); print('\n'.join(x[:260] for x in d[:24]))
