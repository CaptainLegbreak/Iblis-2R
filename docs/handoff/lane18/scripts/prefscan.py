# usage: python3 -I prefscan.py CHAT VA NBYTES  -> open functions whose first NBYTES equal VA's
import sys, os, struct
sys.path.insert(0, '/home/claude/iblis-2r/tools'); os.chdir('/home/claude/iblis-2r')
from common import *
from workqueue import *
chat=sys.argv[1]; ref=int(sys.argv[2],16); n=int(sys.argv[3])
d=open('/home/claude/image/d2r95032.pe','rb').read()
pe=struct.unpack_from('<I',d,0x3c)[0];ns=struct.unpack_from('<H',d,pe+6)[0];o=struct.unpack_from('<H',d,pe+20)[0]
secs=[struct.unpack_from('<IIII',d,pe+24+o+40*i+8) for i in range(ns)]
def off(v):
    r=v-0x140000000
    for vs,va,rs,rp in secs:
        if va<=r<va+vs: return rp+r-va
pre=d[off(ref):off(ref)+n]
rows=open_functions({'min_size':0,'max_size':100000},chat)
out=[(s,va) for s,va,r,nn in rows if d[off(int(va,16)):off(int(va,16))+n]==pre]
print(len(out), sorted(out)[:60])
