import sys,itertools,re; sys.path.insert(0,'/root/s/tx'); import x18e,e60b
E=dict(e60b.gen())['sa0a']
i=E.index('struct TextView_140774F60'); vw=E[i-len('// Characters that need not end in a zero.\n'):]
tx=E[E.index('struct Text_140774F60'):i]
def gen():
    for k,s in x18e.gen():
        if k[-1]=='1': continue
        # shared struct already there; add memcmp, Text_140774F60 view of the text, and the callee
        c=(tx+'\n'+vw).replace('// Characters that need not end in a zero.\n\n','// Characters that need not end in a zero.\n').replace('\nbool sub_0000000140774F60(','\nstatic __declspec(noinline) bool sub_0000000140774F60(')
        s=s.replace('bool sub_0000000140774F60(const Text_1407A6F20* pText, const Named_1407A6F20* pNamed);   // 0x0000000140774F60\n','')
        s=s.replace('#include <atomic>\n','#include <atomic>\nextern "C" int memcmp(const void*, const void*, unsigned long long);\n')
        s=s.replace('struct Text_1407A6F20\n',c.strip()+'\n\nstruct Text_1407A6F20\n',1)
        s=re.sub(r'sub_0000000140774F60\(&t, &(\w+)\[i\]\)',r'sub_0000000140774F60(*(const Text_140774F60*)&t, *(const TextView_140774F60*)&\1[i])',s)
        yield k,s.replace("#pragma function(memcmp)\n","")
