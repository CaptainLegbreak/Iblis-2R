# foreign.py [BASE] : verify commits on origin/main since BASE that my loop didn't make (by its log's "N matched, M rejected" lines). Exit 3 if there are any.
import re,subprocess,sys,os
from collections import Counter
R=sys.argv[1]; st='/home/claude/foreign_base'      # "hash log-line-count"
base,n0=open(st).read().split(); log=open('/home/claude/verify_loop.log').read().split('\n')[int(n0):]
mine=Counter(m.group(0) for l in log for m in [re.match(r'\d+ matched, \d+ rejected',l)] if m)
out=subprocess.run(['git','-C',R,'log','--format=%h %cI %s',base+'..origin/main'],capture_output=True,text=True).stdout.split('\n')
bad=[]
for l in out:
    m=re.match(r'(\w+) (\S+) verify: (\d+ matched, \d+ rejected)$',l)
    if m:
        if mine[m.group(3)]>0: mine[m.group(3)]-=1
        else: bad.append(l)
    elif re.match(r'\w+ \S+ (reopen|verify: re)',l): bad.append(l)
print('\n'.join(bad)); sys.exit(3 if bad else 0)
