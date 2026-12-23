"""near.py lo hi : released near misses that are open targets, with lo..hi changed lines (from /tmp/dk?.jsonl)"""
import sys,os,json,glob; os.chdir('/home/claude/iblis-2r'); sys.path.insert(0,'tools'); from common import *
F=functions(); lo,hi=int(sys.argv[1]),int(sys.argv[2]); n=0
for r in sorted((r for f in glob.glob('/tmp/dk?.jsonl') for r in map(json.loads,open(f))),key=lambda r:(r[3],r[1])):
    v,sz,D,c=r
    if not lo<=c<=hi: continue
    f=F.get(va_key('0x'+v)) or {}
    if f.get('state') in('middleware','protected','missing') or any(os.path.exists(f'queue/{q}/{v}') for q in('matched','submitted')) or os.path.exists(f'queue/claimed/{v}.json'): continue
    n+=1; print(v,sz,' | '.join(D))
print(n)
