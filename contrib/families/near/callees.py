import os as _o,sys as _s;_D=_o.path.dirname(_o.path.abspath(__file__));_o.chdir(_o.path.abspath(_D+'/../../..'))
# callees.py VA... : the most common verified declaration of every direct callee
import re,subprocess,sys
for v in sys.argv[1:]:
    o=subprocess.run(['python3',_D+'/show.py',v],capture_output=True,text=True).stdout
    for c in sorted(set(re.findall(r'(?:call|jmp) 0x(\w+)',o))):
        n=int(c,16)
        if abs(n-int(v,16))<0x2000 and 'call 0x'+c not in o: continue
        r=subprocess.run(f"cat queue/matched/*/candidate.cpp queue/submitted/*/candidate.cpp | grep -hi '// 0x0*{c}\\b' | grep -v '^// 0x' | sed 's/^ *//' | sort | uniq -c | sort -rn | head -1",shell=True,capture_output=True,text=True).stdout.strip()
        d=subprocess.run(f"cat queue/matched/{c.upper()}/candidate.cpp queue/submitted/{c.upper()}/candidate.cpp 2>/dev/null | grep -A2 '^// 0x0*{c}' -i | sed -n 2p",shell=True,capture_output=True,text=True).stdout.strip() if not r else ''
        print(v,c,(r or 'DEF '+d)[:190])
