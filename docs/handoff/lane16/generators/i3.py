import itertools,sys; sys.path.insert(0,'/root/s/tx'); import lib
def gen():
    V='1407F1190'
    T='''struct Files_@
{
    virtual void v00(); virtual void v08(); virtual void v10(); virtual void v18(); virtual void v20(); virtual void v28(); virtual void v30();
    virtual void v38(); virtual void v40(); virtual void v48(); virtual void v50(); virtual void v58(); virtual void v60(); virtual void v68();
    virtual bool Do(const Ref_@& tFrom, const Ref_@& tTo, bool bArg);   // 0x70

    bool sub_00000001407F1190(const Path_@& tFrom, const Path_@& tTo);
};

// The same with the whole paths of two names.
// 0x00000001407F1190
bool Files_@::sub_00000001407F1190(const Path_@& tFrom, const Path_@& tTo)
{
@B@}
'''
    B=['    return Do(Whole_@(tFrom), Whole_@(tTo), true);\n','    Whole_@ tWholeFrom(tFrom);\n    Whole_@ tWholeTo(tTo);\n    return Do(tWholeFrom, tWholeTo, true);\n']
    for bh,std,(bi,b) in itertools.product((0,1),(True,False),enumerate(B)):
        yield '%d%d%d'%(bh,std,bi),lib.base(V,bh,std)+T.replace('@B@',b).replace('@',V)
