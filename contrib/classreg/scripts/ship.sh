#!/bin/bash
# ship.sh VA [file]: compare, take over recorded prototypes, compare again
. ~/env.sh; cd /home/claude/iblis-2r; v=$1; [ -n "$2" ] && cp work/$v/$2.cpp work/$v/candidate.cpp
for i in 1 2 3 4 5 6 7 8; do
  o=$(bash /root/s/sub.sh $v=candidate 2>&1); echo "$o" | grep "|" | cut -c1-100
  echo "$o" | grep -q "| INCONSISTENT" || break
  if echo "$o" | grep -qE "in the verified tree; declare it|function [A-Za-z_0-9]+::sub_[0-9A-F]{16} is declared"; then echo "$o" | python3 ~/g73/rgx/fixn.py $v; continue; fi
  echo "$o" | python3 -c "
import re,sys
o=sys.stdin.read(); p='/home/claude/iblis-2r/work/$v/candidate.cpp'; s=open(p).read(); n=0
for f,a,b in re.findall(r'function (sub_\w+) is declared (.*?) here but (.*?) by its (?:declarations|definition|verified)',o)+re.findall(r'function (sub_\w+) is declared (.*?) here but (.*?) by',o):
    m=re.match(r'(.*?)\((.*)\)$',b); names=set(re.findall(r'\b([A-Z]\w*)\b',b)); 
    d='%s %s(%s);'%(m.group(1),f,m.group(2)); t=re.sub(r'^\w[^\n]*\b%s\([^;{]*\);'%f,lambda k:''.join('struct %s;\n'%x for x in names if not re.search(r'struct %s\b'%x,s))+d,s,count=1,flags=re.M)
    n+=t!=s; s=t
open(p,'w').write(s); print('changed',n); 
if not n: print(o[:900])
" | tee /tmp/ship.$v; grep -q "changed 0" /tmp/ship.$v && break
done
