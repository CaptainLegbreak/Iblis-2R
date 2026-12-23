import os,sys,re,json
os.chdir('/home/claude/iblis-2r')
M=set(os.listdir('queue/matched'))|set(os.listdir('queue/submitted')); CL=set(x[:-5] for x in os.listdir('queue/claimed'))
T=json.load(open('build/ltcg_dropped_args.json')); K=set()
def walk(o):
    if isinstance(o,dict):
        for k,x in o.items():
            if re.match(r'0x[0-9A-Fa-f]{16}$',str(k)): K.add(k[-9:].upper())
            walk(x)
walk(T)
out=[]
for v in os.listdir('queue/attempted'):
    if v in M or v in CL: continue
    b=f'queue/attempted/{v}/best.cpp'
    if not os.path.exists(b): continue
    try: h=json.load(open(f'queue/attempted/{v}/history.json'))
    except Exception: h=None
    out.append((v,h))
print(len(out),len(K)); v,h=out[0]; print(v,str(h)[:600])
