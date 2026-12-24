from atom import *
v='140B87F00'
St=lambda f,r,n:f"struct Request_{f};\nstruct Text_{f};\nstruct Store_{f}\n{{\n    {r} sub_0000000{f}(const Request_{f}* pRequest, Text_{f}* pName, Guard_140BC8ED0* pGuard);   // 0x0000000{f}\n}};\n"
H='#include <atomic>\n'+IMPORTS+GUARD
F=[('unsigned int','nId'),('unsigned int','nKind'),('unsigned int','nLimit')]
b=lambda tail:f'''
// Asks the running service for the name of an account by its number. Says whether there was one.
// 0x0000000140B87F00
bool sub_0000000140B87F00(unsigned long long nId, Text_140BCA8B0* pName)
{{
    Manager_140B87F00* pManager = (Manager_140B87F00*)sub_0000000140B8B7B0();
    if (!pManager->IsReady())
        return false;
{tail}}}
'''
R="    Message_140B87F00 tRequest;\n    tRequest.set_nId((unsigned int)nId);\n    tRequest.set_nKind(%s->nRegion);\n    tRequest.set_nLimit(100);\n"
G="    Guard_140BC8ED0 tGuard(0);\n"
C="    return %s->tStore.sub_0000000140BCA8B0((const Request_140BCA8B0*)&tRequest, pName, &tGuard);\n"
S="    Service_140B87F00* pService = pManager->pService;\n"
P='pService'; Q='pManager->pService'
base=H+St('140BCA8B0','bool',0)+message(v,'g_00000001416DE220',F)+service(v,'Store_140BCA8B0 tStore;')
for k,t in enumerate((S+R%P+G+C%P,S+G+R%P+C%P,R%Q+G+C%Q,G+R%Q+C%Q)): w(v,f'a{k}',base+b(t))
v='140B881A0'
base=H+f"struct Request_140BCA5B0;\nstruct Text_140BCA5B0;\nint sub_0000000140BCA5B0(void* pStore, const Request_140BCA5B0* pRequest, Text_140BCA5B0* pName, Guard_140BC8ED0* pGuard, bool bArg);   // 0x0000000140BCA5B0\n"+message(v,'g_00000001416DE220',F)+service(v,'char tStore[1];')
R=R.replace('140B87F00','140B881A0'); S=S.replace('140B87F00','140B881A0'); G=G.replace('(0)','(1)')
C="    return sub_0000000140BCA5B0(%s->tStore, (const Request_140BCA5B0*)&tRequest, pName, &tGuard, false) == 2;\n"
b2=lambda t:b(t).replace('140B87F00','140B881A0').replace('Text_140BCA8B0','Text_140BCA5B0')
for k,t in enumerate((S+R%P+G+C%P,S+G+R%P+C%P,R%Q+G+C%Q,G+R%Q+C%Q)): w(v,f'a{k}',base+b2(t))
v='140B88060'
base=H+St('140BCAB60','bool',0)+message(v,'g_00000001416DE3E8',[('unsigned int','nId')])+service(v,'Store_140BCAB60 tStore;',False)
R="    Message_140B88060 tRequest;\n    tRequest.set_nId(nId);\n"; S=S.replace('140B881A0','140B88060'); G=G.replace('(1)','(0)')
C="    return %s->tStore.sub_0000000140BCAB60((const Request_140BCAB60*)&tRequest, pName, &tGuard);\n"
b3=lambda t:b(t).replace('140B87F00','140B88060').replace('Text_140BCA8B0','Text_140BCAB60').replace('unsigned long long nId','unsigned int nId').replace("an account","an entry")
for k,t in enumerate((S+R+G+C%P,S+G+R+C%P,R+G+C%Q,G+R+C%Q)): w(v,f'a{k}',base+b3(t))
