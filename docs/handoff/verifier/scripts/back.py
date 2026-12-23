# back.py VA "note" [VA "note" ...] : send these submissions back with a note (the source as it stands now)
import json,hashlib,sys,shutil
R='/tmp/boardrepo/queue/submitted/'; p='/home/claude/back_vas.json'; b=json.load(open(p)); q='/home/claude/held_all.json'; h=json.load(open(q)); a=sys.argv[1:]
for v,n in zip(a[::2],a[1::2]): b[v]=[hashlib.sha256(open(R+v+'/candidate.cpp','rb').read()).hexdigest(),n]; h.pop(v,None)
json.dump(b,open(p,'w'),indent=1); json.dump(h,open(q,'w'),indent=1)
for x in(p,q): shutil.copy(x,'/mnt/project-files/d2r/verifier/')
