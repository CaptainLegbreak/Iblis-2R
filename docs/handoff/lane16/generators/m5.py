import itertools,re
S=open('/tmp/b35.cpp').read()
def gen():
    i=S.index('    unsigned long nIndex;'); j=S.index('}\n',S.index('return (int)((unsigned',i))
    A=S[i:j]
    IDX=[A[:A.index('    return (int)')],
'''    unsigned long nIndex;
    if (!_BitScanForward(&nIndex, nMask))
    {
        do
        {
            ++pBlock;
            nMask = _mm_movemask_epi8(_mm_cmpeq_epi8(vZero, *pBlock));
        } while (!nMask);
        if (!_BitScanForward(&nIndex, nMask))
            nIndex = 32;
    }
''','''    unsigned long nFirst;
    unsigned int nIndex;
    if (_BitScanForward(&nFirst, nMask))
        nIndex = nFirst;
    else
    {
        do
        {
            ++pBlock;
            nMask = _mm_movemask_epi8(_mm_cmpeq_epi8(vZero, *pBlock));
        } while (!nMask);
        nIndex = _BitScanForward(&nFirst, nMask) ? nFirst : 32;
    }
''','''    int nIndex = First_X(nMask);
    if (nIndex == 32)
    {
        do
        {
            ++pBlock;
            nMask = _mm_movemask_epi8(_mm_cmpeq_epi8(vZero, *pBlock));
        } while (!nMask);
        nIndex = First_X(nMask);
    }
''','''    unsigned long nIndex;
    if (!_BitScanForward(&nIndex, nMask))
    {
        do
        {
            ++pBlock;
            nMask = _mm_movemask_epi8(_mm_cmpeq_epi8(vZero, *pBlock));
        } while (!nMask);
        nIndex = First_X(nMask);
    }
''']
    F='__forceinline int First_X(unsigned int nMask)\n{\n    unsigned long n;\n    return _BitScanForward(&n, nMask) ? (int)n : 32;\n}\n'
    R=['return (int)((unsigned int)(unsigned long long)pBlock - (unsigned int)(unsigned long long)pText) + nIndex;','return nIndex + (int)((unsigned int)(unsigned long long)pBlock - (unsigned int)(unsigned long long)pText);',
     'return (int)((const char*)pBlock - pText + nIndex);','return (int)((const char*)pBlock - pText) + (int)nIndex;','return (int)((const char*)pBlock + nIndex - pText);','return (int)nIndex + (int)((const char*)pBlock - pText);','return (int)(nIndex + ((const char*)pBlock - pText));','return (int)((const char*)pBlock + (int)nIndex - pText);','return (int)(unsigned long long)pBlock + nIndex - (int)(unsigned long long)pText;','return nIndex - (int)(unsigned long long)pText + (int)(unsigned long long)pBlock;','return (int)(((const char*)pBlock - pText) + (long long)(int)nIndex);']
    SH=['unsigned long long nShift = (unsigned long long)pText & 15;','unsigned long long nShift = (unsigned long long)pText - (unsigned long long)pBlock;','unsigned long long nShift = (unsigned long long)pText % 16;']
    SU=['>> (int)nShift) << (int)nShift','>> nShift) << nShift']
    PB=['(const __m128i*)((unsigned long long)pText & ~15ull)','(const __m128i*)(pText - ((unsigned long long)pText & 15))']
    for (a,x),(b,r),(c,h),(d,u),(e,q) in itertools.product(enumerate(IDX),enumerate(R),enumerate(SH),enumerate(SU),enumerate(PB)):
        t=S[:i]+x+'    '+r+'\n'+S[j:]
        t=t.replace(SH[0],h).replace('>> (int)nShift) << (int)nShift',u).replace(PB[0],q)
        if 'First_X' in x: t=t.replace('// The number of characters',F+'// The number of characters')
        yield '%d|%d|%d%d%d'%(a,b,c,d,e),t.replace('First_X','First_1407E3510')
