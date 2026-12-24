import itertools,re,sys; sys.path.insert(0,'/root/s/tx'); import m1
S=open('/home/claude/iblis-2r/queue/matched/14078FC40/candidate.cpp').read()
SL=m1.SL.replace('1407723F0','14078F130').replace('@F@','@F@')
def base():
    a=S.index('typedef void* (*AllocHook'); b=S.index('// The characters of a shared text, after')
    c=S.index("// A shared string's block"); d=S.index('// Holds a counted object.')
    e=S.index('struct Pack_14078FC40')
    h=S[:a]+S[b:c]+S[d:e]
    h=h.replace('#include <emmintrin.h>\n','').replace('14078FC40','14078F130')
    h=re.sub(r'    __forceinline bool Equals\([^\n]*\n','',h)
    return h
MV='    __forceinline Ref_14078F130(Ref_14078F130&& t) : pShared(t.pShared) { t.pShared = nullptr; }\n'
B='''bool sub_00000001407A6230(const char* pText, const char* pPrefix, unsigned int nTextLength, unsigned int nPrefixLength);   // 0x00000001407A6230

// A folder that stands for a real one.
struct Mount_14078F130
{
    unsigned char pad00[0x18];
    Text_14078F130 tFolder;                 // 0x18
    Text_14078F130 tRealFolder;             // 0x20
};
struct Mounts_14078F130
{
    unsigned char pad00[0x28];
    Mount_14078F130** ppMounts;             // 0x28
    unsigned int nMounts;                   // 0x30

    Text_14078F130 sub_000000014078F130(const Text_14078F130& tPath, SharedRef_00000001405A5060* pFound) const;
};
@VIEW@
// The real path of a path below one of the folders, the last one that fits, or an empty text; and the folder that it's below.
// 0x000000014078F130
Text_14078F130 Mounts_14078F130::sub_000000014078F130(const Text_14078F130& tPath, SharedRef_00000001405A5060* pFound) const
{
    if (pFound)
        sub_00000001405AD780(pFound, nullptr);
    if (tPath.IsEmpty())
        return Text_14078F130();
    @DIR@
    @LOOP@
    {
@I@        const Mount_14078F130* pMount = ppMounts[i];
        if (StartsWith(@AR@))
        {
            if (pFound)
                sub_00000001405AD780(pFound, (Shared_00000001405A5060*)ppMounts[i]);
            @FULL@
            Tidy(tReal);
            return tReal;
        }
    }
    return Text_14078F130();
}
'''
VIEW='''struct View_14078F130
{
    const char* pText;                      // 0x00
    unsigned int nLength;                   // 0x08

    __forceinline View_14078F130(const Text_14078F130& t)
    {
        const Shared_00000001405A5060* p = t.tRef.pShared;
        if (p)
        {
            @V@
        }
        else
        {
            pText = nullptr;
            nLength = 0;
        }
    }
};
__forceinline bool StartsWith(@VT@ tText, @VT@ tPrefix)
{
    return sub_00000001407A6230(tText.pText, tPrefix.pText, tText.nLength, tPrefix.nLength);
}
'''
def gen():
    h0=base()
    for (vi,v),(ti,vt),(di,d),(li,l),(fi,f),(ri,rl) in itertools.product(
      enumerate(['pText = p->Data();\n            nLength = p->Length();','nLength = p->Length();\n            pText = p->Data();']),
      enumerate(['const View_14078F130&','View_14078F130']),
      enumerate(['const Text_14078F130 tDir = AsFolder(tPath);','Text_14078F130 tDir = tPath;\n    if (!tDir.IsEmpty() && !tDir.EndsWith(\'/\'))\n        tDir.Append(g_0000000141631240, 1);']),
      enumerate([('for (unsigned int i = nMounts; i-- != 0;)',''),('unsigned int i = nMounts;\n    while (i != 0)','        --i;\n'),('for (unsigned int i = nMounts; i != 0;)','        --i;\n')]),
      enumerate(['const char* pRest = tDir.Data() + pMount->tFolder.Length();','const char* pBase = tDir.Data();\n            const char* pRest = pBase + pMount->tFolder.Length();','const unsigned int nSkip = pMount->tFolder.Length();\n            const char* pRest = tDir.Data() + nSkip;']),
      enumerate(['','R'])):
        F='const Mount_14078F130* pHere = ppMounts[i];\n            '+f+'\n            Text_14078F130 tReal = pHere->tRealFolder;\n            if (pRest && *pRest)\n                sub_0000000140773F70((SharedRef_00000001405A5060*)&tReal, pRest, StringLength_14078F130(pRest));'
        h=h0.replace('    __forceinline ~Ref_14078F130()',MV+'    __forceinline ~Ref_14078F130()')
        h=h.replace('    __forceinline bool IsEmpty() const','    __forceinline unsigned int Length() const { return tRef.pShared ? tRef->Length() : 0; }\n    __forceinline bool IsEmpty() const',1)
        h=h.replace('// Holds a counted object.',SL.replace('@F@','static inline').replace('@N@','')+'\n// Holds a counted object.')
        s=h+B.replace('@VIEW@',VIEW.replace('@V@',v).replace('@VT@',vt)).replace('@DIR@',d).replace('@LOOP@',l[0]).replace('@I@',l[1]).replace('@AR@','tDir, pMount->tFolder').replace('@FULL@',F)
        if rl: s=s.replace('        return Text_14078F130();\n    @','@')
        if rl: continue
        yield '%d%d%d%d%d'%(vi,ti,di,li,fi),s
