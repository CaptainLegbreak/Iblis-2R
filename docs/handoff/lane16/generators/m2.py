import itertools,sys; sys.path.insert(0,'/root/s/tx'); import m1
def gen():
    for n,(k,s) in enumerate(m1.gen()):
        if not k.startswith('static') or 'const StringView_1407E3410 v' in s: continue
        if 'nBase + 1)' in s : continue
        if '    const Param_1407E3510* p = pParams;' in s: continue
        if '* t = &' in s or 'tWhole.Append(szShort)' in s: continue
        for (i,a),(j,b),(l,c) in itertools.product(enumerate(['unsigned int nShift = (unsigned int)(unsigned long long)pText & 15;','unsigned long long nShift = (unsigned long long)pText & 15;','unsigned int nShift = (unsigned int)((unsigned long long)pText & 15);','const int nShift = (int)((long long)pText & 15);']),
            enumerate(['>> nShift) << nShift','>> (int)nShift) << (int)nShift','& (~0u << nShift)','/ (1u << nShift) << nShift']),
            enumerate(['return (int)((unsigned int)(unsigned long long)pBlock - (unsigned int)(unsigned long long)pText) + nIndex;','return (int)((const char*)pBlock - pText + nIndex);','return (int)((const char*)pBlock - pText) + (int)nIndex;','return (int)((const char*)pBlock + nIndex - pText);','return (int)((const char*)pBlock + (int)nIndex - pText);'])):
            t=s.replace('unsigned int nShift = (unsigned int)(unsigned long long)pText & 15;',a).replace('>> nShift) << nShift',b).replace('return (int)((unsigned int)(unsigned long long)pBlock - (unsigned int)(unsigned long long)pText) + nIndex;',c)
            yield '%d%d%d|'%(i,j,l)+k,t
