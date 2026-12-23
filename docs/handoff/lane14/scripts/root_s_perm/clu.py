# clu.py SRC [N]: twin.py's port + numeric fit + search for the open members of SRC's cluster
import sys,os,json,pickle
sys.path.insert(0,'/root/s/perm'); import multiprocessing as mp, twin
v=int(sys.argv[1],16); n=int(sys.argv[2]) if len(sys.argv)>2 else 32
R='/home/claude/iblis-2r/queue/'
L=[]
for g in pickle.load(open('/home/claude/clus.pkl','rb')):
    if v in g: L=['%X'%u for u in g if u!=v and not any(os.path.exists(R+q+'/%X'%u) for q in('matched','submitted')) and not os.path.exists(R+'claimed/%X.json'%u)]
if __name__=='__main__':
    with mp.Pool(4) as p, open('/root/s/perm/clu.jsonl','a') as f:
        for r in p.imap_unordered(twin.work,[(u,sys.argv[1],n) for u in L]):
            if r: f.write(json.dumps(r)+'\n'); f.flush(); print(r['va'],r.get('b0'),r.get('num'),r.get('best'),(r.get('res') or r.get('err') or '')[:140],r.get('t'),flush=True)
