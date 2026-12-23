import sys; sys.path.insert(0,'/root'); from sd import *
import os,struct
def gen(v):
    va=int(v,16); L=dis('0x'+v); tg=[]
    for i,(a,t) in enumerate(L):
        m=re.search(r'\[rip ([+-]) 0x([0-9a-f]+)\]',t)
        if m: tg.append(L[i+1][0]+va+(1 if m[1]=='+' else -1)*int(m[2],16))
    vt=[struct.unpack('<Q',img.read(tg[8]-0x140000000+8*i,8))[0]-0x7FF76C4C0000+0x140000000 for i in range(4)]
    any_,b,a=tg[9],tg[13],tg[16]
    s=open('/home/claude/iblis-2r/queue/matched/140536100/candidate.cpp').read()
    s=s.replace('int sub_0000000140538F20();   // 0x0000000140538F20','extern int g_0000000141F6C978;   // 0x0000000141F6C978\n\n// entt::type_seq<Component>::value(): the first call takes the next number from the shared counter.\ninline unsigned int TypeIndex_140536100()\n{\n    static const int s_nId = g_0000000141F6C978++;\n    return s_nId;\n}')
    s=s.replace('const unsigned int nIndex = sub_0000000140538F20();','const unsigned int nIndex = TypeIndex_140536100();')
    for o,n in ((0x14053FD00,any_),(0x14053EDD0,b),(0x14053EDF0,a),(0x140532BD0,vt[0]),(0x140532B90,vt[1]),(0x1401B2250,vt[2]),(0x1401B3F00,vt[3])):
        s=s.replace('%016X'%o,'@%016X'%n)
    i=s.index('    void* (*pfnAllocate)(IAllocator_14053D7B0*, unsigned'); j=s.index('    return pfnAllocate(pAllocator, nSize, nAlignment);')
    s=s[:i]+'    return pAllocator->Allocate(nSize, nAlignment);'+s[j+len('    return pfnAllocate(pAllocator, nSize, nAlignment);'):]
    s=re.sub(r'struct AllocatorVtbl_14053D7B0\n\{.*?\};\n','',s,flags=re.S)
    s=s.replace('@','').replace('140536100',v)
    return s
if __name__=='__main__':
    for v in sys.argv[1:]:
        os.makedirs('/home/claude/iblis-2r/work/'+v,exist_ok=True)
        open('/home/claude/iblis-2r/work/%s/candidate.cpp'%v,'w').write(gen(v))
