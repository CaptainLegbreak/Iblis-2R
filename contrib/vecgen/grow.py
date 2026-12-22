# grow forms; P = prefix for members ('' or 't.')
import re
def forms(src):
    out={}
    P='t.' if 't.nCapacity + t.nCapacity / 2' in src or 't.nCapacity + (t.nCapacity' in src else ''
    ind=re.search(r'\n( +)(?:const )?unsigned long long nNew = ',src)[1]
    m=re.search(r'\n +(?:const )?unsigned long long nNew = [^\n]*\n(?: +if \(nNew < nWanted\)\n +nNew = nWanted;\n)?',src)
    old=m[0]; C=P+'nCapacity'
    def f(*l): return [(old,'\n'+''.join(ind+x+'\n' for x in l))]
    U='unsigned long long '
    out['max']=f(U+f'nNew = {C} + {C} / 2;','if (nNew < nWanted)','    nNew = nWanted;')
    out['maxs']=f(U+f'nNew = {C} + ({C} >> 1);','if (nNew < nWanted)','    nNew = nWanted;')
    out['maxr']=f(U+f'nNew = {C} + {C} / 2;','if (nWanted > nNew)','    nNew = nWanted;')
    out['maxge']=f(U+f'nNew = nWanted;',f'if ({C} + {C} / 2 >= nWanted)',f'    nNew = {C} + {C} / 2;')
    out['ter']=f('const '+U+f'nNew = {C} + {C} / 2 < nWanted ? nWanted : {C} + {C} / 2;')
    out['ter2']=f('const '+U+f'nNew = {C} + {C} / 2 >= nWanted ? {C} + {C} / 2 : nWanted;')
    out['tl']=f('const '+U+f'nMore = {C} + {C} / 2;','const '+U+'nNew = nMore < nWanted ? nWanted : nMore;')
    out['tl2']=f('const '+U+f'nMore = {C} + {C} / 2;','const '+U+'nNew = nMore >= nWanted ? nMore : nWanted;')
    out['step']=f('const '+U+f'nNew = {C} + ({C} + ({C} >> 1) >= nWanted ? {C} >> 1 : nWanted - {C});')
    out['steph']=f('const '+U+f'nHalf = {C} >> 1;','const '+U+f'nNew = {C} + ({C} + nHalf >= nWanted ? nHalf : nWanted - {C});')
    out['steps']=f('const '+U+f'nStep = {C} + ({C} >> 1) >= nWanted ? {C} >> 1 : nWanted - {C};','const '+U+f'nNew = nStep + {C};')
    out['steplt']=f('const '+U+f'nNew = {C} + ({C} + ({C} >> 1) < nWanted ? nWanted - {C} : {C} >> 1);')
    out['stepif']=f(U+f'nStep = {C} >> 1;',f'if ({C} + nStep < nWanted)',f'    nStep = nWanted - {C};','const '+U+f'nNew = {C} + nStep;')
    out['stepadd']=f(U+f'nNew = {C} >> 1;',f'if ({C} + nNew < nWanted)',f'    nNew = nWanted - {C};',f'nNew += {C};')
    out['ref']=f(U+f'nMore = {C} + {C} / 2;','const '+U+'& nNew = nMore < nWanted ? nWanted : nMore;')
    X=[('const '+U,'&'),('const '+U,''),(U,'')]
    def fn(nm,body,ty): return '%sstatic __forceinline %s%s %s(%s%s a, %s%s b) { return %s; }\n'%(ind[4:] if len(ind)>4 and 't.' not in P else '',ty[0].replace(U,U.strip())+('' if ty[1] else ''),ty[1],nm,ty[0],ty[1],ty[0],ty[1],body)
    hdr=re.search(r'\n[^\n]*(?:void|bool) Reserve\w*\([^\n]*\n',src)
    if hdr:
        for i,ty in enumerate(X):
            for j,(b,c) in enumerate([('a < b ? b : a','a'),('a >= b ? a : b','a'),('b > a ? b : a','a'),('b <= a ? a : b','a'),('a < b ? b : a','w'),('b < a ? a : b','a')]):
                call=f'{C} + {C} / 2, nWanted' if c=='a' else f'nWanted, {C} + {C} / 2'
                out[f'M{i}{j}']=[(hdr[0],'\n'+fn('Larger',b,ty)+hdr[0][1:])]+f('const '+U+f'nNew = Larger({call});')
    a=f'\n{ind}{C} = nNew;\n'
    asn={'':[]}
    if a in src:
        asn['n']=[(a,f'\n{ind}const {U}nSet = nNew;\n{ind}{C} = nSet;\n')]
    if a in src:
        w=(P[:-1] if P else '(*this)')
        for i,e in enumerate(['((nNew ^ nWord) & 0x7FFFFFFFFFFFFFFF) ^ nWord','nWord ^ ((nWord ^ nNew) & 0x7FFFFFFFFFFFFFFF)','(nWord & 0x8000000000000000) | (nNew & 0x7FFFFFFFFFFFFFFF)','(nNew & 0x7FFFFFFFFFFFFFFF) | (nWord & 0x8000000000000000)']):
            asn[f'w{i}']=[(a,f'\n{ind}{U}& nWord = reinterpret_cast<{U.strip()}*>(&{w})[2];\n{ind}nWord = {e};\n')]
        asn['r']=[(a,f'\n{ind}auto& tSelf = {w};\n{ind}tSelf.nCapacity = nNew;\n')]
    return {k+x:v+asn[x] for k,v in out.items() for x in asn}
