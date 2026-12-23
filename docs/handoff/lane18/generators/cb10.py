import re
from atom import w,W
B0=open(W+'1410F0E70/e0.cpp').read(); V0='1410F0E70'
def build(v,title,pre,subs,vts,owner,body):
    """subs: list of (fn proto text, fn expr, service, method, handler vtable, impl index); vts: [(vtable,[5 slots])]"""
    s=B0.replace(V0,v)
    i=s.index('struct UIntHashNode'); j=s.index('struct Target_1410F8740;')
    s='// iblis: std:c++17\n// '+title+'\n'+s[s.index('typedef unsigned long long size_t;'):i]+s[j:]
    s=re.sub(r'    virtual void AddListener.*\n    virtual void AddService.*\n','    virtual void Slot0();\n    virtual void Slot1();\n',s)
    s=re.sub(r'extern const char g_00000001417F\w+\[\d+\];.*\n','',s)
    i=s.index('// The held callable of one message.'); j=s.index('// blz::function')
    im=''
    for n,(vt,m) in enumerate(vts,1):
        im+=f'''// A held callable.   0x0000000{vt}
struct Impl{n}_{v} : Holder_{v}
{{
    Impl{n}_{v}(Bound_{v}&& t) : Holder_{v}(static_cast<Bound_{v}&&>(t)) {{}}
    virtual void Destroy(int nFlags);   // 0x0000000{m[0]}
    virtual void Invoke();   // 0x0000000{m[1]}
    virtual void GetInfo(void* pInfo) const;   // 0x0000000{m[2]}
    virtual void MoveTo(void* pWhere);   // 0x0000000{m[3]}
    virtual void CopyTo(void* pWhere) const;   // 0x0000000{m[4]}
}};

'''
    s=s[:i]+im+s[j:]
    i=s.index(f'    Function_{v}(Impl_{v}*'); j=s.index('    __forceinline ~Function_')
    s=s[:i]+f'''    template <class Impl>
    Function_{v}(Impl*, void (*pfnHandler)(), Owner_{v}* pOwner)
    {{
        ::new (this) Impl(Bound_{v}(pfnHandler, pOwner));
    }}
'''+s[j:]
    s=s[:s.index('extern const char g_00000001417E0B58')]
    s+=''.join(f'extern const char g_0000000{x[4]}[];   // 0x0000000{x[4]}\n' for x in dict((q[4],q) for q in subs).values())+pre+'\n'+owner+'\n'
    calls=''.join(f'    Subscribe_{v}<0x{x[2]:08X}, {x[3]}>(nChannel, g_0000000{x[4]}, Function_{v}((Impl{x[5]}_{v}*)nullptr, {x[1]}, this));\n' for x in subs)
    return s+f'// 0x0000000{v}\nvoid Owner_{v}::sub_0000000{v}(unsigned int nChannel)\n{{\n{body}{calls}}}\n'
A=('1417363A0',['14005F380','1400DD520','1400DD500','1404D5C50','1404D5C50']); B=('14171B3A8',['14005F380','1400DD520','1400DD500','1400DD4D0','1400DD4D0'])
OW=lambda v:f'struct Owner_{v}\n{{\n    void sub_0000000{v}(unsigned int nChannel);\n}};\n'
if __name__=='__main__':
    v='1410EB8F0'
    pre='''void sub_00000001412ACE40(unsigned int nChannel);   // 0x00000001412ACE40
void sub_00000001412AD3D0(unsigned int nChannel);   // 0x00000001412AD3D0
void sub_00000001410EC1E0();   // 0x00000001410EC1E0
struct Reply_1410EC3D0;
struct Session_1410EC3D0
{
    void OnReply(const Reply_1410EC3D0& tReply);   // 0x00000001410EC3D0
};
'''
    s=build(v,'Registers the session service and its listener on the channel, then the callbacks for two of its messages.',pre,
      [('','&sub_00000001410EC1E0',0x7FE36B32,1,'1417DFBC0',1),('','*(void (**)())&pfnReply',0x7FE36B32,2,'1417DFBD0',1)],[A],OW(v),'    void (Session_1410EC3D0::*pfnReply)(const Reply_1410EC3D0&) = &Session_1410EC3D0::OnReply;\n    sub_00000001412ACE40(nChannel);\n    sub_00000001412AD3D0(nChannel);\n')
    w(v,'a0',s)
if __name__=='__main__':
    s=build(v,'Registers the session service and its listener on the channel, then the callbacks for two of its messages.',pre,
      [('','&sub_00000001410EC1E0',0x7FE36B32,1,'1417DFBC0',1),('','*(void (**)())&pfnReply',0x7FE36B32,2,'1417DFBD0',2)],[A,A],OW(v),'    void (Session_1410EC3D0::*pfnReply)(const Reply_1410EC3D0&) = &Session_1410EC3D0::OnReply;\n    sub_00000001412ACE40(nChannel);\n    sub_00000001412AD3D0(nChannel);\n')
    w(v,'a0',s)
    v='141120780'
    pre='''void sub_00000001412B7650(unsigned int nChannel);   // 0x00000001412B7650
void sub_00000001412B7240(unsigned int nChannel);   // 0x00000001412B7240
struct Context_1411220A0;
struct Input_1411220A0;
void sub_00000001411220A0(Context_1411220A0* pThis, Input_1411220A0* pMsg);   // 0x00000001411220A0
struct Context_1411221A0;
struct Input_1411221A0;
void sub_00000001411221A0(Context_1411221A0* pThis, Input_1411221A0* pMsg);   // 0x00000001411221A0
void sub_00000001411222A0(char* pThis, void* p2, void* p3, void* p4);   // 0x00000001411222A0
void sub_00000001411222B0(char* pThis, void* p2, void* p3, void* p4);   // 0x00000001411222B0
struct Update_1411222C0;
struct Owner_1411222C0
{
    void Apply(const Update_1411222C0& tUpdate);   // 0x00000001411222C0
};
struct Account_1410EF200
{
    char aUnknown0[8];
    int nChannelId;                         // 0x08
};
struct Session_1410EF200
{
    char aUnknown000[0x148];
    Account_1410EF200* pAccount;            // 0x148
};
struct Context_1410EF200
{
    char aUnknown00[0xB8];
    Session_1410EF200* pSession;            // 0xB8
};
'''
    ow=f'''struct Owner_{v}
{{
    void* pUnknown0;                        // 0x00
    Context_1410EF200* pContext;            // 0x08

    int GetChannelId() const {{ return pContext->pSession->pAccount->nChannelId; }}
    void sub_0000000{v}(unsigned int nChannel);
}};
'''
    F='(void (*)())&sub_00000001'
    s=build(v,'Registers the whisper service and its listener on the channel, then the callbacks for five of its messages.',pre,
      [('',F+'411220A0',0x3FE5849E,1,'1417E6C58',1),('',F+'411221A0',0x3FE5849E,2,'1417E6C98',2),('',F+'411222A0',0x3FE5849E,3,'1417E6C68',3),('',F+'411222B0',0x3FE5849E,4,'1417E6C88',4),('','*(void (**)())&pfnApply',0x3FE5849E,5,'1417E6C78',5)],[A,B,A,A,A],ow,
      '    void (Owner_1411222C0::*pfnApply)(const Update_1411222C0&) = &Owner_1411222C0::Apply;\n    sub_00000001412B7650(GetChannelId());\n    sub_00000001412B7240(GetChannelId());\n')
    w(v,'a0',s)
