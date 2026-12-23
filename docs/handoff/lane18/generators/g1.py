from atom import *
v='140C02AF0'
St=lambda f,r,n:f"struct Request_{f};\nstruct Text_{f};\nstruct Store_{f}\n{{\n    {r} sub_0000000{f}(const Request_{f}* pRequest, Text_{f}* pName, Guard_140C44300* pGuard);   // 0x0000000{f}\n}};\n"
H='#include <atomic>\n'+IMPORTS+GUARD
F=[('unsigned int','nId'),('unsigned int','nKind'),('unsigned int','nLimit')]
b=lambda tail:f'''
// Asks the running service for the name of an account by its number. Says whether there was one.
// 0x0000000140C02AF0
bool sub_0000000140C02AF0(unsigned long long nId, Text_140C45CE0* pName)
{{
    Manager_140C02AF0* pManager = (Manager_140C02AF0*)sub_0000000140C062C0();
    if (!pManager->IsReady())
        return false;
{tail}}}
'''
R="    Message_140C02AF0 tRequest;\n    tRequest.set_nId((unsigned int)nId);\n    tRequest.set_nKind(%s->nRegion);\n    tRequest.set_nLimit(100);\n"
G="    Guard_140C44300 tGuard(0);\n"
C="    return %s->tStore.sub_0000000140C45CE0((const Request_140C45CE0*)&tRequest, pName, &tGuard);\n"
S="    Service_140C02AF0* pService = pManager->pService;\n"
P='pService'; Q='pManager->pService'
base=H+St('140C45CE0','bool',0)+message(v,'g_00000001417CBF80',F)+service(v,'Store_140C45CE0 tStore;')
for k,t in enumerate((S+R%P+G+C%P,S+G+R%P+C%P,R%Q+G+C%Q,G+R%Q+C%Q)): w(v,f'a{k}',base+b(t))
v='140C02D80'
base=H+f"struct Request_140C459E0;\nstruct Text_140C459E0;\nint sub_0000000140C459E0(void* pStore, const Request_140C459E0* pRequest, Text_140C459E0* pName, Guard_140C44300* pGuard, bool bArg);   // 0x0000000140C459E0\n"+message(v,'g_00000001417CBF80',F)+service(v,'char tStore[1];')
R=R.replace('140C02AF0','140C02D80'); S=S.replace('140C02AF0','140C02D80'); G=G.replace('(0)','(1)')
C="    return sub_0000000140C459E0(%s->tStore, (const Request_140C459E0*)&tRequest, pName, &tGuard, false) == 2;\n"
b2=lambda t:b(t).replace('140C02AF0','140C02D80').replace('Text_140C45CE0','Text_140C459E0')
for k,t in enumerate((S+R%P+G+C%P,S+G+R%P+C%P,R%Q+G+C%Q,G+R%Q+C%Q)): w(v,f'a{k}',base+b2(t))
v='140C02C50'
base=H+St('140C45F90','bool',0)+message(v,'g_00000001417CBD98',[('unsigned int','nId')])+service(v,'Store_140C45F90 tStore;',False)
R="    Message_140C02C50 tRequest;\n    tRequest.set_nId(nId);\n"; S=S.replace('140C02D80','140C02C50'); G=G.replace('(1)','(0)')
C="    return %s->tStore.sub_0000000140C45F90((const Request_140C45F90*)&tRequest, pName, &tGuard);\n"
b3=lambda t:b(t).replace('140C02AF0','140C02C50').replace('Text_140C45CE0','Text_140C45F90').replace('unsigned long long nId','unsigned int nId').replace("an account","an entry")
for k,t in enumerate((S+R+G+C%P,S+G+R+C%P,R+G+C%Q,G+R+C%Q)): w(v,f'a{k}',base+b3(t))
