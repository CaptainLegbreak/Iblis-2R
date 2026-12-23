import sys,os,json
R=__import__('os').path.abspath(__file__).rsplit('/contrib/',1)[0]+''; sys.path[:0]=[R+'/tools',R+'/contrib/families/near']; os.chdir(R)
import capstone
from img import secs,_i
F={int(f[0],16):f[1] for f in json.load(open(R+'/build/functions.json'))['functions']}
def rd(va,n):
    r=va-0x140000000
    for s in secs:
        if s[2]<=r<s[2]+max(s[1],s[3]): return _i[s[4]+r-s[2]:s[4]+r-s[2]+n]
if __name__=='__main__':
    va=int(sys.argv[1],16); n=int(sys.argv[2]) if len(sys.argv)>2 else F[va]
    for i in capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_64).disasm(rd(va,n),va): print('%x %s %s'%(i.address-va if 1 else 0,i.mnemonic,i.op_str))
