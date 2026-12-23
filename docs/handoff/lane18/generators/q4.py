from atom import w,W
import re
def rep(s,a,b):
    assert a in s,a[:80]
    return s.replace(a,b)
v='1410F1760'; s=open(f'{W}{v}/nb.cpp').read()
i=s.index('        Node_1410F1760* pCur = *ppLink;'); j=s.index('        // non-original: a use'); k=s.index('        if (pNode)\n',j)
OLD=s[i:k]
F={'a':'''        Node_1410F1760* pNode = *ppLink;
        while (pNode)
        {
            if (tKey.f_18 == pNode->tKey.f_18 && tKey.f_20 == pNode->tKey.f_20)
                break;
            ppLink = &pNode->pNext;
            pNode = pNode->pNext;
        }
''','b':'''        while (*ppLink && !(tKey.f_18 == (*ppLink)->tKey.f_18 && tKey.f_20 == (*ppLink)->tKey.f_20))
            ppLink = &(*ppLink)->pNext;
        Node_1410F1760* pNode = *ppLink;
''','c':'''        for (; *ppLink; ppLink = &(*ppLink)->pNext)
        {
            Node_1410F1760* pCur = *ppLink;
            if (tKey.f_18 == pCur->tKey.f_18 && tKey.f_20 == pCur->tKey.f_20)
                break;
        }
        Node_1410F1760* pNode = *ppLink;
''','d':'''        Node_1410F1760* pNode = *ppLink;
        for (Node_1410F1760* pCur = pNode; pCur; pCur = *ppLink)
        {
            if (tKey.f_18 == pCur->tKey.f_18 && tKey.f_20 == pCur->tKey.f_20)
            {
                pNode = *ppLink;
                break;
            }
            pNode = pCur->pNext;
            ppLink = &pCur->pNext;
        }
''','e':'''        ppLink = Find_1410F1760(ppLink, tKey);
        Node_1410F1760* pNode = *ppLink;
''','f':'''        for (Node_1410F1760* pCur; (pCur = *ppLink) != nullptr; ppLink = &pCur->pNext)
        {
            if (tKey.f_18 == pCur->tKey.f_18 && tKey.f_20 == pCur->tKey.f_20)
                break;
        }
        Node_1410F1760* pNode = *ppLink;
'''}
for n,x in F.items(): w(v,'g'+n,s[:i]+x+s[k:])
print(s[:200]); print(s[s.index('void sub_00000001410F1760'):i])
m=s.index('void sub_00000001410F1760(Map_1410F1760* pMap, const'); m=s.rindex('\n\n',0,m)+2
T='Node_1410F1760'; EQ='tKey.f_18 == pCur->tKey.f_18 && tKey.f_20 == pCur->tKey.f_20'
SIG=f'inline {T}** Find_1410F1760({T}** ppLink, const Message_00000001411C5AE0& tKey)\n{{\n'
FF=[f'''    for ({T}* pCur = *ppLink; pCur; pCur = *ppLink)
    {{
        if ({EQ})
            break;
        ppLink = &pCur->pNext;
    }}
    return ppLink;
}}

''',f'''    while (*ppLink)
    {{
        {T}* pCur = *ppLink;
        if ({EQ})
            return ppLink;
        ppLink = &pCur->pNext;
    }}
    return ppLink;
}}

''',f'''    {T}* pCur = *ppLink;
    while (pCur && !({EQ}))
    {{
        ppLink = &pCur->pNext;
        pCur = pCur->pNext;
    }}
    return ppLink;
}}

''',f'''    {T}* pCur;
    while ((pCur = *ppLink) != nullptr && !({EQ}))
        ppLink = &pCur->pNext;
    return ppLink;
}}

''',f'''    for (;;)
    {{
        {T}* pCur = *ppLink;
        if (!pCur || ({EQ}))
            return ppLink;
        ppLink = &pCur->pNext;
    }}
}}

''']
n=0
for x in FF:
    for u in (f'        {T}* pNode = *ppLink;\n',f'        {T}* const pNode = *ppLink;\n'):
      for q in ('inline','__forceinline'):
        w(v,f'h{n:02d}',s[:m]+(SIG+x).replace('inline',q,1)+s[m:i]+'        ppLink = Find_1410F1760(ppLink, tKey);\n'+u+s[k:]); n+=1
# base form, copies in another order
B=OLD
w(v,'i0',s[:i]+f'''        {T}* pNode = *ppLink;
        {T}* pCur = pNode;
        while (pCur)
        {{
            if ({EQ})
            {{
                pNode = *ppLink;
                break;
            }}
            pNode = pCur->pNext;
            ppLink = &pCur->pNext;
            pCur = pNode;
        }}
'''+s[k:])
w(v,'i1',s[:i]+f'''        {T}* pNode = *ppLink;
        for ({T}* pCur = pNode; pCur; pCur = pNode)
        {{
            if ({EQ})
            {{
                pNode = *ppLink;
                break;
            }}
            ppLink = &pCur->pNext;
            pNode = *ppLink;
        }}
'''+s[k:])
w(v,'i2',s[:i]+f'''        {T}* pCur = *ppLink;
        {T}* pNode = pCur;
        while (pCur)
        {{
            if ({EQ})
            {{
                pNode = *ppLink;
                break;
            }}
            ppLink = &pCur->pNext;
            pNode = *ppLink;
            pCur = pNode;
        }}
'''+s[k:])
import itertools
OLDn=OLD
ST=f'''struct Found_1410F1760
{{
    {T}* p;                    // 0x00

    CTOR
}};

'''
use=s[k:]
us2=use
n=0
CT=['',f'Found_1410F1760({T}* pNode) : p(pNode) {{}}']
for (a,ct),kind in itertools.product(enumerate(CT),range(5)):
    st=ST.replace('    CTOR\n',f'    {ct}\n' if ct else '').replace('\n\n}','\n}')
    body=OLD.replace('pNode','tNode.p')
    init=f'        {T}* tNode.p = pCur;\n'
    assert init in body
    body=body.replace(init,(f'        Found_1410F1760 tNode;\n        tNode.p = pCur;\n' if not a else f'        Found_1410F1760 tNode(pCur);\n'))
    if kind==0: u=use.replace('        if (pNode)\n','        if (tNode.p)\n',1).replace('pNode','tNode.p')
    elif kind==1: u=use.replace('        if (pNode)\n',f'        if ({T}* pNode = tNode.p)\n',1)
    elif kind==2: u=use.replace('        if (pNode)\n',f'        {T}* pNode = tNode.p;\n        if (pNode)\n',1)
    elif kind==3: u=use.replace('        if (pNode)\n',f'        {T}* const pNode = tNode.p;\n        if (pNode != nullptr)\n',1)
    else: 
        # find in a function returning the struct
        fb=OLD.replace('pNode','tNode.p').replace(init,(f'        Found_1410F1760 tNode;\n        tNode.p = pCur;\n' if not a else f'        Found_1410F1760 tNode(pCur);\n'))
        fn=f'__forceinline Found_1410F1760 Find_1410F1760({T}**& ppLink, const Message_00000001411C5AE0& tKey)\n{{\n'+fb+'        return tNode;\n}\n\n'
        w(v,f'j{n}',s[:m]+st+fn+s[m:i]+f'        {T}* pNode = Find_1410F1760(ppLink, tKey).p;\n'+use); n+=1; continue
    w(v,f'j{n}',s[:m]+st+s[m:i]+body+u); n+=1
fb=OLD
w(v,'ja',s[:m]+f'__forceinline {T}* Find_1410F1760({T}**& ppLink, const Message_00000001411C5AE0& tKey)\n{{\n'+fb+'        return pNode;\n}\n\n'+s[m:i]+f'        {T}* pNode = Find_1410F1760(ppLink, tKey);\n'+use)
