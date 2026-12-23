import itertools,re,sys; sys.path.insert(0,'/root/s/tx'); import m1
S=open('/home/claude/iblis-2r/queue/matched/140800D60/candidate.cpp').read()
SL=m1.SL.replace('1407E3510','140800250').replace('@F@','@F@')
def base():
    a=S.index('typedef void* (*AllocHook'); b=S.index('// The characters of a shared text, after')
    c=S.index("// A shared string's block"); d=S.index('// Holds a counted object.')
    e=S.index('struct Pack_140800D60')
    h=S[:a]+S[b:c]+S[d:e]
    h=h.replace('#include <emmintrin.h>\n','').replace('140800D60','140800250')
    h=re.sub(r'    __forceinline bool Equals\([^\n]*\n','',h)
    return h
MV='    __forceinline Ref_140800250(Ref_140800250&& t) : pShared(t.pShared) { t.pShared = nullptr; }\n'
B='''bool sub_0000000140817350(const char* pText, const char* pPrefix, unsigned int nTextLength, unsigned int nPrefixLength);   // 0x0000000140817350

// A folder that stands for a real one.
struct Mount_140800250
{
    unsigned char pad00[0x18];
    Text_140800250 tFolder;                 // 0x18
    Text_140800250 tRealFolder;             // 0x20
};
struct Mounts_140800250
{
    unsigned char pad00[0x28];
    Mount_140800250** ppMounts;             // 0x28
    unsigned int nMounts;                   // 0x30

    Text_140800250 sub_0000000140800250(const Text_140800250& tPath, SharedRef_0000000140614050* pFound) const;
};
@VIEW@
// The real path of a path below one of the folders, the last one that fits, or an empty text; and the folder that it's below.
// 0x0000000140800250
Text_140800250 Mounts_140800250::sub_0000000140800250(const Text_140800250& tPath, SharedRef_0000000140614050* pFound) const
{
    if (pFound)
        sub_000000014061D0E0(pFound, nullptr);
    if (tPath.IsEmpty())
        return Text_140800250();
    @DIR@
    @LOOP@
    {
@I@        const Mount_140800250* pMount = ppMounts[i];
        if (StartsWith(@AR@))
        {
            if (pFound)
                sub_000000014061D0E0(pFound, (Shared_0000000140614050*)ppMounts[i]);
            @FULL@
            Tidy(tReal);
            return tReal;
        }
    }
    return Text_140800250();
}
'''
VIEW='''struct View_140800250
{
    const char* pText;                      // 0x00
    unsigned int nLength;                   // 0x08

    __forceinline View_140800250(const Text_140800250& t)
    {
        const Shared_0000000140614050* p = t.tRef.pShared;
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
    return sub_0000000140817350(tText.pText, tPrefix.pText, tText.nLength, tPrefix.nLength);
}
'''
def gen():
    h0=base()
    for (vi,v),(ti,vt),(di,d),(li,l),(fi,f),(ri,rl) in itertools.product(
      enumerate(['pText = p->Data();\n            nLength = p->Length();','nLength = p->Length();\n            pText = p->Data();']),
      enumerate(['const View_140800250&','View_140800250']),
      enumerate(['const Text_140800250 tDir = AsFolder(tPath);','Text_140800250 tDir = tPath;\n    if (!tDir.IsEmpty() && !tDir.EndsWith(\'/\'))\n        tDir.Append(g_000000014171D2C4, 1);']),
      enumerate([('for (unsigned int i = nMounts; i-- != 0;)',''),('unsigned int i = nMounts;\n    while (i != 0)','        --i;\n'),('for (unsigned int i = nMounts; i != 0;)','        --i;\n')]),
      enumerate(['const char* pRest = tDir.Data() + pMount->tFolder.Length();','const char* pBase = tDir.Data();\n            const char* pRest = pBase + pMount->tFolder.Length();','const unsigned int nSkip = pMount->tFolder.Length();\n            const char* pRest = tDir.Data() + nSkip;']),
      enumerate(['','R'])):
        F='const Mount_140800250* pHere = ppMounts[i];\n            '+f+'\n            Text_140800250 tReal = pHere->tRealFolder;\n            if (pRest && *pRest)\n                sub_00000001407E5090((SharedRef_0000000140614050*)&tReal, pRest, StringLength_140800250(pRest));'
        h=h0.replace('    __forceinline ~Ref_140800250()',MV+'    __forceinline ~Ref_140800250()')
        h=h.replace('    __forceinline bool IsEmpty() const','    __forceinline unsigned int Length() const { return tRef.pShared ? tRef->Length() : 0; }\n    __forceinline bool IsEmpty() const',1)
        h=h.replace('// Holds a counted object.',SL.replace('@F@','static inline').replace('@N@','')+'\n// Holds a counted object.')
        s=h+B.replace('@VIEW@',VIEW.replace('@V@',v).replace('@VT@',vt)).replace('@DIR@',d).replace('@LOOP@',l[0]).replace('@I@',l[1]).replace('@AR@','tDir, pMount->tFolder').replace('@FULL@',F)
        if rl: s=s.replace('        return Text_140800250();\n    @','@')
        if rl: continue
        yield '%d%d%d%d%d'%(vi,ti,di,li,fi),s
