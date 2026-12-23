import itertools,re,sys; sys.path.insert(0,'/root/s/tx'); import q1
MK=['''__forceinline Text_X Make_X(const char* sz)
{
    if (!sz || !*sz)
        return Text_X();
    Raw_X tRaw;
    return Text_X((Text_X&&)*sub_00000001407E4900(&tRaw, sz));
}
''','''__forceinline Text_X Make_X(const char* sz)
{
    if (sz && *sz)
    {
        Raw_X tRaw;
        return Text_X((Text_X&&)*sub_00000001407E4900(&tRaw, sz));
    }
    return Text_X();
}
''','''__forceinline Ref_X MakeRef_X(const char* sz)
{
    if (sz && *sz)
    {
        Raw_X tRaw;
        return Ref_X((Ref_X&&)sub_00000001407E4900(&tRaw, sz)->tRef);
    }
    return Ref_X();
}
''']
D=['''        const char* sz = aText;
        if (nLength >= 0)
            return sz;
        return *(const char* const*)sz;
''','''        const char* sz = aText;
        if (nLength < 0)
            sz = *(const char* const*)sz;
        return sz;
''']
DT=['return tRef.pShared ? tRef->Data() : nullptr;','const char* sz;\n        const Shared_0000000140614050* p = tRef.pShared;\n        if (p)\n        {\n            sz = p->aText;\n            if (p->nLength < 0)\n                sz = *(const char* const*)sz;\n        }\n        else\n            sz = nullptr;\n        return sz;','return tRef->Data();']
LT=['tPath.Length() == 0','!tPath.Length()','tPath.IsEmpty0()','!tPath.tRef.pShared || tPath.tRef->Length() == 0','sub_x']
def gen(V='1409B5FC0'):
    for k,s in q1.gen():
        if k[0]!='0' or k[2]!='0' or k[3]!='0': continue
        for (m,mk),(d,dd),(e,dt),l,u in itertools.product(enumerate(MK),enumerate(D),enumerate(DT),range(4),(0,1)):
            t=s
            i=t.index('    __forceinline explicit Text_'+V+'(const char* sz)'); j=t.index('    __forceinline const char* Data() const { return tRef'); 
            if m==2: t=t[:i]+'    __forceinline explicit Text_X(const char* sz) : tRef(MakeRef_X(sz)) {}\n'+t[j:]; 
            else: t=t[:i]+t[j:]
            if m==2: 
                t=t.replace('struct Text_'+V+'\n{','__declspec(empty)struct Text_'+V+'\n{').replace('__declspec(empty)','')
                continue
            else: t=t.replace('\nstruct String_000000014005D060',mk+'\nstruct String_000000014005D060',1).replace('Text_'+V+'(szRest)','Make_X(szRest)')
            t=t.replace(D[0],dd).replace(DT[0],dt).replace(LT[0],LT[l])
            t=t.replace('    __forceinline unsigned int Length() const { return tRef','    __forceinline bool IsEmpty0() const\n    {\n        const Shared_0000000140614050* p = tRef.pShared;\n        return !p || !(p->nLength & 0x3FFFFFFF);\n    }\n    __forceinline unsigned int Length() const { return tRef')
            if u: 
                if '__forceinline' not in t: continue
                t=t.replace('static inline','__forceinline')
            yield '%s|%d%d%d%d%d'%(k[1],m,d,e,l,u),t.replace('_X','_'+V)
