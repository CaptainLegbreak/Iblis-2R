from atom import *
for v,b in(('140C02AF0','ftMARBL'),('140C02D80','ftMRABL')):
    s=open(f'{W}{v}/{b}.cpp').read()
    G="    bool IsReady() const { return pSession && pSession->nState.load() == 1; }"; assert G in s
    N="nState;                // 0x50819C\n"; assert N in s
    C="    if (!pManager->IsReady())\n        return false;\n"; assert C in s
    D=f"    Service_{v}* pSession = pManager->pSession;\n"; assert D in s
    for y,yy in(('a','== 1'),('b','- 1 == 0')):
        run=f"\n    bool IsRunning() const {{ return nState.load() {yy}; }}\n"
        t=s.replace(N,N+run)
        L=f"pSession->nState.load() {yy}"
        w(v,f'm0{y}',t.replace(G,"    bool IsReady() const { return pSession && pSession->IsRunning(); }"))
        w(v,f'm1{y}',s.replace(C+D,f"    Service_{v}* pSession = pManager->pSession;\n    if (!pSession || !({L}))\n        return false;\n    pSession = pManager->pSession;\n"))
        w(v,f'm2{y}',s.replace(C,f"    if (!pManager->pSession || !(pManager->{L}))\n        return false;\n"))
        w(v,f'm3{y}',s.replace(C,f"    const Service_{v}* pFirst = pManager->pSession;\n    if (!pFirst || !(pFirst->{L[10:]}))\n        return false;\n"))
        w(v,f'm4{y}',t.replace(C,"    if (!pManager->pSession || !pManager->pSession->IsRunning())\n        return false;\n"))
        w(v,f'm5{y}',s.replace(G,f"    Service_{v}* Get() const {{ return pSession; }}\n    bool IsReady() const {{ return Get() != nullptr && Get()->{L[10:]}; }}").replace("pManager->pSession;","pManager->Get();"))
        w(v,f'm6{y}',s.replace(G,f"    bool IsReady() const {{ const Service_{v}* p = pSession; if (p == nullptr) return false; const int n = p->nState.load(); return n {yy}; }}"))
        # one session kept as a local of the whole, reload through a getter
        w(v,f'm7{y}',s.replace(C,f"    if (pManager->pSession == nullptr)\n        return false;\n    const int nState = pManager->pSession->nState.load();\n    if (!(nState {yy}))\n        return false;\n"))
