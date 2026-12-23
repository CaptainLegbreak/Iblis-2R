exec(open('/home/claude/gen/b24.py').read().split("out('140A36900'")[0])
def ed(v,n,*q,src='a'):
    s=open(W+v+'/%s.cpp'%src).read()
    for a,b in q:
        assert a in s,(v,a); s=s.replace(a,b)
    out(v,s,n)
for v in ('1413529D0','14132BD70'):
    s=tw('140B18DF0',v); n=0
    for sc in (0,1):
        for d in (0,1):
            t=s
            if sc: t=t.replace('// iblis: eh:sc\n','')
            if d: t=t.replace('pData) noexcept;','pData);')
            out(v,t,'xa%d'%n)
            out(v,t.replace('    virtual void Free(void* pMemory);','    virtual void Free(void* pMemory) noexcept;'),'xb%d'%n); n+=1
ed('140821730','b',('                tEntry.pObject->Destroy(1);','                pObject->Destroy(1);'),('            if (tEntry.pObject && _InterlockedExchangeAdd(&tEntry.pObject->','            Object_140821730* const pObject = tEntry.pObject;\n            if (pObject && _InterlockedExchangeAdd(&pObject->'))
# cursor moves in the parameter
old='''        unsigned int i = GetInfo(nKind).nOperands, j = 0;
        while (i)
            pReversed[j++] = pOperands[--i];
        return pReversed;'''
for k,t in enumerate(['''        unsigned int i = GetInfo(nKind).nOperands, j = 0;
        pOperands += i;
        while (i)
        {
            pReversed[j++] = *--pOperands;
            --i;
        }
        return pReversed;''','''        unsigned int i = GetInfo(nKind).nOperands, j = 0;
        const int* p = pOperands;
        while (i)
            pReversed[j++] = p[--i];
        return pReversed;''','''        const unsigned int nCount = GetInfo(nKind).nOperands;
        pOperands += nCount;
        for (unsigned int i = 0; i < nCount; ++i)
            pReversed[i] = *--pOperands;
        return pReversed;''','''        const unsigned int nCount = GetInfo(nKind).nOperands;
        for (unsigned int i = 0; i < nCount; ++i)
            pReversed[i] = pOperands[nCount - 1 - i];
        return pReversed;''']):
    ed('140A36900','bcde'[k],(old,t))
ed('140A36900','f',('int* sub_0000000140A36900(unsigned char nKind, int* pOperands, int* pReversed)','unsigned int* sub_0000000140A36900(unsigned char nKind, unsigned int* pOperands, unsigned int* pReversed)'))
g='''    const unsigned int nCount = tDims.Count();
    Ref_1410C2440 tOut(Make_1410C2440(nCount * 16));'''
for k,t in enumerate(['''    const unsigned int nCount = tDims.Count();
    const unsigned int nBytes = nCount * 16;
    Ref_1410C2440 tOut(Make_1410C2440(nBytes));''','''    const int nCount = tDims.Count();
    Ref_1410C2440 tOut(Make_1410C2440(nCount * 16));''','''    const unsigned int nCount = tDims.Count();
    Ref_1410C2440 tOut(Make_1410C2440(nCount * 4 * 4));''','''    const unsigned int nCount = tDims.Count();
    Ref_1410C2440 tOut(Make_1410C2440(nCount << 4));''','''    const unsigned int nCount = tDims.Count();
    Ref_1410C2440 tOut(Make_1410C2440(nCount * (unsigned int)sizeof(__m128)));''']):
    q=[(g,t)]
    if 'm128' in t: q.append(('#include <atomic>\n','#include <atomic>\n#include <xmmintrin.h>\n'))
    ed('1410C2440','bcdef'[k],*q)
for v in ('14097DA40','14097D8E0'):
    a=('Shared_%s* sub_0000000%s(Shared_%s* pResult, JsonObject* pObject)'%(v,v,v),'Shared_%s sub_0000000%s(JsonObject* pObject)'%(v,v))
    e=('    pResult->pObject = &pControl->tObject;\n    pResult->pControl = pControl;\n    return pResult;\n','    Shared_%s tResult;\n    tResult.pObject = &pControl->tObject;\n    tResult.pControl = pControl;\n    return tResult;\n'%v)
    ed(v,'c',a,e)
    ed(v,'d',(' value = Get_',' nValue = Get_'),('Control_%s(szName, value)'%v,'Control_%s(szName, nValue)'%v),('        return tFound->value.Get','        nValue = tFound->value.Get'),('    return 0;','    return nValue;'),('const char* szName)\n{\n    JsonIterator_%s tFound = Find_%s(pObject, &tIt, szName);\n    if (tFound != MemberEnd_%s(pObject) && tFound->value.Is'%(v,v,v)+('Int' if v.endswith('A40') else 'Uint'),'const char* szName)\n{\n    int nValue = 0;\n    JsonIterator_%s tFound = Find_%s(pObject, &tIt, szName);\n    if (tFound != MemberEnd_%s(pObject) && tFound->value.Is'%(v,v,v)+('Int' if v.endswith('A40') else 'Uint')))
    ed(v,'e',a,e,src='d')
for n,src in (('c','a'),('d','b')):
    ed('140912E60',n,('found=new(allocate(allocator,0x38,16))Node_140912E60{*bucket,*key,Value_140912E60()};','found=(Node_140912E60*)allocate(allocator,0x38,16);found->pNext=*bucket;found->nKey=*key;new(&found->tValue)Value_140912E60();'),src=src)
c='void sub_000000014080C030(Result_14080C030* pResult, const char* szBegin, const char* szEnd)'
old2='''    pResult->fValue = 0;
    if (!szEnd)
    {
        unsigned int nLength = 0;
        if (szBegin)
            nLength = SseStrlen_14080C030(szBegin);
'''
ed('14080C030','b',(old2,'''    unsigned int nLength = 0;
    pResult->fValue = 0;
    if (!szEnd)
    {
        if (szBegin)
            nLength = SseStrlen_14080C030(szBegin);
'''))
ed('14080C030','c',('pResult->fValue = 0;','*(int*)&pResult->fValue = 0;'))
ed('14080C030','d',('float','int'),('fValue','nValue'))
