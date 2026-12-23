rm -f /root/x/ft/ok/*; cd /root/ftdl; timeout 700 python3 pa.py $([ $# = 0 ] || echo -m) "$@" > /root/x/pa.txt 2>&1; ls /root/x/ft/ok | wc -l; for v in $(ls /root/x/ft/ok|sed 's/.cpp//'); do sed -i "/^$v/d" /root/x/pa.txt; done; python3 - <<'P'
import re
b={}
for l in open('/root/x/pa.txt'):
    m=re.match(r'(\w+) (\S+) \((\d+), (\d+)\) (\d+)(.*)',l)
    if m:
        v=m.group(1); q=int(m.group(3))
        if v not in b or q<b[v][0]: b[v]=(q,l.strip()[:150])
    else:
        v=l.split()[0]; b.setdefault(v,(999,l.strip()[:190]))
for v in sorted(b): print(b[v][1])
P
