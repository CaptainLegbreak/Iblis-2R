"""open.py : writes /tmp/open.txt: likeness VA size twin state, open functions only"""
import os,json
os.chdir('/home/claude/iblis-2r'); q='queue/'
S={d:set(x.split('.')[0] for x in os.listdir(q+d)) for d in ('attempted','claimed','matched','submitted','untried','equivalent')}
F={int(e[0],16):e[1] for e in json.load(open('build/functions.json'))['functions']}
done=S['matched']|S['submitted']|S['claimed']|S['equivalent']
bad=lambda a: a<0x1400241DC or 0x1412C5000<=a<0x14130AB70 or 0x140FE36A0<=a<0x140FEC000
out=[]
for l in open('/home/claude/exp/fuzz.txt'):
    l=l.split(); a=l[2]; v=int(a,16)
    if a in done or bad(v): continue
    out.append((float(l[0]),a,F.get(v,0),l[3],'A' if a in S['attempted'] else ('U' if a in S['untried'] else 'N')))
with open('/tmp/open.txt','w') as f:
    for x in out: f.write(' '.join(map(str,x))+'\n')
U=[x for x in out if x[4]=='U']; print(len(out),len(U),sum(x[2] for x in out),sum(x[2] for x in U))
