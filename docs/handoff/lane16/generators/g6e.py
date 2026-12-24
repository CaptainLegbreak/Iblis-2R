import sys,itertools; sys.path.insert(0,'/root/s/tx'); import g6b
def gen():
    d=dict(g6b.gen()); s=d['10']
    C='    sub_00000001410546A0(pOut, pArg, &tRef, Tag_141054590(), pArg5, pArg6);\n'; assert C in s
    R='    Ref_141054590 tRef;\n'; assert R in s
    for a,T in enumerate(('struct Tag_141054590 {};','struct Tag_141054590 { __forceinline Tag_141054590() {} };','struct Tag_141054590 { __forceinline Tag_141054590() {} __forceinline Tag_141054590(const Tag_141054590&) {} };','struct Tag_141054590 { bool b; __forceinline Tag_141054590() : b(false) {} };')):
        t=s.replace('struct Tag_141054590 {};',T)
        yield '%d.tmp'%a,t
        yield '%d.pre'%a,t.replace(R,'    Tag_141054590 tTag;\n'+R).replace('Tag_141054590(), pArg5','tTag, pArg5')
        yield '%d.post'%a,t.replace(C,'    Tag_141054590 tTag;\n'+C).replace('Tag_141054590(), pArg5','tTag, pArg5')
        h=t.rindex('// 0x0000000141054590')
        F='__forceinline void Forward_141054590(Target_141054590* pTarget, Result_141054590* pOut, void* pArg, Ref_141054590* pRef, %s tTag, void* pArg5, void* pArg6)\n{\n    pTarget->sub_00000001410546A0(pOut, pArg, pRef, tTag, pArg5, pArg6);\n}\n\n'
        for n,ty in(('fv','Tag_141054590'),('fr','const Tag_141054590&')):
            yield '%d.%s'%(a,n),t[:h]+F%ty+t[h:].replace(C,'    Forward_141054590(this, pOut, pArg, &tRef, Tag_141054590(), pArg5, pArg6);\n')
_g=gen
def gen():
    s=dict(g6b.gen())['10']
    s=s.replace('Tag_141054590 tTag, void*','const Tag_141054590& tTag, void*')
    yield 'ref',s
    yield 'ref2',s.replace('struct Tag_141054590 {};','struct Tag_141054590 { __forceinline Tag_141054590() {} };')
