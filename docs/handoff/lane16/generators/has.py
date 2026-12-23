"""inline helpers for a shared text: H(suffix, type, pointer expr on p, length field, text expr)"""
def H(v,ty,ln='p->nLength',tx='p->aInline',q=0,length=False):
    s='''// The characters of a shared text, which are in place or elsewhere, or null for none.
__forceinline const char* Data_%s(const %s* p)
{
    const char* pText = nullptr;
    if (p)
    {
        pText = %s;
        if (%s < 0)
            pText = *(const char* const*)pText;
    }
    return pText;
}
// Tells whether a shared text has any characters.
__forceinline bool HasText_%s(const %s* p)
{
    const char* pText = Data_%s(p);
    int nHas = 0;
    if (pText && *pText)
        nHas = 1;
    return nHas != 0;
}
'''%(v,ty,tx,ln,v,ty,v)
    if length: s='// The length of a shared text, 0 for none.\n__forceinline unsigned int Length_%s(const %s* p) { return p ? %s & 0x3FFFFFFF : 0; }\n'%(v,ty,ln)+s
    return s
