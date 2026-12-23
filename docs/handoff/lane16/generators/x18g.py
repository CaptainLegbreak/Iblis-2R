import sys,itertools,re; sys.path.insert(0,'/root/s/tx'); import x18e,e60b
E=dict(e60b.gen())['sa0a']
i=E.index('struct TextView_1407E6080'); vw=E[i-len('// Characters that need not end in a zero.\n'):]
tx=E[E.index('struct Text_1407E6080'):i]
def gen():
    for k,s in x18e.gen():
        if k[-1]=='1': continue
        # shared struct already there; add memcmp, Text_1407E6080 view of the text, and the callee
        c=(tx+'\n'+vw).replace('// Characters that need not end in a zero.\n\n','// Characters that need not end in a zero.\n').replace('\nbool sub_00000001407E6080(','\nstatic __declspec(noinline) bool sub_00000001407E6080(')
        s=s.replace('bool sub_00000001407E6080(const Text_140818040* pText, const Named_140818040* pNamed);   // 0x00000001407E6080\n','')
        s=s.replace('#include <atomic>\n','#include <atomic>\nextern "C" int memcmp(const void*, const void*, unsigned long long);\n')
        s=s.replace('struct Text_140818040\n',c.strip()+'\n\nstruct Text_140818040\n',1)
        s=re.sub(r'sub_00000001407E6080\(&t, &(\w+)\[i\]\)',r'sub_00000001407E6080(*(const Text_1407E6080*)&t, *(const TextView_1407E6080*)&\1[i])',s)
        yield k,s.replace("#pragma function(memcmp)\n","")
