#!/bin/bash
# evv.sh VA.. : try the places where the panel event sets its data and flag, keep the best
. ~/s/env.sh
for v in "$@"; do
python3 - $v $ALL <<'P'
import sys,re
v=sys.argv[1]; s=open('work/%s/candidate.cpp'%v).read()
a="        nTarget = nTargetName;\n        nAction = nActionName;\n        bEnabled = true;\n        pData = nullptr;\n"
s=re.sub(r"        nTarget = nTargetName;\n(        \w+ = \w+;\n)*",a,s)
s=re.sub(r"(tEvent = MakePanelEvent\(bOpen\);\n)(        tEvent\.(pData|bEnabled) = \w+;\n)*",r"\1",s)
s=re.sub(r"        (pData = nullptr|bEnabled = true);\n(?=        nTarget = nTargetName)","",s)
if a not in s: print(v,'no ctor'); sys.exit()
N="        nTarget = nTargetName;\n        nAction = nActionName;\n"
T,A=N.splitlines(True)
P="        pData = nullptr;\n"; B="        bEnabled = true;\n"
import itertools
L=[N+B+P,T+P+B+A,P+B+N,N,T+B+P+A,T+A]+([''.join(q) for n in (4,3,2) for q in itertools.permutations([T,A,P,B],n) if T in q and A in q] if len(sys.argv)>2 else [])
s=s.replace(a,"{{"+"||".join(L)+"}}")
t="tEvent = MakePanelEvent(bOpen);\n"
s=s.replace(t,t+"{{//\n||        tEvent.pData = nullptr;\n        tEvent.bEnabled = true;\n||        tEvent.bEnabled = true;\n        tEvent.pData = nullptr;\n||        tEvent.pData = nullptr;\n||        tEvent.bEnabled = true;\n}}")

k=re.search(r"    if \(bOpen\)\n        return (Event\w*)\((HashName\w*)\(\"PanelManager\"\), HashName\w*\(\"OpenPanel\"\)\);\n    return [^\n]*\n",s)
E,H=k[1],k[2]
def arm(n): return "const unsigned long long nAction = %s(\"%s\"); const unsigned long long nTarget = %s(\"PanelManager\"); return %s(nTarget, nAction);"%(H,n,H,E)
s=s.replace(k[0],"{{"+k[0]+"||    if (bOpen)\n    {\n        "+arm("OpenPanel")+"\n    }\n    "+arm("ClosePanel")+"\n||    if (!bOpen)\n        return %s(%s(\"PanelManager\"), %s(\"ClosePanel\"));\n    return %s(%s(\"PanelManager\"), %s(\"OpenPanel\"));\n"%(E,H,H,E,H,H)+"}}")
open('/tmp/ev_%s.cpp'%v,'w').write(s)
P
echo "== $v"; V $v /tmp/ev_$v.cpp 200 40 | grep "^(" | head -3; cp /tmp/iblis_vary/$v.best.cpp work/$v/candidate.cpp; G $v 1 2 2 | cut -c1-200
done
