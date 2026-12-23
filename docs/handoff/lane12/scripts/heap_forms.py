import itertools
S=open('h0.cpp').read(); hd=S[:S.index('namespace\n')]
V='140B74950'; T='Entry_'+V; L='Less_'+V
n=0
for prom,topf,argord,popv,sortf,ref,mk in itertools.product((0,1),(0,1),(0,1),(0,1),(0,1,2),('&&',' ','const &'),(0,1)):
    tv={'&&':T+'&& tValue',' ':T+' tValue','const &':'const '+T+'& tValue'}[ref]
    promo='''    while (nHole > nTop)
    {
        const long long nParent = (nHole - 1) >> 1;
        if (!tLess(pFirst[nParent], tValue))
            break;
        pFirst[nHole] = pFirst[nParent];
        nHole = nParent;
    }
    pFirst[nHole] = tValue;
'''
    if prom:
        P='__forceinline void PromoteHeap(%s* pFirst, long long nTop, long long nHole, %s, %s tLess)\n{\n    for (long long nParent = (nHole - 1) >> 1; nHole > nTop && tLess(pFirst[nParent], tValue); nParent = (nHole - 1) >> 1)\n    {\n        pFirst[nHole] = pFirst[nParent];\n        nHole = nParent;\n    }\n    pFirst[nHole] = tValue;\n}\n'%(T,tv,L)
        promo='    PromoteHeap(pFirst, nTop, nHole, %s, tLess);\n'%('static_cast<%s&&>(tValue)'%T if ref=='&&' else 'tValue')
    else: P=''
    args=['%s* pFirst'%T,'long long nTop','long long nBottom','long long nHole',tv,L+' tLess']
    if argord: args=['%s* pFirst'%T,'long long nHole','long long nBottom','long long nTop',tv,L+' tLess']
    A='__forceinline void AdjustHeap(%s)\n{\n'%', '.join(args)
    A+='    long long nChild = 2 * nHole + 2;\n'+('    while (nChild < nBottom)\n    {\n' if topf else '    for (; nChild < nBottom; nChild = 2 * nChild + 2)\n    {\n')
    A+='        if (tLess(pFirst[nChild], pFirst[nChild - 1]))\n            --nChild;\n        pFirst[nHole] = pFirst[nChild];\n        nHole = nChild;\n'+('        nChild = 2 * nChild + 2;\n' if topf else '')+'    }\n'
    A+='    if (nChild == nBottom)\n    {\n        pFirst[nHole] = pFirst[nChild - 1];\n        nHole = nChild - 1;\n    }\n'+promo+'}\n'
    mv='static_cast<%s&&>(tValue)'%T if ref=='&&' else 'tValue'
    call=lambda h,c:'AdjustHeap(pFirst, %s, %s, %s, %s, tLess);\n'%(h,c,h,mv)
    M=S[S.index('__forceinline void MakeHeap'):S.index('__forceinline void SortHeap')]
    M=M[:M.index('            AdjustHeap')]+'            '+call('nHole','nCount')+M[M.index('            if (nHole == 0)'):]
    if mk: M=M.replace('        for (long long nHole = (nCount >> 1) - 1;; --nHole)\n        {','        long long nHole = ((nCount - 2) >> 1) + 1;\n        do\n        {\n            --nHole;').replace('            if (nHole == 0)\n                break;\n        }','        } while (nHole != 0);')
    pop='''        %s tValue = pLast[-1];
        pLast[-1] = *pFirst;
        '''%T if popv else '''        --pLast;
        %s tValue = *pLast;
        *pLast = *pFirst;
        '''%T
    cnt='pLast - pFirst - 1' if popv else 'pLast - pFirst'
    dec='--pLast' if popv else ''
    if sortf==0: Q='    for (; pLast - pFirst > 1; %s)\n    {\n%s%s    }\n'%(dec,pop,call('0',cnt))
    elif sortf==1: Q='    while (pLast - pFirst > 1)\n    {\n%s%s%s    }\n'%(pop,call('0',cnt),'        --pLast;\n' if popv else '')
    else: Q='    long long nCount = pLast - pFirst;\n    while (nCount > 1)\n    {\n%s        nCount = pLast - pFirst%s;\n        %s%s    }\n'%(pop[:-8],' - 1' if popv else '',call('0','nCount'),'        --pLast;\n' if popv else '')
    tail=S[S.index('// 0x0000000140B74950'):]
    open('he_%d%d%d%d%d%s%d.cpp'%(prom,topf,argord,popv,sortf,{'&&':'m',' ':'v','const &':'c'}[ref],mk),'w').write(hd+'namespace\n{\n'+P+A+'}\n\n'+M+'__forceinline void SortHeap_%s(%s* pFirst, %s* pLast, %s tLess)\n{\n%s}\n\n'%(V,T,T,L,Q)+tail); n+=1
print(n)
