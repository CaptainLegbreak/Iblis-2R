from atom import *
import itertools,re
for v,b,k in(('140C02AF0','ftMARBL','0'),('140C02D80','ftMRABL','1')):
    s=open(f'{W}{v}/{b}.cpp').read()
    i=s.index(f"    Service_{v}* pSession = pManager->pSession;"); h=s[:i]
    S={'A':"tRequest.set_nId((unsigned int)nId);",'B':"tRequest.set_nKind(pSession->nRegion);",'L':"tRequest.set_nLimit(100);",'M':f"Message_{v} tRequest;",'S':f"Service_{v}* pSession = pManager->pSession;",'G':f"Guard_140C44300 tGuard({k});"}
    def call(g,st='pSession'):
        return f"    return {st}->tStore.sub_0000000140C45CE0((const Request_140C45CE0*)&tRequest, pName, {g});\n}}\n" if k=='0' else f"    return sub_0000000140C459E0({st}->tStore, (const Request_140C459E0*)&tRequest, pName, {g}, false) == 2;\n}}\n"
    for q in itertools.permutations('MABLS'):
        q=''.join(q)
        if any(q.index('M')>q.index(x) for x in 'ABL') or q.index('S')>q.index('B'): continue
        body=''.join("    "+S[x]+"\n" for x in q)
        w(v,f'z{q}t',h+body+call(f"Guard_140C44300({k}).Self()"))
        if v=='140C02D80':
            for p in range(6):
                r=q[:p]+'G'+q[p:]
                w(v,f'z{r}',h+''.join("    "+S[x]+"\n" for x in r)+call("&tGuard"))
