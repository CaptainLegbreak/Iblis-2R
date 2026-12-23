import itertools,sys; sys.path.insert(0,'/root/s/tx'); import g8
def gen():
    b=dict(g8.gen())['re00']
    i=b.index('__forceinline void SetLength_'); j=b.index('// Empties a text')
    body=b[i:j]; k=body.index('    unsigned int nOld'); e=body.index('    p->nLength = (p')
    L=['    unsigned int n = p->nLength & 0x3FFFFFFF;\n    while ((int)(n - nNew) > 1)\n    {\n        --n;\n        pText[n] = 0;\n    }\n',
       '    unsigned int n = p->nLength & 0x3FFFFFFF;\n    while ((int)(n - nNew) > 1)\n        pText[--n] = 0;\n',
       '    unsigned int n = p->nLength & 0x3FFFFFFF;\n    int nExtra = n - nNew;\n    for (; nExtra > 1; nExtra = n - nNew)\n    {\n        --n;\n        pText[n] = 0;\n    }\n',
       '    unsigned int n = p->nLength & 0x3FFFFFFF;\n    for (int i = n - nNew; i > 1; --i)\n        pText[--n] = 0;\n',
       '    int n = p->nLength & 0x3FFFFFFF;\n    while (n - nNew > 1)\n    {\n        --n;\n        pText[(unsigned int)n] = 0;\n    }\n']
    HW='''// The characters of a shared text to write to.
__forceinline char* Write_1407E4D20(Shared_0000000140614050* p)
{
    if (!p)
        return nullptr;
    return p->nLength < 0 ? *(char**)p->aText : p->aText;
}
'''
    W=[HW,HW.replace('    if (!p)\n        return nullptr;\n    return p->nLength < 0 ? *(char**)p->aText : p->aText;\n','''    char* pText;
    if (p)
    {
        pText = p->aText;
        if (p->nLength < 0)
            pText = *(char**)pText;
    }
    else
        pText = nullptr;
    return pText;
'''),HW.replace('    if (!p)\n        return nullptr;\n    return p->nLength < 0 ? *(char**)p->aText : p->aText;\n','''    if (!p)
        return nullptr;
    char* pText = p->aText;
    if (p->nLength < 0)
        pText = *(char**)pText;
    return pText;
''')]
    for (li,l),(wi,w) in itertools.product(enumerate(L),enumerate(W)):
        yield '%d%d'%(li,wi),b[:i]+w+body[:k]+l+body[e:]+b[j:].replace('*Data_1407E4D20(pText->pShared) = 0','*Write_1407E4D20(pText->pShared) = 0')
