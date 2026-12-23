# clear.py VA ... : I looked at these held submissions and they may go in: note the sha256 in steer_ok.json and drop them from held_all.json
import json,hashlib,sys,shutil
R='/tmp/boardrepo/queue/submitted/'; p='/home/claude/steer_ok.json'; q='/home/claude/held_all.json'; s=json.load(open(p)); h=json.load(open(q))
for v in sys.argv[1:]: s[v]=hashlib.sha256(open(R+v+'/candidate.cpp','rb').read()).hexdigest(); h.pop(v,None)
json.dump(s,open(p,'w'),indent=1); json.dump(h,open(q,'w'),indent=1)
for x in(p,q): shutil.copy(x,'/mnt/project-files/d2r/verifier/')
