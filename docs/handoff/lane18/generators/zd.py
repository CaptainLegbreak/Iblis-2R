from atom import w,W
import itertools
v='140909900'; P=f"Pair_{v}"
exec(open('/home/claude/gen/zc.py').read().split("n=0\n")[0])
X=[f"({P}*)((unsigned long long)pData + nSize * sizeof({P}))",f"({P}*)((char*)pData + nSize * sizeof({P}))",f"pData + (long long)nSize",f"({P}*)(nSize * sizeof({P}) + (unsigned long long)pData)","nSize + pData"]
n=0
for x,k in itertools.product(X,(0,1,2)):
    f=F0.replace("        p = end();\n",f"        p = {x};\n") if k<2 else F0.replace("pEnd = end()",f"pEnd = {x}")
    y=B[0] if k!=1 else B[0].replace("pMap->end()","("+x.replace("pData","pMap->pData").replace("nSize","pMap->nSize")+")")
    w(v,f'e{n:02d}',(s[:i]+y+s[j:]).replace(F0,f)); n+=1
