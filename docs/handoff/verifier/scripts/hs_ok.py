# hs_ok.py [VA ...] : judge submitted home-slot matches (default: every one held for it) with main's tools but my stricter homeslot (whole slots); each that is still EQUAL goes into hs_ok.json with its source's sha256
import sys,os,json,hashlib,importlib.util; R=os.environ.get('ROOT2R','/home/claude/iblis-2r'); sys.path.insert(0,R+'/tools'); os.chdir(R)
from common import *
sp=importlib.util.spec_from_file_location('homeslot','/home/claude/strict/homeslot_strict.py'); H=importlib.util.module_from_spec(sp); sys.modules['homeslot']=H; sp.loader.exec_module(H)
import match; img=Image(settings()['image']); P='/home/claude/hs_ok.json'; ok=json.load(open(P)) if os.path.exists(P) else {}
V=sys.argv[1:] or [e for e,w in json.load(open('/home/claude/held_now.json')).items() if 'hs_ok.py' in w]
for v in V:
    q='queue/submitted/%s/candidate.cpp'%v
    if not os.path.exists(q): print(v,'not submitted'); continue
    b=open(q,'rb').read(); d='/home/claude/chk/hs'; os.makedirs(d,exist_ok=True); open(d+'/candidate.cpp','wb').write(b)
    r=match.run(va_key(v),d+'/candidate.cpp',img,log=False); good=r['status']=='EQUAL' and bool(r['homeslot'])
    if good: ok[v]=hashlib.sha256(b).hexdigest()
    print(v,r['status'],'PASS' if good else 'not passed',r['homeslot'],r['problems'][:1])
json.dump(ok,open(P,'w'),indent=1)
