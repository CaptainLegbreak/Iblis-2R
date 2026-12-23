"""findb.py HEXREGEX [max]: functions whose bytes hold a pattern (python regex over bytes, \\xNN), with verified state"""
import sys,re,bisect,os
exec(open('/home/user/s/sites.py').read().split("t=int(sys.argv[1]")[0])
os.chdir('/home/claude/iblis-2r'); sys.path.insert(0,'tools')
from common import *
FN=functions(); FNS=sorted((int(k,16),v['size']) for k,v in FN.items()); FNA=[a for a,_ in FNS]
b=off(0x140001000); pat=re.compile(sys.argv[1].encode(),re.S); n=0
seen=set()
lo=off(FNS[0][0]); base=FNS[0][0]-lo
for m in pat.finditer(d,lo,off(FNS[-1][0])):
    va=m.start()+base; i=bisect.bisect(FNA,va)-1; f=FNA[i]
    if va>=f+FNS[i][1]: continue
    q=[x for x in ('matched','submitted','attempted') if os.path.isdir('queue/%s/%X'%(x,f))]
    print('%X in %X size %d %s'%(va,f,FNS[i][1],q)); n+=1
    if n>=int(sys.argv[2] if len(sys.argv)>2 else 60): break
