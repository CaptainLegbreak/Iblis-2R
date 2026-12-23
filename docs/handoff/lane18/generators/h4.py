from atom import *
v='140C00D70'
s=open(f'{W}{v}/cp2a.cpp').read()
G="    bool IsReady() const { return pSession && pSession->nState.load() == 1; }"; assert G in s
R={'0':G,'1':G.replace("== 1","- 1 == 0"),'2':"    bool IsReady() const { const Session_140C00D70* p = pSession; if (!p) return false; return p->nState.load() == 1; }",
'3':"    bool IsReady() const { if (pSession && pSession->nState.load() == 1) return true; return false; }",'4':"    bool IsReady() const { return pSession ? pSession->nState.load() == 1 : false; }"}
D="    Manager_140C00D70* pManager = (Manager_140C00D70*)sub_0000000140C062C0();\n    Info_140C00D70 tInfo;\n"; assert D in s
X={'0':D,
'1':"    Info_140C00D70 tInfo;\n    Manager_140C00D70* pManager = (Manager_140C00D70*)sub_0000000140C062C0();\n",
}
F="Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0\n"
for r,x in R.items():
    t=s.replace(G,x)
    w(v,f'g{r}0',t)
    # early return form
    i=t.index("    if (pManager->IsReady())\n    {"); j=t.index("    return tInfo;")
    body=t[i:j]
    inner=body.split("{\n",1)[1].rsplit("    }\n",1)[0].replace("\n        ","\n    ").replace("        ","    ",1)
    w(v,f'g{r}1',t[:i]+"    if (!pManager->IsReady())\n        return tInfo;\n"+inner+t[j:])
    # filled in through an inline member of the manager
    k=t.index("\n// Asks the running")
    mem=body.replace("pManager->","").replace("&tInfo","pInfo")
    a=t.index("    bool IsReady()")
    u=t[:a]+"    void Fill(Info_140C00D70* pInfo) const;\n"+t[a:k]+"\ninline void Manager_140C00D70::Fill(Info_140C00D70* pInfo) const\n{\n"+mem+"}\n"+t[k:].replace(body,"    pManager->Fill(&tInfo);\n")
    w(v,f'g{r}2',u.replace("Store_140C00D70 tStore;","mutable Store_140C00D70 tStore;") )
    w(v,f'g{r}3',u.replace("    pManager->Fill(&tInfo);\n","    ((Manager_140C00D70*)sub_0000000140C062C0())->Fill(&tInfo);\n").replace(D,"    Info_140C00D70 tInfo;\n"))
    w(v,f'g{r}4',u.replace(") const;",");").replace("::Fill(Info_140C00D70* pInfo) const","::Fill(Info_140C00D70* pInfo)"))
