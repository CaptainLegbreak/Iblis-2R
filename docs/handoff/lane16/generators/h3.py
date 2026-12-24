import itertools,sys; sys.path.insert(0,'/root/s/tx'); import h1
S=dict(h1.gen())['0000']
i=S.index('        Map_140EB8D90::Iterator it = pThis'); H=S[:i]
m=H.index('// A resource of this cache'); H0,H1=H[:m],H[m:]
FIND=['''// The entry of a resource, or null for none.
__forceinline Node_140EB8D90* Find_140EB8D90(const Map_140EB8D90& tMap, const Resource_140EB8D90* pResource)
{
    for (Map_140EB8D90::Iterator it = tMap.Begin(); !it.AtEnd(); it.Next())
    {
        if (pResource == it.pNode->pResource)
            return it.pNode;
    }
    return nullptr;
}

''','''// The entry of a resource, or null for none.
__forceinline Node_140EB8D90* Find_140EB8D90(const Map_140EB8D90& tMap, const Resource_140EB8D90* pResource)
{
    Node_140EB8D90* pFound = nullptr;
    for (Map_140EB8D90::Iterator it = tMap.Begin(); !it.AtEnd(); it.Next())
    {
        if (pResource == it.pNode->pResource)
        {
            pFound = it.pNode;
            break;
        }
    }
    return pFound;
}

''','''// The place of a resource's entry, or the end.
__forceinline Map_140EB8D90::Iterator Find_140EB8D90(const Map_140EB8D90& tMap, const Resource_140EB8D90* pResource)
{
    Map_140EB8D90::Iterator it = tMap.Begin();
    for (; !it.AtEnd(); it.Next())
    {
        if (pResource == it.pNode->pResource)
            break;
    }
    return it;
}

''']
def body(p,cond,decl):
    return decl+'''        if (%s)
        {
            sub_00000001405AD780(&tName, %s->pName);
            --%s->nUses;
            if (tName.HasText() && %s->nUses == 0)
                sub_0000000140EB97F0(&pThis->tEntries, &tName);
        }
    }
}
'''%(cond,p,p,p)
NM='        Name_140EB8D90 tName;\n'
def gen():
    for fi,f in enumerate(FIND):
        for o in(0,1):
            if fi<2: d='        Node_140EB8D90* pNode = Find_140EB8D90(pThis->tEntries, tResource.pShared);\n'; b=lambda d: body('pNode','pNode',d)
            else: d='        Map_140EB8D90::Iterator it = Find_140EB8D90(pThis->tEntries, tResource.pShared);\n'; b=lambda d: body('it.pNode','!it.AtEnd()',d)
            yield '%d%d'%(fi,o),H0+f+H1+b(d+NM if o==0 else NM+d)
