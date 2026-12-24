import re
from atom import w,W
B0=open(W+'14106CB90/e0.cpp').read(); V0='14106CB90'
def build(v,title,pre,subs,vts,owner,body):
    """subs: list of (fn proto text, fn expr, service, method, handler vtable, impl index); vts: [(vtable,[5 slots])]"""
    s=B0.replace(V0,v)
    i=s.index('struct UIntHashNode'); j=s.index('struct Target_1410743A0;')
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
    s=s[:s.index('extern const char g_00000001416F3520')]
    s+=''.join(f'extern const char g_0000000{x[4]}[];   // 0x0000000{x[4]}\n' for x in dict((q[4],q) for q in subs).values())+pre+'\n'+owner+'\n'
    calls=''.join(f'    Subscribe_{v}<0x{x[2]:08X}, {x[3]}>(nChannel, g_0000000{x[4]}, Function_{v}((Impl{x[5]}_{v}*)nullptr, {x[1]}, this));\n' for x in subs)
    return s+f'// 0x0000000{v}\nvoid Owner_{v}::sub_0000000{v}(unsigned int nChannel)\n{{\n{body}{calls}}}\n'
A=('14162FAC8',['14005F160','1400C5D10','1400C5CF0','1404D5C50','1404D5C50']); B=('14162FAC8',['14005F160','1400C5D10','1400C5CF0','1400C5CC0','1400C5CC0'])
OW=lambda v:f'struct Owner_{v}\n{{\n    void sub_0000000{v}(unsigned int nChannel);\n}};\n'
if __name__=='__main__':
    v='141067620'
    pre='''void sub_00000001412282F0(unsigned int nChannel);   // 0x00000001412282F0
void sub_0000000141228880(unsigned int nChannel);   // 0x0000000141228880
void sub_0000000141067F10();   // 0x0000000141067F10
struct Reply_1410680F0;
struct Session_1410680F0
{
    void OnReply(const Reply_1410680F0& tReply);   // 0x00000001410680F0
};
'''
    s=build(v,'Registers the session service and its listener on the channel, then the callbacks for two of its messages.',pre,
      [('','&sub_0000000141067F10',0x7FE36B32,1,'1416F25B8',1),('','*(void (**)())&pfnReply',0x7FE36B32,2,'1416F25C8',1)],[A],OW(v),'    void (Session_1410680F0::*pfnReply)(const Reply_1410680F0&) = &Session_1410680F0::OnReply;\n    sub_00000001412282F0(nChannel);\n    sub_0000000141228880(nChannel);\n')
    w(v,'a0',s)
if __name__=='__main__':
    s=build(v,'Registers the session service and its listener on the channel, then the callbacks for two of its messages.',pre,
      [('','&sub_0000000141067F10',0x7FE36B32,1,'1416F25B8',1),('','*(void (**)())&pfnReply',0x7FE36B32,2,'1416F25C8',2)],[A,A],OW(v),'    void (Session_1410680F0::*pfnReply)(const Reply_1410680F0&) = &Session_1410680F0::OnReply;\n    sub_00000001412282F0(nChannel);\n    sub_0000000141228880(nChannel);\n')
    w(v,'a0',s)
    v='14109C050'
    pre='''void sub_0000000141232B00(unsigned int nChannel);   // 0x0000000141232B00
void sub_00000001412326F0(unsigned int nChannel);   // 0x00000001412326F0
struct Context_14109D970;
struct Input_14109D970;
void sub_000000014109D970(Context_14109D970* pThis, Input_14109D970* pMsg);   // 0x000000014109D970
struct Context_14109DA70;
struct Input_14109DA70;
void sub_000000014109DA70(Context_14109DA70* pThis, Input_14109DA70* pMsg);   // 0x000000014109DA70
void sub_000000014109DB70(char* pThis, void* p2, void* p3, void* p4);   // 0x000000014109DB70
void sub_000000014109DB80(char* pThis, void* p2, void* p3, void* p4);   // 0x000000014109DB80
struct Update_14109DB90;
struct Owner_14109DB90
{
    void Apply(const Update_14109DB90& tUpdate);   // 0x000000014109DB90
};
struct Account_14106AF20
{
    char aUnknown0[8];
    int nChannelId;                         // 0x08
};
struct Session_14106AF20
{
    char aUnknown000[0x148];
    Account_14106AF20* pAccount;            // 0x148
};
struct Context_14106AF20
{
    char aUnknown00[0xB8];
    Session_14106AF20* pSession;            // 0xB8
};
'''
    ow=f'''struct Owner_{v}
{{
    void* pUnknown0;                        // 0x00
    Context_14106AF20* pContext;            // 0x08

    int GetChannelId() const {{ return pContext->pSession->pAccount->nChannelId; }}
    void sub_0000000{v}(unsigned int nChannel);
}};
'''
    F='(void (*)())&sub_00000001'
    s=build(v,'Registers the whisper service and its listener on the channel, then the callbacks for five of its messages.',pre,
      [('',F+'411220A0',0x3FE5849E,1,'1416F9618',1),('',F+'411221A0',0x3FE5849E,2,'1416F9628',2),('',F+'411222A0',0x3FE5849E,3,'1416F9648',3),('',F+'411222B0',0x3FE5849E,4,'1416F9638',4),('','*(void (**)())&pfnApply',0x3FE5849E,5,'1416F9658',5)],[A,B,A,A,A],ow,
      '    void (Owner_14109DB90::*pfnApply)(const Update_14109DB90&) = &Owner_14109DB90::Apply;\n    sub_0000000141232B00(GetChannelId());\n    sub_00000001412326F0(GetChannelId());\n')
    w(v,'a0',s)
