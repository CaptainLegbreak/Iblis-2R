import sys,struct; sys.path.insert(0,'/home/claude/iblis-2r/tools')
from common import *
im=Image(settings()['image'])
for a in sys.argv[1:]:
    v=int(a,16); b=im.read(v-BASE,16); print('%X'%v,' '.join('%08X'%x for x in struct.unpack('<4I',b)),struct.unpack('<4f',b))
