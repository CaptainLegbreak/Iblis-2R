"""pick.py template out i,j,k...: write the variant with these choices (as listed by vary)"""
import re,sys
T=open(sys.argv[1]).read(); C=[int(x) for x in sys.argv[3].split(',')]; names={}; n=[0]
def f(m):
    o=m.group(2).split('||'); k=m.group(1)
    if k and k in names: return o[names[k]]
    c=C[n[0]]; n[0]+=1
    if k: names[k]=c
    return o[c]
open(sys.argv[2],'w').write(re.sub(r'[ \t]+\n','\n',re.sub(r'\{\{(?:(\w+):)?(.*?)\}\}',f,T,flags=re.S)))
