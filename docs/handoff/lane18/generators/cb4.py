import sys
src=open('/home/claude/gen/cb3.py').read().split("if __name__")[0]
exec(src)
from atom import W
v='14111F2E0'; R=gens(v)
s=open(W+'141123690/c3.cpp').read().replace('141123690',v)
i=s.index('void sub_00000001411240D0()'); s=s[:i]
s=s.replace(re.search(r'Registers the methods of (\S+) on',s)[1],'bgs.protocol.notification.v2.client.NotificationService and NotificationListener')
s=re.sub(r'extern const char g_00000001417\w+\[\d+\];.*\n',''.join(f'extern const char g_0000000{r[0]}[{len(r[1])+1}];   // 0x0000000{r[0]}\n' for r in R),s)
s=s.replace('00000001417BD8A0','000000014171B3A8')
a,b=s[:s.index('template <int nMessage>\nstruct Impl_')],s[s.index('template <int nMessage>\nstruct Impl_'):]
for o,n in (('0000000140C2FF00','00000001400DD520'),('00000001410F5400','00000001400DD4D0')): b=b.replace(o,n)
b=b.replace('One class for each message, with equal virtual tables','')
s=a+b
s+=f'''struct Notice_14111F760;
struct Owner_14111F760
{{
    void sub_000000014111F760(void* pUnused, const Notice_14111F760& tNotice);   // 0x000000014111F760
}};
struct Function_14124B950;
void sub_000000014124B950(int nChannel, const Function_14124B950& tCallback);   // 0x000000014124B950

'''+regfn(v,1,R[0])+regfn(v,2,R[1])+f'''struct Owner_{v}
{{
    void sub_0000000{v}(unsigned int nChannel);
}};

// 0x0000000{v}
void Owner_{v}::sub_0000000{v}(unsigned int nChannel)
{{
    Register1_{v}(nChannel);
    Register2_{v}(nChannel);
    sub_000000014124B950(nChannel, (const Function_14124B950&)(const Function_{v}&)Function_{v}((Impl_{v}<1>*)nullptr, &Owner_14111F760::sub_000000014111F760, (Owner_14111F760*)this));
}}
'''
s=s.replace('void (*pfnHandler)()','Handler_%s pfnHandler'%v).replace('void (*pfn)()','Handler_%s pfn'%v).replace('Owner_%s* p'%v,'Owner_14111F760* p')
k=s.index('struct Owner_%s;'%v); s=s[:k]+f'struct Notice_14111F760;\nstruct Owner_14111F760;\ntypedef void (*Handler_{v})();\n'+s[k:].replace('struct Owner_%s;\n'%v,'',1)
s=s.replace('&Owner_14111F760::sub_000000014111F760,','&sub_000000014111F760,')
s=s.replace('''struct Notice_14111F760;
struct Owner_14111F760
{
    void sub_000000014111F760(void* pUnused, const Notice_14111F760& tNotice);   // 0x000000014111F760
};
''','''void sub_000000014111F760();   // 0x000000014111F760
// iblis: differs a member function of Owner_14111F760 there; only its address is taken here
''')
svc.w(v,'a0',s)
