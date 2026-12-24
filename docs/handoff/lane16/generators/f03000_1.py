import itertools,re
S=open('/home/claude/iblis-2r/queue/matched/14078F130/candidate.cpp').read()
def head(va):
    a=S.index('void sub_00000001405AD780'); b=S.index('// Holds a counted object.'); c=S.index("// A folder's path ends in a slash.")
    h=S[:a]+S[b:c]
    h=re.sub(r'    __forceinline bool EndsWith.*?\n    }\n','',h,flags=re.S); h=re.sub(r'    __forceinline void Append.*?\n    }\n','',h,flags=re.S)
    return h.replace('14078F130',va)
B='''
struct File_140E7EB50;
// The values that begin a file: their sizes, and whether it has to be converted.
struct Format_140E7EB50
{
    @T@ b0;                     // 0x00
    @T@ b1;                     // 0x01
    @T@ b2;                     // 0x02
    @T@ b3;                     // 0x03
    int n4;                                 // 0x04
    int n8;                                 // 0x08
};
bool sub_0000000140E7EB50(File_140E7EB50* pFile, const Format_140E7EB50* pFormat, int nArg3, bool* pConverted);   // 0x0000000140E7EB50
struct Loaders_140795C00
{
    Text_140E7ECD0 sub_0000000140795C00(File_140E7EB50* pFile, const View_140E7ECD0& tPath);   // 0x0000000140795C00
};
Text_140E7ECD0 sub_0000000140E7F2A0(const Text_140E7ECD0& tFile, const Format_140E7EB50& tFormat, void* pArg4);   // 0x0000000140E7F2A0

// 0x0000000140E7ECD0
Text_140E7ECD0 sub_0000000140E7ECD0(File_140E7EB50* pFile, const Text_140E7ECD0& tName, const Format_140E7EB50& tFormat, Loaders_140795C00* pLoaders, void* pArg6)
{
    Text_140E7ECD0 tPath = tName;
    Tidy(tPath);
    const View_140E7ECD0 tView(tPath);
    bool bConverted = false;
    @IF@
        return Text_140E7ECD0();
    @CP@
    if (bConverted)
    {
        *(int*)&tUsed = 0x1010101;
        tUsed.n8 = 0;
    }
    @Q@Text_140E7ECD0 tRead = pLoaders->sub_0000000140795C00(pFile, tView);
    if (!tRead.tRef.pShared)
        return Text_140E7ECD0();
    return sub_0000000140E7F2A0(tRead, tUsed, pArg6);
}
'''
VS=['''    const char* pText;                      // 0x00
    unsigned int nLength;                   // 0x08

    __forceinline View_@(const Text_@& t) : pText(t.Data()), nLength(t.Length()) {}
''','''    const char* pText;                      // 0x00
    unsigned int nLength;                   // 0x08

    __forceinline View_@(const Text_@& t)
    {
        const Shared_00000001405A5060* p = t.tRef.pShared;
        pText = p ? p->Data() : nullptr;
        nLength = p ? p->Length() : 0;
    }
''']
CP=['Format_140E7EB50 tUsed = tFormat;','Format_140E7EB50 tUsed(tFormat);']
def native(k,ord):
    t=['tFormat.b%d'%i for i in (range(4) if ord else range(3,-1,-1))]; z='tFormat.n8 == 0'
    if k==0: return '('+' & '.join(t+['('+z+')'])+')'
    if k==1: return '('+' & '.join(['('+z+')']+t)+')'
    if k==2: return '('+' && '.join(t+[z])+')'
    return '('+' & '.join('('+x+' != 0)' for x in t)+' & ('+z+'))'
def gen():
    h=head('140E7ECD0')
    for (vi,v),T,k,o,c in itertools.product(enumerate(VS),['bool','unsigned char'],range(4),(0,1),(0,)):
        n=native(k,o)
        yield 'v%d %s k%d o%d'%(vi,T,k,o),h+'struct View_140E7ECD0\n{\n'+v.replace('@','140E7ECD0')+'};\n'+B.replace('@T@',T).replace('@IF@','if (!%s && !sub_0000000140E7EB50(pFile, &tFormat, 0, &bConverted))'%n).replace('@CP@',CP[c]).replace('@Q@','')
