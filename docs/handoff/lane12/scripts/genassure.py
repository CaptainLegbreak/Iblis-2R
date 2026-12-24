import sys; sys.path.insert(0,'/root'); from sd import *
import os,struct
def gen(v):
    va=int(v,16); L=dis('0x'+v); tg=[]
    for i,(a,t) in enumerate(L):
        m=re.search(r'\[rip ([+-]) 0x([0-9a-f]+)\]',t)
        if m: tg.append(L[i+1][0]+va+(1 if m[1]=='+' else -1)*int(m[2],16))
    vt=[struct.unpack('<Q',img.read(tg[8]-0x140000000+8*i,8))[0]-0x7FF76C4C0000+0x140000000 for i in range(4)]
    any_,b,a=tg[9],tg[13],tg[16]
    s=open('/home/claude/iblis-2r/queue/matched/1404C7860/candidate.cpp').read()
    s=s.replace('int sub_00000001404CA680();   // 0x00000001404CA680','extern int g_0000000141E7D6F4;   // 0x0000000141E7D6F4\n\n// entt::type_seq<Component>::value(): the first call takes the next number from the shared counter.\ninline unsigned int TypeIndex_1404C7860()\n{\n    static const int s_nId = g_0000000141E7D6F4++;\n    return s_nId;\n}')
    s=s.replace('const unsigned int nIndex = sub_00000001404CA680();','const unsigned int nIndex = TypeIndex_1404C7860();')
    for o,n in ((0x1404D1460,any_),(0x1404D0530,b),(0x1404D0550,a),(0x1404C4330,vt[0]),(0x1404C42F0,vt[1]),(0x140174900,vt[2]),(0x1401765B0,vt[3])):
        s=s.replace('%016X'%o,'@%016X'%n)
    i=s.index('    void* (*pfnAllocate)(IAllocator_1404CEF10*, unsigned'); j=s.index('    return pfnAllocate(pAllocator, nSize, nAlignment);')
    s=s[:i]+'    return pAllocator->Allocate(nSize, nAlignment);'+s[j+len('    return pfnAllocate(pAllocator, nSize, nAlignment);'):]
    s=re.sub(r'struct AllocatorVtbl_1404CEF10\n\{.*?\};\n','',s,flags=re.S)
    s=s.replace('@','').replace('1404C7860',v)
    return s
if __name__=='__main__':
    for v in sys.argv[1:]:
        os.makedirs('/home/claude/iblis-2r/work/'+v,exist_ok=True)
        open('/home/claude/iblis-2r/work/%s/candidate.cpp'%v,'w').write(gen(v))
