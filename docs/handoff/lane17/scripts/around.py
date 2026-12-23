"""around.py FUNCVA CALLVA [n]: n instructions before a call"""
import sys
exec(open('/home/user/s/sites.py').read().split("t=int(sys.argv[1]")[0])
v=int(sys.argv[2],16); s=int(sys.argv[1],16); n=int(sys.argv[3]) if len(sys.argv)>3 else 14
L=[i for i in md.disasm(d[off(s):off(v)+5],s)]
for i in L[-n:]: print(hex(i.address),i.mnemonic,i.op_str)
