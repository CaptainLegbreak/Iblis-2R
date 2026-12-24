from inv import *
va='141196E80'
h='        aHasBits[0] = 0;\n        nCachedSize = 0;\n'
w(va,'a0',mk(va,'1416E4830','14113A160','''    void* p18;                              // 0x18
    const void* pText20;                    // 0x20
    const void* pText28;                    // 0x28
    const void* pText30;                    // 0x30
    int n38;                                // 0x38
''',h+'        p18 = nullptr;\n'+''.join(f'        pText{x} = g_0000000141CFBD30;\n' for x in ('20','28','30'))+'        n38 = 0;\n'))
w(va,'a1',mk(va,'1416E4830','14113A160','''    void* p18;                              // 0x18
    const void* pText20;                    // 0x20
    const void* pText28;                    // 0x28
    const void* pText30;                    // 0x30
    int n38;                                // 0x38
''',h+''.join(f'        pText{x} = g_0000000141CFBD30;\n' for x in ('20','28','30'))+'        p18 = nullptr;\n        n38 = 0;\n'))
va='1411FFFF0'
F='''    const void* pText18;                    // 0x18
    const void* pText20;                    // 0x20
    const void* pText28;                    // 0x28
'''
for n,kd in enumerate(('ByValue(pRequest->nKind)','pRequest->nKind')):
  for m,cx in enumerate(('','// iblis: std:c++17\n')):
    s=mk(va,'141700C00','141207B80',F,h+''.join(f'        pText{x} = g_0000000141CFBD30;\n' for x in ('18','20','28')),kd)
    s=rep(s,'// iblis: std:c++17\n',cx)
    s=rep(s,'virtual void Invoke(Reply_1411FFFF0* pReply);','virtual void Invoke(void* pContext, Reply_1411FFFF0* pReply);')
    i=s.index('    if (g_0000000141DCD1E8.pSink->Request('); j=s.index('))\n',i)
    s=s[:i]+s[i:j].replace('if (','')+');\n    tCallback.Get()->Invoke(pRequest->pOwner->pContext, &tReply);\n}\n'
    s=rep(s,'''    char _unk0x04[4];
    char _unk0x08[0x10];
''','''    char _unk0x04[4];
    RequestOwner_1411FFFF0* pOwner;         // 0x08
    char _unk0x10[8];
''')
    s=rep(s,'struct Request_1411FFFF0\n','''struct RequestOwner_1411FFFF0
{
    char _unk0x00[0x70];
    void* pContext;                         // 0x70
};

struct Request_1411FFFF0
''')
    w(va,f'a{n}{m}',s)
va='1411FFFF0'
s=open(f'{W}{va}/a00.cpp').read()
C='    tCallback.Get()->Invoke(pRequest->pOwner->pContext, &tReply);\n'
w(va,'b0',rep(s,C,'    void* pContext = pRequest->pOwner->pContext;\n    tCallback.Get()->Invoke(pContext, &tReply);\n'))
w(va,'b1',rep(s,C,'    tCallback(pRequest->pOwner->pContext, &tReply);\n').replace(f'    ICallable_{va}* Get()',f'    void operator()(void* pContext, Reply_{va}* pReply) {{ Get()->Invoke(pContext, pReply); }}\n    ICallable_{va}* Get()',1))
va='1411FFEA0'
F='''    struct Texts
    {
        void* p0;
        void* p1;
        int n2;
    };
    void* pList;                            // 0x20
'''
