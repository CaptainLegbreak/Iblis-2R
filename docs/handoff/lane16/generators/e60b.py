import sys,itertools; sys.path.insert(0,'/root/s/tx'); import e60
F={'0':'        return !p || !*p;','4':'        if (p && *p)\n            return false;\n        return true;','5':'        return !(p && *p);','6':'        if (!p || !*p)\n            return true;\n        return false;','7':'        bool b = true;\n        if (p && *p)\n            b = false;\n        return b;','8':'        return p ? *p == 0 : true;'}
G={'t':'        return p && *p;','u':'        if (p && *p)\n            return true;\n        return false;','v':'        bool b = false;\n        if (p && *p)\n            b = true;\n        return b;','w':'        int n = 0;\n        if (p && *p)\n            n = 1;\n        return n != 0;'}
R={'a':'tText.Empty2() == tView.Empty()','b':'tView.Empty() == tText.Empty2()','c':'(bool)(!tText.Empty2() ^ tView.Empty())','d':'!tText.Empty2() != tView.Empty()','e':'tView.Empty() != !tText.Empty2()'}
R2={'f':'tText.Has() != tView.Empty()','g':'(tText.Has() ^ tView.Empty()) != 0','h':'tView.Empty() != tText.Has()','i':'tView.Empty() ^ tText.Has()','j':'tText.Has() ? tView.nLength != 0 : tView.nLength == 0','k':'tText.Has() ^ (tView.nLength == 0)'}
P='    __forceinline bool Empty() const\n    {\n        const char* p = Data();\n'
def gen():
    for d,b in itertools.product('sq','ab'):
        s0=e60.H%(e60.D[d],e60.E['2'],e60.B[b])
        i=s0.index('    __forceinline bool Empty() const\n    {'); 
        for fs,rs,nm in((F,R,'Empty2'),(G,R2,'Has')):
            for f,r in itertools.product(fs,rs):
                s=s0[:i]+'    __forceinline bool %s() const\n    {\n        const char* p = Data();\n%s\n    }\n'%(nm,fs[f])+s0[i:]
                yield d+b+f+r,s.replace('tText.Empty() == tView.Empty()',rs[r])
