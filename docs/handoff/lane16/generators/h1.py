import itertools,sys; sys.path.insert(0,'/root/s/tx'); from has import H
S=open('/root/s/tx/orig_140EB8D90.cpp').read()
S=S.replace('extern "C" void _ReadWriteBarrier();\n#pragma intrinsic(_ReadWriteBarrier)\n','').replace('extern "C" long _InterlockedDecrement(long volatile* pAddend);\n#pragma intrinsic(_InterlockedDecrement)\n','')
a=S.index("// A shared string's body"); b=S.index('struct Name_140EB8D90')
S=S[:a]+'''// A shared text, after its count and length.
struct Text_140EB8D90 : Shared_00000001405A5060
{
    int nLength;                            // 0x10: the top bit says that the characters are elsewhere
    char aPad14[0xC];
    char aText[8];                          // 0x20: the characters, or the address of them
};
'''+H('140EB8D90','Text_140EB8D90',tx='p->aText')+S[b:]
S=S.replace('    const char* Get() const { return pShared ? ((Text_140EB8D90*)pShared)->Get() : 0; }\n    bool IsEmpty() const { const char* pText = Get(); return !pText || !*pText; }\n','    bool HasText() const { return HasText_140EB8D90((const Text_140EB8D90*)pShared); }\n')
i=S.index('        Name_140EB8D90 tName;\n'); T=S[i:]; S0=S[:i]
B=['''        Map_140EB8D90::Iterator it = pThis->tEntries.Begin();
        Name_140EB8D90 tName;
        for (; !it.AtEnd(); it.Next())
        {
            if (tResource.pShared == it.pNode->pResource)
            {
                sub_00000001405AD780(&tName, it.pNode->pName);
                --it.pNode->nUses;
                if (tName.HasText() && it.pNode->nUses == 0)
                    sub_0000000140EB97F0(&pThis->tEntries, &tName);
                break;
            }
        }
    }
}
''','''        Map_140EB8D90::Iterator it = pThis->tEntries.Begin();
        Name_140EB8D90 tName;
        for (; !it.AtEnd(); it.Next())
        {
            Node_140EB8D90* pNode = it.pNode;
            if (tResource.pShared == pNode->pResource)
            {
                sub_00000001405AD780(&tName, pNode->pName);
                pNode->nUses--;
                if (tName.HasText() && !pNode->nUses)
                    sub_0000000140EB97F0(&pThis->tEntries, &tName);
                break;
            }
        }
    }
}
''','''        Map_140EB8D90::Iterator it = pThis->tEntries.Begin();
        Name_140EB8D90 tName;
        while (!it.AtEnd())
        {
            if (tResource.pShared == it.pNode->pResource)
            {
                sub_00000001405AD780(&tName, it.pNode->pName);
                --it.pNode->nUses;
                if (tName.HasText())
                {
                    if (it.pNode->nUses == 0)
                        sub_0000000140EB97F0(&pThis->tEntries, &tName);
                }
                break;
            }
            it.Next();
        }
    }
}
''']
AT='        bool AtEnd() const { return nBucket == nBuckets && !pNode; }\n'
CT='            pNode = nBucket != nBuckets ? ppBuckets[nBucket] : 0;\n'
assert AT in S0 and CT in S0
def gen():
    for (bi,b),(ai,a),(ci,c),t in itertools.product(enumerate(B),enumerate((AT,AT.replace('nBucket == nBuckets && !pNode','!pNode && nBucket == nBuckets'),AT.replace('return nBucket == nBuckets && !pNode;','if (nBucket != nBuckets) return false; return !pNode;'))),enumerate((CT,CT.replace('nBucket != nBuckets ? ppBuckets[nBucket] : 0','nBucket == nBuckets ? 0 : ppBuckets[nBucket]'),'            pNode = 0;\n            if (nBucket != nBuckets)\n                pNode = ppBuckets[nBucket];\n')),(0,1)):
        s=S0.replace(AT,a).replace(CT,c)+b
        if t: s=s.replace('Iterator it = pThis->tEntries.Begin();','Iterator it(pThis->tEntries.ppBuckets, pThis->tEntries.nBuckets, pThis->tEntries.nFirst);')
        yield '%d%d%d%d'%(bi,ai,ci,t),s
