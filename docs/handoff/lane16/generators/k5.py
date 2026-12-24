import itertools,sys; sys.path.insert(0,'/root/s/tx'); import k4
def gen():
    d=dict(k4.gen())
    W='    __forceinline unsigned int Word(unsigned int n) const { return n < Count() ? Words()[n] : 0; }\n'
    P='''    __forceinline const unsigned int* Words() const
    {
        return (int)nCount < 0 ? pFar : (const unsigned int*)(((unsigned long long)&aNear[0] + 3) & ~3ull);
    }
'''
    Ws=[W,W.replace('return n < Count() ? Words()[n] : 0;','return n >= Count() ? 0 : Words()[n];'),W.replace('return n < Count() ? Words()[n] : 0;','if (n >= Count()) return 0; return Words()[n];'),W.replace('return n < Count() ? Words()[n] : 0;','return Count() > n ? Words()[n] : 0;'),W.replace('return n < Count() ? Words()[n] : 0;','if (Count() > n) return Words()[n]; return 0;'),
        W.replace('unsigned int Word(','unsigned long long Word(').replace('return n < Count() ? Words()[n] : 0;','return n >= Count() ? 0 : Words()[n];')]
    I='nPriority = sub_000000014078D0A0((void*)g_0000000141D3AFD0[pWorker->nThread].b);'
    Is=[I,'{\n            const Slot_14078D650* pSlots = g_0000000141D3AFD0;\n            nPriority = sub_000000014078D0A0((void*)pSlots[pWorker->nThread].b);\n        }','nPriority = sub_000000014078D0A0(Thread_14078E9D0(pWorker->nThread));','{\n            const unsigned int nThread = pWorker->nThread;\n            const Slot_14078D650& tSlot = g_0000000141D3AFD0[nThread];\n            nPriority = sub_000000014078D0A0((void*)tSlot.b);\n        }']
    TH='__forceinline void* Thread_14078E9D0(unsigned int n) { return (void*)g_0000000141D3AFD0[n].b; }\n'
    for k in('00100','01100','02100'):
        s=d[k]; assert W in s and I in s and P in s
        for (wi,w),(ii,i) in itertools.product(enumerate(Ws),enumerate(Is)):
            yield k+'%d%d'%(wi,ii),s.replace(W,w).replace(I,i).replace('// The processors a thread',TH+'// The processors a thread')
