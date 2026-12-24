import itertools,sys; sys.path.insert(0,'/root/s/tx'); import lib
def gen():
    V='1410551C0'
    T='''struct Loader_@
{
    virtual void v00();
    virtual void v08();
    virtual Ref_@ Load(const Ref_@& tRef, int nArg, bool bMake);   // 0x10
};
// Something loaded, whose contents follow the count.
struct Loaded_@ : Shared_00000001405A5060
{
    int aContents[1];                       // 0x10
};
struct Reader_@
{
    virtual void v00();
    virtual bool Read(const void* pContents, void* pArg);   // 0x08
};
void sub_0000000141054FC0(Reader_@* pReader);   // 0x0000000141054FC0

// Reads what a path names, making it when it isn't there; empties the reader when there is nothing to read.
// 0x00000001410551C0
bool sub_00000001410551C0(Reader_@* pReader, Loader_@* pLoader, const Path_@& tPath, void* pArg)
{
@B@}
'''
    B=['''    Ref_@ tLoaded = pLoader->Load(Whole_@(tPath), 0, true);
    if (tLoaded.p)
        return pReader->Read(static_cast<Loaded_@*>(tLoaded.p)->aContents, pArg);
    sub_0000000141054FC0(pReader);
    return false;
''','''    Ref_@ tLoaded = pLoader->Load(Whole_@(tPath), 0, true);
    if (!tLoaded.p)
    {
        sub_0000000141054FC0(pReader);
        return false;
    }
    return pReader->Read(static_cast<Loaded_@*>(tLoaded.p)->aContents, pArg);
''','''    Ref_@ tLoaded = pLoader->Load(Whole_@(tPath), 0, true);
    bool bRead;
    if (tLoaded.p)
        bRead = pReader->Read(static_cast<Loaded_@*>(tLoaded.p)->aContents, pArg);
    else
    {
        sub_0000000141054FC0(pReader);
        bRead = false;
    }
    return bRead;
''']
    for bh,std,(bi,b) in itertools.product((0,1),(True,False),enumerate(B)):
        yield '%d%d%d'%(bh,std,bi),lib.base(V,bh,std)+T.replace('@B@',b).replace('@',V)
