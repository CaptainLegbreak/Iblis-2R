import sys,itertools; sys.path.insert(0,'/root/s/tx'); import f03000_1 as a1
FT={'plain':'','ctor':'    __forceinline Format_140F02E80(const Format_140F02E80& t) : b0(t.b0), b1(t.b1), b2(t.b2), b3(t.b3), n4(t.n4), n8(t.n8) {}\n','nat':'    __forceinline bool IsNative() const { return b0 & b1 & b2 & b3 & (n8 == 0); }\n','ptrpad':''}
SET=['tUsed.b0 = tUsed.b1 = tUsed.b2 = tUsed.b3 = true;\n        tUsed.n8 = 0;','tUsed.b0 = true;\n        tUsed.b1 = true;\n        tUsed.b2 = true;\n        tUsed.b3 = true;\n        tUsed.n8 = 0;','*(int*)&tUsed = 0x1010101;\n        tUsed.n8 = 0;']
def gen():
    for l,t in a1.gen():
        if not (l.startswith('v0 bool') or l.startswith('v1 bool')): continue
        for (fi,f),(si,s) in itertools.product(FT.items(),enumerate(SET)):
            u=t.replace('*(int*)&tUsed = 0x1010101;\n        tUsed.n8 = 0;',s)
            u=u.replace('    int n8;                                 // 0x08\n','    int n8;                                 // 0x08\n'+f)
            yield l+' '+fi+' s%d'%si,u
