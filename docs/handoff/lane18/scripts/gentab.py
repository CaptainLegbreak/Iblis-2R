import struct,sys
d=open('/home/claude/image/d2r95032.pe','rb').read()
pe=struct.unpack_from('<I',d,0x3c)[0];n=struct.unpack_from('<H',d,pe+6)[0];o=struct.unpack_from('<H',d,pe+20)[0]
secs=[struct.unpack_from('<IIII',d,pe+24+o+40*i+8) for i in range(n)]
def off(v):
    r=v-0x140000000
    for vs,va,rs,rp in secs:
        if va<=r<va+vs: return rp+r-va
F=struct.unpack_from('<87Q',d,off(0x141719010)); E=struct.unpack_from('<87h',d,off(0x141718E60))
print(E[0],E[-1],hex(F[0]),hex(F[-1]))
fs=',\n        '.join(', '.join('0x%016xULL'%x for x in F[i:i+3]) for i in range(0,87,3))
es=',\n        '.join(', '.join('%d'%x for x in E[i:i+12]) for i in range(0,87,12))
open('/home/claude/exp/tabs.txt','w').write('    static const uint64_t kCachedPowers_F[] = {\n        %s\n    };\n    static const int16_t kCachedPowers_E[] = {\n        %s\n    };\n'%(fs,es))
