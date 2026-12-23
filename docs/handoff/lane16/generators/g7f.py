import itertools,sys,re; sys.path.insert(0,'/root/s/tx'); import g7e
K=open('/home/claude/iblis-2r/queue/matched/1407E73C0/candidate.cpp').read()
def gen(n=0):
    for l,s in g7e.gen():
        if l[2]!='0' or l[4] not in '0': continue
        q='unsigned int sub_00000001407E73C0(const void* key, unsigned int len, unsigned int seed);   // 0x00000001407E73C0\n'
        assert q in s
        t=s.replace(q,'')
        k=re.sub(r'^(uint32_t|unsigned int|unsigned|u32) sub_00000001407E73C0\(',r'static __declspec(noinline) \1 sub_00000001407E73C0(',K,flags=re.M)
        yield 'k'+l,k+'\n'+t
        # capacity read after the hash
        yield 'm'+l,(k+'\n'+t).replace('    unsigned int nMask = nCapacity - 1;\n','').replace('    unsigned int nMask = pTable->nCapacity - 1;\n','').replace('    int nMask = nCapacity - 1;\n','').replace('& nMask','& (pTable->nCapacity - 1)')
        yield 'n'+l,(k+'\n'+t).replace('& nMask','& pTable->Mask()').replace('    int nCapacity;                          // 0x08\n','    int nCapacity;                          // 0x08\n    __forceinline unsigned int Mask() const { return nCapacity - 1; }\n').replace('    unsigned int nMask = nCapacity - 1;\n','').replace('    unsigned int nMask = pTable->nCapacity - 1;\n','').replace('    int nMask = nCapacity - 1;\n','')
