import subprocess,json,os,collections
os.chdir('/root/hist'); env=dict(os.environ,GIT_NO_LAZY_FETCH='1')
rows=[l.split() for l in open('/root/sweep/rj.txt')]; 
p=subprocess.Popen(['git','cat-file','--batch'],stdin=subprocess.PIPE,stdout=subprocess.PIPE,env=env)
import threading
def feed():
    for o,_ in rows: p.stdin.write((o+'\n').encode())
    p.stdin.close()
threading.Thread(target=feed).start()
k=lambda x:'0x%016X'%int(x,16); ever=collections.defaultdict(set); miss=0; bad=0; times=collections.defaultdict(set)
for o,path in rows:
    h=p.stdout.readline().split()
    if h[1]==b'missing': miss+=1; continue
    d=p.stdout.read(int(h[2])); p.stdout.read(1)
    try: r=json.loads(d)
    except Exception: bad+=1; continue
    u=path.split('/')[2]
    for v in r.get('functions_verified') or [u]: ever[k(v)].add(u); times[k(v)].add((r.get('verified') or '',o,u))
print('versions',len(rows),'missing blobs',miss,'unreadable',bad,'functions ever',len(ever))
T=json.load(open('/root/sweep/tree.json')); now={k(v) for t in T for v in (t['fv'] or [t['d']])}
gone=sorted(set(ever)-now); F={e[0]:e[2] for e in json.load(open('/home/claude/iblis-2r/build/functions.json'))['functions']}
print('now',len(now),'gone',len(gone),collections.Counter(F.get(v) for v in gone)); T2={t['d'] for t in T}
x=[(v,F.get(v),sorted(ever[v]),max(times[v])[0]) for v in gone if F.get(v) not in('middleware',)]; print(len(x)); [print(*q) for q in x[:60]]
json.dump(x,open('/root/sweep/fvgone.json','w'))
