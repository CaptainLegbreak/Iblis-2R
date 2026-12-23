import sys,itertools; sys.path.insert(0,'/root/s/tx'); import g6b
def gen():
    d=dict(g6b.gen()); s=d['10']
    C='    sub_00000001410D8970(pOut, pArg, &tRef, Tag_1410D8860(), pArg5, pArg6);\n'; assert C in s
    R='    Ref_1410D8860 tRef;\n'; assert R in s
    for a,T in enumerate(('struct Tag_1410D8860 {};','struct Tag_1410D8860 { __forceinline Tag_1410D8860() {} };','struct Tag_1410D8860 { __forceinline Tag_1410D8860() {} __forceinline Tag_1410D8860(const Tag_1410D8860&) {} };','struct Tag_1410D8860 { bool b; __forceinline Tag_1410D8860() : b(false) {} };')):
        t=s.replace('struct Tag_1410D8860 {};',T)
        yield '%d.tmp'%a,t
        yield '%d.pre'%a,t.replace(R,'    Tag_1410D8860 tTag;\n'+R).replace('Tag_1410D8860(), pArg5','tTag, pArg5')
        yield '%d.post'%a,t.replace(C,'    Tag_1410D8860 tTag;\n'+C).replace('Tag_1410D8860(), pArg5','tTag, pArg5')
        h=t.rindex('// 0x00000001410D8860')
        F='__forceinline void Forward_1410D8860(Target_1410D8860* pTarget, Result_1410D8860* pOut, void* pArg, Ref_1410D8860* pRef, %s tTag, void* pArg5, void* pArg6)\n{\n    pTarget->sub_00000001410D8970(pOut, pArg, pRef, tTag, pArg5, pArg6);\n}\n\n'
        for n,ty in(('fv','Tag_1410D8860'),('fr','const Tag_1410D8860&')):
            yield '%d.%s'%(a,n),t[:h]+F%ty+t[h:].replace(C,'    Forward_1410D8860(this, pOut, pArg, &tRef, Tag_1410D8860(), pArg5, pArg6);\n')
_g=gen
def gen():
    s=dict(g6b.gen())['10']
    s=s.replace('Tag_1410D8860 tTag, void*','const Tag_1410D8860& tTag, void*')
    yield 'ref',s
    yield 'ref2',s.replace('struct Tag_1410D8860 {};','struct Tag_1410D8860 { __forceinline Tag_1410D8860() {} };')
