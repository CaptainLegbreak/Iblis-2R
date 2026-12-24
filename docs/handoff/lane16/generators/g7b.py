import itertools,sys; sys.path.insert(0,'/root/s/tx'); import g7
def gen():
    s=dict(g7.gen())['locuns0']
    i=s.index('    int nCapacity = pTable->nCapacity;'); H=s[:i]
    pre={'l':'''        const int* pX = nullptr;
''' }
    INIT=['''        unsigned int nMask = nCapacity - 1;
        unsigned int nSlot = sub_00000001407762A0(pKey->pText, pKey->nLength, pKey->nLength) & nMask;
''','''        unsigned int nSlot = sub_00000001407762A0(pKey->pText, pKey->nLength, pKey->nLength) & (nCapacity - 1);
''','''        unsigned int nHash = sub_00000001407762A0(pKey->pText, pKey->nLength, pKey->nLength);
        unsigned int nMask = nCapacity - 1;
        unsigned int nSlot = nHash & nMask;
''']
    LOC='''        int* pSlots = pTable->pSlots;
        const Pool_140776040* pPool = g_0000000141CF8E20;
        const int nDeleted = g_0000000141C49094;
'''
    LOOP=['''        for (unsigned int nProbe = 0; pSlots[nSlot] >= 0 || pSlots[nSlot] == nDeleted; nSlot = (nSlot + ++nProbe) & @M@)
        {
            if (pSlots[nSlot] >= 0 && sub_0000000140774F60(pPool->Get(pSlots[nSlot]), *pKey))
            {
                if (nSlot != (unsigned int)g_0000000141C48F60)
                    return &pSlots[nSlot];
                break;
            }
        }
''','''        unsigned int nProbe = 0;
        while (true)
        {
            int nValue = pSlots[nSlot];
            if (nValue < 0)
            {
                if (nValue != nDeleted)
                    break;
            }
            else if (sub_0000000140774F60(pPool->Get(nValue), *pKey))
            {
                if (nSlot != (unsigned int)g_0000000141C48F60)
                    return &pSlots[nSlot];
                break;
            }
            nSlot = (nSlot + ++nProbe) & @M@;
        }
''','''        unsigned int nProbe = 0;
        while (true)
        {
            int nValue = pSlots[nSlot];
            if (nValue >= 0)
            {
                if (sub_0000000140774F60(pPool->Get(nValue), *pKey))
                    return nSlot != (unsigned int)g_0000000141C48F60 ? &pSlots[nSlot] : &g_0000000141C49090;
            }
            else if (nValue != nDeleted)
                return &g_0000000141C49090;
            ++nProbe;
            nSlot += nProbe;
            nSlot &= @M@;
        }
''','''        unsigned int nProbe = 0;
        do
        {
            int nValue = pSlots[nSlot];
            if (nValue < 0)
            {
                if (nValue != nDeleted)
                    break;
            }
            else if (sub_0000000140774F60(pPool->Get(nValue), *pKey))
            {
                if (nSlot != (unsigned int)g_0000000141C48F60)
                    return &pSlots[nSlot];
                break;
            }
            ++nProbe;
            nSlot = (nSlot + nProbe) & @M@;
        } while (true);
''','''        unsigned int nProbe = 0;
        while (true)
        {
            int* pSlot = &pSlots[nSlot];
            if (*pSlot < 0)
            {
                if (*pSlot != nDeleted)
                    break;
            }
            else if (sub_0000000140774F60(pPool->Get(*pSlot), *pKey))
            {
                if (nSlot != (unsigned int)g_0000000141C48F60)
                    return pSlot;
                break;
            }
            nSlot = (nSlot + ++nProbe) & @M@;
        }
''','''        unsigned int nProbe = 0;
        while (true)
        {
            unsigned long long nOffset = (unsigned long long)nSlot * 4;
            int nValue = *(int*)((char*)pSlots + nOffset);
            if (nValue < 0)
            {
                if (nValue != nDeleted)
                    break;
            }
            else if (sub_0000000140774F60(pPool->Get(nValue), *pKey))
            {
                if (nSlot != (unsigned int)g_0000000141C48F60)
                    return (int*)((char*)pSlots + nOffset);
                break;
            }
            nSlot = (nSlot + ++nProbe) & @M@;
        }
''']
    CAP=['    int nCapacity = pTable->nCapacity;\n    if (nCapacity)\n    {\n','    if (pTable->nCapacity)\n    {\n        const int nCapacity = pTable->nCapacity;\n','    unsigned int nCapacity = pTable->nCapacity;\n    if (nCapacity != 0)\n    {\n','    if (pTable->nCapacity != 0)\n    {\n']
    for (ci,c),(ii,i),(li,l),g in itertools.product(enumerate(CAP),enumerate(INIT),enumerate(LOOP),(0,1)):
        b=c+i+LOC+l+'    }\n    return &g_0000000141C49090;\n}\n'
        b=b.replace('@M@','(nCapacity - 1)' if ii==1 else 'nMask')
        if ci==3: b=b.replace('nCapacity - 1','pTable->nCapacity - 1')
        if g: b=b.replace(LOC,'').replace('pSlots','pTable->pSlots').replace('pTable->pTable->','pTable->').replace('pPool->','g_0000000141CF8E20->').replace('nDeleted','g_0000000141C49094')
        yield '%d%d%d%d'%(ci,ii,li,g),H+b
