"""argcheck.py <match log>: every dropped-argument removal must be in the reviewed table; prints and fails on others."""
import re,json,sys
t={int(k,16):v['dropped'] for k,v in json.load(open('/home/claude/iblis-2r/build/ltcg_dropped_args.json'))['callees'].items()}
bad=sorted({(c,int(n)-1) for n,c in re.findall(r'\(arg (\d+) of (0x[0-9A-Fa-f]+)\)',open(sys.argv[1]).read()) if int(n)-1 not in t.get(int(c,16),[])})
for c,n in bad: print('NOT REVIEWED: %s arg %d (from 0)'%(c,n))
sys.exit(1 if bad else 0)
