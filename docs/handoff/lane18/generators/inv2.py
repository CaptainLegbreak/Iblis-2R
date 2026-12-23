from inv import *
va='14121B6C0'
h='        aHasBits[0] = 0;\n        nCachedSize = 0;\n'
w(va,'a0',mk(va,'1417D2378','1411BE820','''    void* p18;                              // 0x18
    const void* pText20;                    // 0x20
    const void* pText28;                    // 0x28
    const void* pText30;                    // 0x30
    int n38;                                // 0x38
''',h+'        p18 = nullptr;\n'+''.join(f'        pText{x} = g_0000000141DEAF58;\n' for x in ('20','28','30'))+'        n38 = 0;\n'))
w(va,'a1',mk(va,'1417D2378','1411BE820','''    void* p18;                              // 0x18
    const void* pText20;                    // 0x20
    const void* pText28;                    // 0x28
    const void* pText30;                    // 0x30
    int n38;                                // 0x38
''',h+''.join(f'        pText{x} = g_0000000141DEAF58;\n' for x in ('20','28','30'))+'        p18 = nullptr;\n        n38 = 0;\n'))
va='141284B40'
F='''    const void* pText18;                    // 0x18
    const void* pText20;                    // 0x20
    const void* pText28;                    // 0x28
'''
for n,kd in enumerate(('ByValue(pRequest->nKind)','pRequest->nKind')):
  for m,cx in enumerate(('','// iblis: std:c++17\n')):
    s=mk(va,'1417EE230','14128C6D0',F,h+''.join(f'        pText{x} = g_0000000141DEAF58;\n' for x in ('18','20','28')),kd)
    s=rep(s,'// iblis: std:c++17\n',cx)
    s=rep(s,'virtual void Invoke(Reply_141284B40* pReply);','virtual void Invoke(void* pContext, Reply_141284B40* pReply);')
    i=s.index('    if (g_0000000141EBC5B8.pSink->Request('); j=s.index('))\n',i)
    s=s[:i]+s[i:j].replace('if (','')+');\n    tCallback.Get()->Invoke(pRequest->pOwner->pContext, &tReply);\n}\n'
    s=rep(s,'''    char _unk0x04[4];
    char _unk0x08[0x10];
''','''    char _unk0x04[4];
    RequestOwner_141284B40* pOwner;         // 0x08
    char _unk0x10[8];
''')
    s=rep(s,'struct Request_141284B40\n','''struct RequestOwner_141284B40
{
    char _unk0x00[0x70];
    void* pContext;                         // 0x70
};

struct Request_141284B40
''')
    w(va,f'a{n}{m}',s)
va='141284B40'
s=open(f'{W}{va}/a00.cpp').read()
C='    tCallback.Get()->Invoke(pRequest->pOwner->pContext, &tReply);\n'
w(va,'b0',rep(s,C,'    void* pContext = pRequest->pOwner->pContext;\n    tCallback.Get()->Invoke(pContext, &tReply);\n'))
w(va,'b1',rep(s,C,'    tCallback(pRequest->pOwner->pContext, &tReply);\n').replace(f'    ICallable_{va}* Get()',f'    void operator()(void* pContext, Reply_{va}* pReply) {{ Get()->Invoke(pContext, pReply); }}\n    ICallable_{va}* Get()',1))
va='1412849F0'
F='''    struct Texts
    {
        void* p0;
        void* p1;
        int n2;
    };
    void* pList;                            // 0x20
'''
