import itertools,sys; sys.path.insert(0,'/root/s/tx'); import lib,i5
def gen():
    V='1410D8860'
    T='''// Says nothing but its type.
struct Tag_@ {};
struct Result_@;
struct Target_@;
Result_@* sub_00000001410D8970(Target_@* pTarget, Result_@* pOut, void* pArg, const Ref_@* pRef, Tag_@ tTag, void* pArg5, void* pArg6);   // 0x00000001410D8970

// The same with the whole path of a name.
// 0x00000001410D8860
Result_@* sub_00000001410D8860(Target_@* pTarget, Result_@* pOut, void* pArg, const Path_@* pPath, void* pArg5, void* pArg6)
{
@B@}
'''
    B=['''    Tag_@ tTag{};
    Whole_@ tWhole(*pPath);
    sub_00000001410D8970(pTarget, pOut, pArg, &tWhole, tTag, pArg5, pArg6);
    return pOut;
''','''    Tag_@ tTag{};
    sub_00000001410D8970(pTarget, pOut, pArg, &(const Ref_@&)Whole_@(*pPath), tTag, pArg5, pArg6);
    return pOut;
''','''    Tag_@ tTag{};
    Whole_@ tWhole(*pPath);
    return sub_00000001410D8970(pTarget, pOut, pArg, &tWhole, tTag, pArg5, pArg6);
''']
    for bh,std,(bi,b),d in itertools.product((0,1),(True,False),enumerate(B),(0,1)):
        s=lib.base(V,bh,std)
        if d: s=i5.two(s,V).replace(i5.OLDD,i5.NEWD)
        yield '%d%d%d%d'%(bh,std,bi,d),s+T.replace('@B@',b).replace('@',V)
