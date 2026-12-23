import sys,os,struct,json,collections,pickle
sys.path.insert(0,'/home/claude/s'); import vt
os.chdir('/home/claude/iblis-2r'); sys.path.insert(0,'tools')
import workqueue as W
fs={int(e[0],16):e for e in json.load(open('build/functions.json'))['functions']}
st=W.queue_state(); state={int(k,16):v[0] for k,v in st.items()}
def slot(a): 
    o=vt.off(a); 
    if o is None: return None
    q=struct.unpack_from('<Q',vt.d,o)[0]-vt.rb+0x140000000
    return q if q in fs else None
# full messages: find vtables whose slot1 is 140A69840
hits=collections.defaultdict(list)
for vs,vad,rs,rp in vt.S:
    if vad<0x1500000: continue
    for o in range(rp,rp+rs-8,8):
        q=struct.unpack_from('<Q',vt.d,o)[0]-vt.rb+0x140000000
        if q==0x140A69840: hits['full'].append(0x140000000+vad+o-rp-8)
print(len(hits['full']))
cnt=collections.Counter(); by=collections.defaultdict(list)
for v in hits['full']:
    for i in range(24):
        s=slot(v+8*i)
        if not s: break
        x=state.get(s,'open' if fs[s][2] not in W.NOT_TARGETS else 'nt')
        if x=='attempted': x='tried'
        cnt[i,x]+=1
        if x in('open','tried') : by[i].append((s,fs[s][1],x))
for i in range(24):
    print(i,{x:c for (j,x),c in cnt.items() if j==i}, 'open bytes',sum(n for s,n,x in set(by[i])), 'n',len(set(by[i])))
pickle.dump({k:sorted(set(v)) for k,v in by.items()},open('/home/claude/pbv.pkl','wb'))
