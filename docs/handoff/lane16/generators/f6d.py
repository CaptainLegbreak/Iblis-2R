import itertools
S=open('/root/s/tx/f6c.cpp').read()
R='''    __forceinline bool Resize(unsigned int n)
    {
        const unsigned int nOld = nSize;
        if (n > nOld)
        {
            if (!Ensure(n))
                return false;
            Slot_140F6CD50* pEnd = (Slot_140F6CD50*)pData + n;
            for (long long i = (int)(nOld - n); i < 0; ++i)
                new (pEnd + i) Slot_140F6CD50;
        }
        nSize = n;
        return true;
    }
'''
assert R in S
RR={'0':R,'1':R.replace('const unsigned int nOld','const int nOld').replace('n > nOld','n > (unsigned int)nOld').replace('(int)(nOld - n)','nOld - (int)n'),
'2':R.replace('            Slot_140F6CD50* pEnd','            const int nLeft = (int)(nOld - n);\n            Slot_140F6CD50* pEnd').replace('i = (int)(nOld - n)','i = nLeft'),
'3':R.replace('i = (int)(nOld - n); i < 0; ++i','i = (int)(nOld - n); i; ++i').replace('            for (long','            if ((int)(nOld - n) < 0)\n                for (long') ,
'4':R.replace('pEnd + i','pEnd + (int)i').replace('long long i','int i'),
'5':R.replace('const unsigned int nOld = nSize;\n        if (n > nOld)','unsigned int nOld;\n        if (n > (nOld = nSize))')}
CK='        if (pInputs->tSlots.nSize <= n)\n        {\n            if (!pInputs->tSlots.Resize(n + 1))\n                return false;\n        }\n'
assert CK in S
CC={'0':CK,'1':'        if (!pInputs->tSlots.Need(n + 1))\n            return false;\n','2':'        if (!pInputs->Need(n))\n            return false;\n','3':'        if (pInputs->tSlots.nSize <= n && !pInputs->tSlots.Resize(n + 1))\n            return false;\n'}
N1='    __forceinline bool Need(unsigned int n)\n    {\n        if (nSize < n)\n            return Resize(n);\n        return true;\n    }\n'
I='    Slots_140F6CD50 tSlots;                 // 0x20\n'
def gen():
    for r,c,a,e,k in itertools.product(RR,CC,(0,1,2),(0,1,2),(0,1)):
        s=S.replace(R,RR[r]+N1).replace(CK,CC[c]).replace(I,I+'    __forceinline bool Need(unsigned int n)\n    {\n        if (tSlots.nSize <= n)\n            return tSlots.Resize(n + 1);\n        return true;\n    }\n')
        if a==1: s=s.replace('const Input_140F6CD50* pInput, Inputs_140F6CD50* pInputs)','const Input_140F6CD50& tInput, Inputs_140F6CD50& tInputs)').replace('pInput->','tInput.').replace('pInputs->','tInputs.')
        if a==2: s=s.replace('        const unsigned int n = nIndex - 100;\n','        const int n = nIndex - 100;\n').replace('nSize <= n','nSize <= (unsigned int)n')
        if e==1: s=s.replace('''        if (!nCapacity)
            return sub_00000001407E61B0(this, n);
        if (n > nCapacity)''','''        const unsigned int nOldCapacity = nCapacity;
        if (!nOldCapacity)
            return sub_00000001407E61B0(this, n);
        if (n > nOldCapacity)''')
        if e==2: s=s.replace('''        if (n > nCapacity)
        {
            unsigned int nGrow;
            if (!n)
                nGrow = 8;
            else
            {
                nGrow = n + 8 + (n >> 1);
                if (nGrow < n)
                    return false;
            }
            if (!sub_00000001407E61B0(this, nGrow))
                return false;
        }
        return true;''','''        if (n <= nCapacity)
            return true;
        unsigned int nGrow = 8;
        if (n)
        {
            nGrow = n + 8 + (n >> 1);
            if (nGrow < n)
                return false;
        }
        return sub_00000001407E61B0(this, nGrow);''')
        if k: s=s.replace('        const int nLength = pInput->tName.Length();\n        const char* pText = pInput->tName.Data();\n','        const Text_140F6CD50& tName = pInput->tName;\n        const int nLength = tName.Length();\n        const char* pText = tName.Data();\n')
        yield r+c+str(a)+str(e)+str(k),s
