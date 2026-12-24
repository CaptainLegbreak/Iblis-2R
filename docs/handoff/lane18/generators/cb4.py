import sys
src=open('/home/claude/gen/cb3.py').read().split("if __name__")[0]
exec(src)
from atom import W
v='14109ABB0'; R=gens(v)
s=open(W+'14109EF60/c3.cpp').read().replace('14109EF60',v)
i=s.index('void sub_000000014109F9A0()'); s=s[:i]
s=s.replace(re.search(r'Registers the methods of (\S+) on',s)[1],'bgs.protocol.notification.v2.client.NotificationService and NotificationListener')
s=re.sub(r'extern const char g_00000001417\w+\[\d+\];.*\n',''.join(f'extern const char g_0000000{r[0]}[{len(r[1])+1}];   // 0x0000000{r[0]}\n' for r in R),s)
s=s.replace('00000001416A0E80','000000014162FAC8')
a,b=s[:s.index('template <int nMessage>\nstruct Impl_')],s[s.index('template <int nMessage>\nstruct Impl_'):]
for o,n in (('0000000140BB4FA0','00000001400C5D10'),('00000001410F5400','00000001400C5CC0')): b=b.replace(o,n)
b=b.replace('One class for each message, with equal virtual tables','')
s=a+b
s+=f'''struct Notice_14109B030;
struct Owner_14109B030
{{
    void sub_000000014109B030(void* pUnused, const Notice_14109B030& tNotice);   // 0x000000014109B030
}};
struct Function_1411C6FB0;
void sub_00000001411C6FB0(int nChannel, const Function_1411C6FB0& tCallback);   // 0x00000001411C6FB0

'''+regfn(v,1,R[0])+regfn(v,2,R[1])+f'''struct Owner_{v}
{{
    void sub_0000000{v}(unsigned int nChannel);
}};

// 0x0000000{v}
void Owner_{v}::sub_0000000{v}(unsigned int nChannel)
{{
    Register1_{v}(nChannel);
    Register2_{v}(nChannel);
    sub_00000001411C6FB0(nChannel, (const Function_1411C6FB0&)(const Function_{v}&)Function_{v}((Impl_{v}<1>*)nullptr, &Owner_14109B030::sub_000000014109B030, (Owner_14109B030*)this));
}}
'''
s=s.replace('void (*pfnHandler)()','Handler_%s pfnHandler'%v).replace('void (*pfn)()','Handler_%s pfn'%v).replace('Owner_%s* p'%v,'Owner_14109B030* p')
k=s.index('struct Owner_%s;'%v); s=s[:k]+f'struct Notice_14109B030;\nstruct Owner_14109B030;\ntypedef void (*Handler_{v})();\n'+s[k:].replace('struct Owner_%s;\n'%v,'',1)
s=s.replace('&Owner_14109B030::sub_000000014109B030,','&sub_000000014109B030,')
s=s.replace('''struct Notice_14109B030;
struct Owner_14109B030
{
    void sub_000000014109B030(void* pUnused, const Notice_14109B030& tNotice);   // 0x000000014109B030
};
''','''void sub_000000014109B030();   // 0x000000014109B030
// iblis: differs a member function of Owner_14109B030 there; only its address is taken here
''')
svc.w(v,'a0',s)
