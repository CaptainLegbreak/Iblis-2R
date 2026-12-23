import itertools,sys; sys.path.insert(0,'/root/s/tx'); import f6
B=dict(f6.gen())
def gen():
    for k,c,z,r in itertools.product(('sbaa','sbab','qbab','saab'),(0,1,2,3),(0,1,2),(0,1,2)):
        s=B[k].replace('__forceinline Slot_140F6CD50() : nKind(0x25) { tName.nId = 0; }','__forceinline Slot_140F6CD50()\n    {\n        tName.nId = 0;\n        nKind = 0x25;\n    }')
        s=s.replace('if (n >= pInputs->tSlots.nSize)',['if (n >= pInputs->tSlots.nSize)','if (pInputs->tSlots.nSize <= n)','if (!(pInputs->tSlots.nSize > n))','if (n + 1 > pInputs->tSlots.nSize)'][c])
        if z==1: s=s.replace('        const unsigned int nOld = nSize;\n        if (n > nOld)','        unsigned int nOld = nSize;\n        if (nOld < n)')
        if z==2: s=s.replace('            if (!Ensure(n))\n                return false;\n            Slot','            if (!Ensure(n))\n                return false;\n            const int nMissing = (int)(nOld - n);\n            Slot').replace('i = (int)(nOld - n)','i = nMissing')
        if r==1: s=s.replace('    if (nIndex >= 100)\n    {\n','    if (nIndex >= 100)\n    {\n        Slots_140F6CD50& tSlots = pInputs->tSlots;\n').replace('pInputs->tSlots.','tSlots.')
        if r==2: s=s.replace('        ((Slot_140F6CD50*)pInputs->tSlots.pData)[n].nKind = pInput->nKind;\n','        Slot_140F6CD50& tSlot = ((Slot_140F6CD50*)pInputs->tSlots.pData)[n];\n        tSlot.nKind = pInput->nKind;\n')
        yield k+str(c)+str(z)+str(r),s
