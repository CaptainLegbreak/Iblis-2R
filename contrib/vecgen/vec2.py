# vec2.py : the engine vector (pData, nSize, nCapacity:63, bNotOwned:1): Reserve / PushBack / EmplaceBack / Resize from an element description
import subprocess,re,sys,os
os.makedirs('/tmp/fc',exist_ok=True)
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
from concurrent.futures import ThreadPoolExecutor
from vec import job
IFACE='''struct IMemory_@
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
'''
GET='IMemory_@* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0\n'
CEA='extern IMemory_@* g_0000000141D0CEA0;   // 0x0000000141D0CEA0\n'
PFN='''struct MemoryTable_@
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_@* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
'''
AX=dict(wr=[0,1,2,3],af=[0,1],it=[0,1,2,3,4,5,6,7],sc=[0,1],hd=[0,1,2,3,4,5,6],ap=[0,1,2],mm=[0,1],tn=[0,1,2,3,4],tl=[0,1],off=[0,1],wh=[0,1],gc=[16],pf=[1,0],one=[0,1,2],v17=[1,0],inc=['++p, ++pTo','++pTo, ++p'],mr=[1,0],dt=['r','e','p'],grow=['max','step','ge'],old=[1,0],half=['/ 2','>> 1'],ord=[0,1],al=['v','p'],
  slot=[1,0,2],incr=[0,1],idx=[0,1],ref=[0,1],er=[0,1,2,3,4,5],rl=[0,1],gi=[0,1,2,3,4,5,6,7],gn=[0,1,2],gm=[0,1],gb=[0,1,2],gq=[0,1],gl=[0,1,2],mo=[0,1,2,3,4,5],gw=[0,1,2,3,4,5,6,7,8,9])
USE=dict(insert=['v17','pf','mo','inc','mr','dt','grow','old','half','ord','al','hd','it','sc','wh','ap','mm','tn'],place=['v17','pf','mo','inc','mr','dt','grow','old','half','ord','al','hd','tl','off','wh','sc'],push=['v17','pf','inc','mr','dt','grow','old','half','ord','al','slot','incr','idx','one','mo'],reserve=['v17','pf','mo','inc','mr','dt','grow','old','half','ord','al'],
  emplace=['v17','pf','mo','inc','mr','dt','grow','old','half','ord','al','slot','ref'],resize=['v17','pf','mo','inc','mr','dt','grow','old','half','ord','al','er','rl'],gap=['v17','dt','old','half','ord','al','gi','gn','gm','gb','gw','gq','gl','wr','af'])
def unit0(va,T,desc,o):
    k=o['kind']; mem=o.get('mem','get'); cea=mem=='cea'
    M='g_0000000141D0CEA0' if cea else 'sub_0000000140BB4BD0()'
    FREE='reinterpret_cast<IMemory_@*>(&g_0000000141D0CEA0)->Free(%s)' if cea else 'sub_0000000140BB4BD0()->Free(%s)'
    s=('// iblis: std:c++17\n' if o['v17'] else '')+'// '+desc+'\n#include <new>\n'+IFACE+(PFN if o['al']=='p' else '')+(CEA if cea else GET)+'\n'+o.get('pre','')+T
    copy=o.get('copy','new (pTo) Item(static_cast<Item&&>(*p));'); nb='nNew * sizeof(Item)'; aln=str(o.get('align',16))
    s+='''
struct Vector_@
{
    Item* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

'''
    if k=='push': s+='    __forceinline Item& operator[](unsigned long long n) { return pData[n]; }\n'
    if o['al']=='p': s+='''    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        IMemory_@* const pMemory = sub_0000000140BB4BD0();
        void* (*const pAllocate)(IMemory_@*, unsigned long long, unsigned long long) = (*reinterpret_cast<MemoryTable_@**>(pMemory))->pAllocate;
        return pAllocate(pMemory, nBytes, nAlignment);
    }
'''; 
    elif cea: s+='''    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        return !nBytes ? nullptr : reinterpret_cast<IMemory_@*>(&g_0000000141D0CEA0)->Allocate(nBytes, nAlignment);
    }
'''
    AL=('Allocate(%s, %s)' if o['al']=='p' or cea else 'sub_0000000140BB4BD0()->Allocate(%s, %s)')%(nb,aln)
    mv,ds='',''
    if o.get('xmove'): mv='            %s(pData, pData + nSize, pNew);\n'%o['xmove']
    elif o.get('reloc') or k=='gap': pass
    elif o['mr']:
        MO=o['mo']; PA=[('Item* p, Item* pEnd, Item* pTo','pData, pData + nSize, pNew'),('Item* pTo, Item* p, Item* pEnd','pNew, pData, pData + nSize'),('Item* pTo, Item* p, unsigned long long n','pNew, pData, nSize'),('Item* p, unsigned long long n, Item* pTo','pData, nSize, pNew'),('Item* const& pBegin, Item* const pEnd, Item* pTo','pData, pData + nSize, pNew'),('Item* const pBegin, Item* const pEnd, Item* const pInto','pData, pData + nSize, pNew')][MO]
        s+='''    static __forceinline void MoveRange(%s)
    {
%s        for (; p != pEnd; %s)
            %s
    }
'''%(PA[0],['','','        Item* const pEnd = p + n;\n','        Item* const pEnd = p + n;\n','        Item* p = pBegin;\n','        Item* pTo = pInto;\n        Item* p = pBegin;\n'][MO],o['inc'],copy); mv='            MoveRange(%s);\n'%PA[1]
    else: mv='''            Item* pTo = pNew;
            for (Item *p = pData, *pEnd = pData + nSize; p != pEnd; %s)
                %s
'''%(o['inc'],copy)
    if o.get('xdtor'): ds='            %s(pData, pData + nSize);\n'%o['xdtor']
    elif o.get('plain') or o.get('reloc'): ds=''
    elif o['dt']=='r':
        s+='''    static __forceinline void DestroyRange(Item* p, Item* pEnd)
    {
        for (; p != pEnd; ++p)
            p->~Item();
    }
'''; ds='            DestroyRange(pData, pData + nSize);\n'
    elif o['dt']=='e': ds='            for (Item *pEnd = pData + nSize, *p = pData; p != pEnd; ++p)\n                p->~Item();\n'
    else: ds='            for (Item *p = pData, *pEnd = pData + nSize; p != pEnd; ++p)\n                p->~Item();\n'
    h='nCapacity '+o['half']; h2='('+h+')' if '>>' in h else h; sm=(h2+' + nCapacity') if o['ord'] else 'nCapacity + '+h2
    g={'max':'            unsigned long long nNew = %s;\n            if (nNew < nWanted)\n                nNew = nWanted;\n'%sm,
       'ge':'            const unsigned long long nGrown = %s;\n            const unsigned long long nNew = nGrown >= nWanted ? nGrown : nWanted;\n'%sm,
       'step':'            const unsigned long long nNew = nCapacity + (%s >= nWanted ? %s : nWanted - nCapacity);\n'%(sm,h)}[o['grow']]
    RL=o.get('reloc')
    if RL: mv='            %s(this, pNew);\n'%RL; ds=''; s=s.replace('\nstruct Vector_@\n','\nstruct Vector_@;\nvoid %s(Vector_@* pVector, Item* pTo);   // 0x%s\n\nstruct Vector_@\n'%(RL,RL[4:]),1)
    fr=FREE%'pMemory' if o['old'] else FREE%'pData'
    cond='!bNotOwned'+(' && pData' if cea else '')
    s+='''    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
'''+g+'''            nCapacity = nNew;
            Item* const pNew = static_cast<Item*>('''+AL+''');
'''+mv+ds+('' if RL else ('''            if (%s)
            {
                void* const pMemory = pData;
                %s;
            }
''' if o['old'] else '''            if (%s)
                %s;
''')%(cond,fr))+('''            pData = pNew;
            bNotOwned = 0;
        }''' if o.get('pf',1) else '''            bNotOwned = 0;
            pData = pNew;
        }''')+'''
    }
'''
    if k=='push':
        A='Item&& ' if o.get('mv') else 'const Item& '; m=(lambda x:'static_cast<Item&&>(%s)'%x) if o.get('mv') else (lambda x:x)
        app=o.get('app','new (%s) Item(%s);')
        s+='    void PushBack('+A+'tValue);\n};\n\n// 0x@@\nvoid Vector_@::PushBack('+A+'''tValue)
{
    const unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
'''
        at='pData + nSize'
        if o['slot']: s+='    Item* const pTo = pData + nSize;\n' if o['slot']==1 else '    Item* pAt = pData + nSize;\n    Item*& pTo = pAt;\n'; at='pTo'
        own='(*this)[nIndex]' if o['idx'] else 'pData[nIndex]'
        a,b=app%(at,m(own)),app%(at,m('tValue'))
        if o.get('sel'): s+='    '+(o['sel'] if isinstance(o['sel'],str) else o['sel'][o['one']])+'\n    ++nSize;\n}\n'
        elif o['one']:
            x=('const ' if not o.get('mv') else '')+'Item'
            s+=(('    '+x+'* const pFrom = nIndex < nSize ? pData + nIndex : &tValue;\n') if o['one']==1 else '    '+x+'& tFrom = nIndex < nSize ? pData[nIndex] : tValue;\n')+'    '+app%(at,m('*pFrom' if o['one']==1 else 'tFrom'))+'\n    ++nSize;\n}\n'
        elif o['incr']: s+='    if (nIndex < nSize)\n    {\n        %s\n        ++nSize;\n    }\n    else\n    {\n        %s\n        ++nSize;\n    }\n}\n'%(a,b)
        else: s+='    if (nIndex < nSize)\n        %s\n    else\n        %s\n    ++nSize;\n}\n'%(a,b)
    elif k=='reserve': s+='    void Room(unsigned long long nWanted);\n};\n\n// 0x@@\nvoid Vector_@::Room(unsigned long long nWanted)\n{\n    Reserve(nWanted);\n}\n'
    elif k=='emplace':
        P=o.get('params',''); ret=o.get('ret',1); app=o.get('app','new (%s) Item();')
        RT={0:'void',1:'Item*',2:'Item&'}[ret]
        s+='    %s Add(%s);\n};\n\n// 0x@@\n%s Vector_@::Add(%s)\n{\n    if (nSize == nCapacity)\n        Reserve(nCapacity + 1);\n'%(RT,P,RT,P)
        if o['slot']: s+=('    Item* const pTo = pData + nSize;\n    ' if o['slot']==1 else '    Item* pAt = pData + nSize;\n    Item*& pTo = pAt;\n    ')+app%'pTo'+'\n    ++nSize;\n'+{0:'',1:'    return pTo;\n',2:'    return *pTo;\n'}[ret]+'}\n'
        else: s+='    '+app%'pData + nSize'+'\n'+{0:'    ++nSize;\n',1:'    return &pData[nSize++];\n',2:'    return pData[nSize++];\n'}[ret]+'}\n'
    elif k=='resize':
        fill=o.get('fill','new (p) Item();')
        dn=(o.get('xdtor') or 'DestroyRange')
        EB={0:'            %s(pFirst, pLast);\n            nSize = pFirst - pData;\n'%dn,1:'''            Item* const pEnd = pData + nSize;
            memmove(pFirst, pLast, (pEnd - pLast) * sizeof(Item));
            nSize = pFirst + (pEnd - pLast) - pData;
'''}[1 if o.get('plain') else 0]
        if o.get('plain') and o['er']>2: EB='''            const unsigned long long nBytes = (pData + nSize - pLast) * sizeof(Item);
            memmove(pFirst, pLast, nBytes);
            nSize = reinterpret_cast<Item*>(reinterpret_cast<char*>(pFirst) + nBytes) - pData;
'''
        s+=('    __forceinline void Erase(Item* pFirst, Item* pLast)\n    {\n        if (pFirst != pLast)\n        {\n%s        }\n    }\n'%EB)
        er=o.get('erase') or ['        Erase(pData + nCount, pData + nSize);\n','        Erase(&pData[nCount], &pData[nSize]);\n','        Item* const pLast = pData + nSize;\n        Item* const pFirst = pData + nCount;\n        Erase(pFirst, pLast);\n'][o['er']%3]
        s+='''    void Resize(unsigned long long nCount);
};

// 0x@@
void Vector_@::Resize(unsigned long long nCount)
{
    if (nCount < nSize)
    {
'''+er+'''    }
    else if (nCount > nSize)
    {
        Reserve(nCount);
'''+('''        for (Item *p = pData + nSize, *pEnd = pData + nCount; p != pEnd; ++p)
            %s
''' if not o['rl'] else '''        Item* const pEnd = pData + nCount;
        for (Item* p = pData + nSize; p != pEnd; ++p)
            %s
''')%fill+'''        nSize = nCount;
    }
}
'''
    if k=='place':
        g=o['gapfn']; K=o.get('key','int'); F=o.get('kf','n00'); mk=o.get('make','new (%s) Item();'); asg=o.get('assign','*%s = Item();')
        s=s.replace('struct Vector_@\n','''// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_@
{
    Item* pFirst;                           // 0x00
    Item* pAssign;                          // 0x08
    Item* pLast;                            // 0x10
};

struct Vector_@
''',1)
        H=['''    Item* pLower = pData;
    Item* const pEnd = pData + nSize;
    Item* pLast = pLower + nSize;
''','''    Item* pLower = pData;
    Item* const pBegin = pLower;
    Item* pLast = pLower + nSize;
    Item* const pEnd = pBegin + nSize;
''','''    Item* const pBegin = pData;
    Item* const pEnd = pBegin + nSize;
    Item* pLower = pBegin;
    Item* pLast = pEnd;
'''][o['hd']%3]
        off=['        const long long nAt = pLower - pData;\n','        const long long nAt = reinterpret_cast<char*>(pLower) - reinterpret_cast<char*>(pData);\n'][o['off']]
        res=['pData + nAt','reinterpret_cast<Item*>(reinterpret_cast<char*>(pData) + nAt)'][o['off']]
        gp=off+(['''        const Gap_@ tGap = %s(pLower);
        Item* const pLive = tGap.pFirst;
        Item* const pRaw = tGap.pAssign;
''','''        Item* pLive;
        Item* pRaw;
        {
            const Gap_@ tGap = %s(pLower);
            pLive = tGap.pFirst;
            pRaw = tGap.pAssign;
        }
'''][o['sc']]+'''        if (pLive == pRaw)
            %s
        else
            %s
''')%(g,mk%'pRaw',asg%'pLive')
        add='''        if (nSize == nCapacity)
            Reserve(nCapacity + 1);
        Item* const pNew = pData + nSize;
        %s
        ++nSize;
'''%(mk%'pNew')
        if o['tl']==0: T1='    if (pLower == pEnd)\n    {\n'+add+'        return pNew;\n    }\n    if (nKey >= pLower->%s)\n        return pLower;\n'%F+re.sub(r'(?m)^    ','',gp)+'    return %s;\n'%res
        else: T1='    Item* pWhere;\n    if (pLower == pEnd)\n    {\n'+add+'        pWhere = pNew;\n    }\n    else if (pWhere = pLower, nKey < pLower->%s)\n    {\n'%F+gp+'        pWhere = %s;\n    }\n    return pWhere;\n'%res
        s+='    Gap_@ %s(Item* pWhere);   // 0x%s\n    Item* Place(const %s& nKey);\n};\n\n// 0x@@\nItem* Vector_@::Place(const %s& nKey)\n{\n'%(g,g[4:],K,K)+H+'''    while (pLower != pLast)
    {
        Item*%s pMiddle = pLower + (pLast - pLower) / 2;
        if (pMiddle->%s < nKey)
            pLower = pMiddle + 1;
        else
            pLast = pMiddle;
    }
'''%(' const' if o['wh'] else '',F)+T1+'}\n'
    if k=='insert':
        g=o['gapfn']; F=o.get('kf','n00'); P=o['params']; IT=o['it']
        s=s.replace('struct Vector_@\n','''// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_@
{
    Item* pFirst;                           // 0x00
    Item* pAssign;                          // 0x08
    Item* pLast;                            // 0x10
};
struct Result_@
{
    Item* pItem;                            // 0x00
    bool bNew;                              // 0x08
};

struct Vector_@
''',1)
        H=['''    Item* pLower = pData;
    Item* const pEnd = pData + nSize;
    Item* pLast = pLower + nSize;
''','''    Item* pLower = pData;
    Item* const pBegin = pLower;
    Item* pLast = pLower + nSize;
    Item* const pEnd = pBegin + nSize;
''','''    Item* const pBegin = pData;
    Item* const pEnd = pBegin + nSize;
    Item* pLower = pBegin;
    Item* pLast = pEnd;
''','','','',''][o['hd']]
        K='tNew.'+F if not IT&4 else 'nKey'
        mv=['static_cast<Item&&>(tNew)','tNew'][o['mm']]
        app=o.get('app') or '''        if (nSize == nCapacity)
            Reserve(nCapacity + 1);
%s        ++nSize;
'''%['        new (pData + nSize) Item(%s);\n'%mv,'        Item* pAt = pData + nSize;\n        Item*& pTo = pAt;\n        new (pTo) Item(%s);\n'%mv,'        Item* const pTo = pData + nSize;\n        new (pTo) Item(%s);\n'%mv][o['ap']]
        gap=(['''        const Gap_@ tGap = %s(pLower);
        Item* const pLive = tGap.pFirst;
        Item* const pRaw = tGap.pAssign;
''','''        Item* pLive;
        Item* pRaw;
        {
            const Gap_@ tGap = %s(pLower);
            pLive = tGap.pFirst;
            pRaw = tGap.pAssign;
        }
'''][o['sc']])%g+'''        if (pLive == pRaw)
            new (pRaw) Item(%s);
        else
            *pLive = %s;
'''%(mv,mv)
        LP='''    while (pLower != pLast)
    {
        Item*%s pMiddle = pLower + (pLast - pLower) / 2;
        if (pMiddle->%s < %s)
            pLower = pMiddle + 1;
        else
            pLast = pMiddle;
    }
'''%(' const' if o['wh'] else '',F,K)
        KT=o.get('key','unsigned int')
        if o['hd']>2:
            s+='    static __forceinline Item* LowerBound(Item* pLower, Item* pLast, const '+KT+'& nFind)\n    {\n'+re.sub(r'(?m)^(?=.)','    ',LP).replace(K+')','nFind)')+'        return pLower;\n    }\n'
            LP=['    Item* const pEnd = pData + nSize;\n    Item* const pLower = LowerBound(pData, pEnd, %s);\n','    Item* const pBegin = pData;\n    Item* const pEnd = pBegin + nSize;\n    Item* const pLower = LowerBound(pBegin, pEnd, %s);\n','    Item* const pLower = LowerBound(pData, pData + nSize, %s);\n    Item* const pEnd = pData + nSize;\n','    Item* const pBegin = pData;\n    Item* const pLower = LowerBound(pBegin, pBegin + nSize, %s);\n    Item* const pEnd = pBegin + nSize;\n'][o['hd']-3]%K
        idx='const long long nAt = pLower - pData;'
        if IT&3==0: B='    '+idx+'\n    if (pLower == pEnd)\n    {\n'+app+'    }\n    else if (!(%s < pLower->%s))\n    {\n        return { pLower, false };\n    }\n    else\n    {\n'%(K,F)+gap+'    }\n    return { pData + nAt, true };\n'
        elif IT&3==1: B='    if (pLower == pEnd)\n    {\n        '+idx+'\n'+app+'        return { pData + nAt, true };\n    }\n    if (!(%s < pLower->%s))\n        return { pLower, false };\n    {\n        '%(K,F)+idx+'\n'+gap+'        return { pData + nAt, true };\n    }\n'
        elif IT&3==2: B='    if (pLower != pEnd && !(%s < pLower->%s))\n        return { pLower, false };\n    '%(K,F)+idx+'\n    if (pLower == pEnd)\n    {\n'+app+'    }\n    else\n    {\n'+gap+'    }\n    return { pData + nAt, true };\n'
        else: B='    Result_@ tResult;\n    '+idx+'\n    if (pLower == pEnd)\n    {\n'+app+'        tResult.pItem = pData + nAt;\n        tResult.bNew = true;\n    }\n    else if (!(%s < pLower->%s))\n    {\n        tResult.pItem = pLower;\n        tResult.bNew = false;\n    }\n    else\n    {\n'%(K,F)+gap+'        tResult.pItem = pData + nAt;\n        tResult.bNew = true;\n    }\n    return tResult;\n'
        s+='    Gap_@ %s(Item* pWhere);   // 0x%s\n    Result_@ Insert(%s);\n};\n\n// 0x@@\nResult_@ Vector_@::Insert(%s)\n{\n'%(g,g[4:],P,P)+(lambda t:''.join(t[:o['tn']]+['    Item tNew(nKey, tValue);\n']+t[o['tn']:]))((H+LP).splitlines(True))+B+'}\n'
    if k=='gap':
        a=s.index('    __forceinline void Reserve('); s=s[:a]
        s=s.replace('struct Vector_@\n','''// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_@
{
    Item* pFirst;                           // 0x00
    Item* pAssign;                          // 0x08
    Item* pLast;                            // 0x10
};

struct Vector_@
''',1)
        i0='    const unsigned long long nIndex = pWhere - pData;\n'; i1='    const unsigned long long nOld = nSize;\n'
        cp=o.get('xmove') or 'MoveAll'; asg=o.get('assign','*--pTo = static_cast<Item&&>(*--pLast);')
        fr2=fr if not o.get('nofree') else ''
        i2='    Item* const pBegin = pData;\n    const unsigned long long nIndex = pWhere - pBegin;\n'; i3='    const unsigned long long nWas = nSize;\n    const unsigned long long& nOld = nWas;\n'; gb={0:i0+i1,1:i1+i0,2:i2+i1,3:i1+i2,4:i0.replace('const ','')+i1.replace('const ',''),5:'    const unsigned long long nOld = nSize;\n    Item* const& pAt = pWhere;\n    const unsigned long long nIndex = pAt - pData;\n',6:i0+i3,7:i3+i0}[o['gi']]+'''    nSize += nCount;
    unsigned long long nNew = nSize;
    if (nNew <= nCapacity)
    {
        if (nIndex + nCount < nOld)
        {
            %s(pData + (nOld - nCount), pData + nOld, pData + nOld);
            MoveBackward(pWhere, pData + (nOld - nCount), pData + nOld);
            tGap.pFirst = pWhere;
            tGap.pAssign = pWhere + nCount;
            tGap.pLast = pWhere + nCount;
        }
        else
        {
            %s(pWhere, pData + nOld, pData + (nIndex + nCount));
            tGap.pFirst = pWhere;
            tGap.pAssign = pData + nOld;
            tGap.pLast = pData + (nIndex + nCount);
        }
    }
    else
    {
'''%(cp,cp)+(('        const unsigned long long nGrown = %s;\n'%sm+('        const unsigned long long& nMax = nGrown >= nNew ? nGrown : nNew;\n        nNew = nMax;\n' if not o['gn'] else '        nNew = nGrown >= nNew ? nGrown : nNew;\n' if o['gn']==1 else '        unsigned long long nCap = nNew;\n        nCap = Larger(nCap, nGrown);\n        nNew = nCap;\n')+'        nCapacity = nNew;\n') if not o.get('exact') else '')+'''        Item* const pNew = static_cast<Item*>(%s);
        Item* const pFirst = %s(pData, pWhere, pNew);
        Item* const pAfter = pFirst + nCount;
        %s(pWhere, pData + nOld, pAfter);
'''%(AL,cp,cp)+re.sub(r'(?m)^    ','',ds.replace('nSize','nOld'))+re.sub(r'(?m)^    ','','''            if (%s)
            {
                void* const pMemory = pData;
                %s;
            }
'''%(cond,fr) if o['old'] else '''            if (%s)
                %s;
'''%(cond,fr))+'''        pData = pNew;
        bNotOwned = 0;
        tGap.pFirst = pFirst;
        tGap.pAssign = pFirst;
        tGap.pLast = pAfter;
    }
    return tGap;
}
'''
        if o['gw']:
            W=o['gw']; st={4:[0],5:[1],6:[0,1],7:[2,3],8:[0],9:[1]}.get(W)
            if st is None: gb=gb.replace(cp+'(','CopyTo(')
            else:
                it=iter(range(9)); gb=re.sub(re.escape(cp)+r'\(',lambda m:('CopyTo(' if next(it) in st else m[0]),gb)
            q=[None,'Item* const& pA, Item* const& pB, Item* const& pC','Item* pA, Item* pB, Item* pC','Item* const pA, Item* const& pB, Item* pC'][W if W<4 else 2 if W in(8,9) else 1]
            s+='    static __forceinline Item* CopyTo(%s) { return %s(pA, pB, pC); }\n'%(q,cp)
        if o['gn']==2: s+='    static __forceinline const unsigned long long& Larger(const unsigned long long& a, const unsigned long long& b) { return b >= a ? b : a; }\n'
        mb='''    static __forceinline void MoveBackward(Item* pFirst, Item* pLast, Item* pTo)
    {
        while (pLast != pFirst)
            %s
    }
'''%asg
        if o['gq']: mb=mb.replace('while (pLast != pFirst)','while (pFirst != pLast)')
        if o['gb']==1: mb=mb.replace('(Item* pFirst, Item* pLast, Item* pTo)\n    {\n','(Item* const& pA, Item* const& pB, Item* const& pC)\n    {\n        Item* const pFirst = pA;\n        Item* pLast = pB;\n        Item* pTo = pC;\n')
        if o['gb']==2: mb=mb.replace('(Item* pFirst, Item* pLast, Item* pTo)\n    {\n','(Item* const& pFirst, Item* const& pB, Item* const& pC)\n    {\n        Item* pTo = pC;\n        Item* pLast = pB;\n')
        if o.get('els'):
            it=iter(range(9)); L={'all':[0,1,2,3],'else':[1]}[o.get('elsw','else')]
            gb=re.sub(re.escape(cp)+r'\(',lambda m:('CopyRange(' if next(it) in L else m[0]),gb)
            s+='    static __forceinline Item* CopyRange(Item* p, Item* pEnd, Item* pTo)\n    {\n'+['        for (; p != pEnd; ++p, ++pTo)\n            %s\n','        for (; p != pEnd; ++pTo, ++p)\n            %s\n','        while (p != pEnd)\n        {\n            %s\n            ++p;\n            ++pTo;\n        }\n'][o['gl']]%o['els']+'        return pTo;\n    }\n'
        if o['gm']: s+=mb+'    Gap_@ InsertGap(Item* pWhere);\n    __forceinline Gap_@ OpenGap(Item* pWhere, unsigned long long nCount);\n};\nGap_@ Vector_@::OpenGap(Item* pWhere, unsigned long long nCount)\n{\n    Gap_@ tGap;\n'+gb+'\n// 0x@@\nGap_@ Vector_@::InsertGap(Item* pWhere)\n{\n    unsigned long long n = 1;\n    return OpenGap(pWhere, n);\n}\n'
        elif o.get('glob'):
            G='g_0000000'+o['glob']
            if o['gc']<16:
                def fs(x):
                    for b,f in enumerate(('nSize','nCapacity','pData','bNotOwned')): x=re.sub(r'(?<![\w.>])%s\b'%f,('%s.%s'%(G,f) if o['gc']>>b&1 else 't.'+f),x)
                    return re.sub(r'(?<![\w.:>])(Allocate|MoveBackward|CopyRange|CopyTo|Larger)\(',r'Vector_@::\1(',x)
                hd='' if o.get('cntp') else '    unsigned long long nCount = 1;\n'
                pr='Item* pWhere, unsigned long long nCount' if o.get('cntp') else 'Item* pWhere'
                s+=mb+'};\nextern Vector_@ '+G+';   // 0x0000000'+o['glob']+'\nstruct Table_@\n{\n    Gap_@ InsertGap(%s);\n};\n\n// 0x@@\nGap_@ Table_@::InsertGap(%s)\n{\n'%(pr,pr)+hd+'    Vector_@& t = '+G+';\n    Gap_@ tGap;\n'+fs(gb)
            else:
                s+=mb+'    __forceinline Gap_@ OpenGap(Item* pWhere, unsigned long long nCount);\n};\nextern Vector_@ '+G+';   // 0x0000000'+o['glob']+'\nGap_@ Vector_@::OpenGap(Item* pWhere, unsigned long long nCount)\n{\n    Gap_@ tGap;\n'+gb+'\nstruct Table_@\n{\n    Gap_@ InsertGap(Item* pWhere);\n};\n\n// 0x@@\nGap_@ Table_@::InsertGap(Item* pWhere)\n{\n    unsigned long long n = 1;\n    return '+G+'.OpenGap(pWhere, n);\n}\n'
        else: s+=mb+'    Gap_@ InsertGap(Item* pWhere);\n};\n\n// 0x@@\nGap_@ Vector_@::InsertGap(Item* pWhere)\n{\n    unsigned long long nCount = 1;\n    Gap_@ tGap;\n'+gb
    if o.get('cntp') and k=='gap':
        s=s.replace('InsertGap(Item* pWhere)','InsertGap(Item* pWhere, unsigned long long nCount)').replace('    unsigned long long nCount = 1;\n','').replace('    unsigned long long n = 1;\n    return %s.OpenGap(pWhere, n);'%('g_0000000'+o.get('glob','')),'    return %s.OpenGap(pWhere, nCount);'%('g_0000000'+o.get('glob','')))
    if o.get('home') and k=='gap':
        s=s.replace('InsertGap(Item* pWhere)','InsertGap(Item* pWhere, unsigned long long nWanted)').replace('    unsigned long long nCount = 1;\n','    unsigned long long nCount = 1;\n    if (nWanted != nCount)\n        __assume(0);   // every caller asks for one\n')
    s=s.replace('@@','0000000'+va).replace('@',va)
    if o.get('glob') and k!='gap':
        g='g_0000000'+o['glob']; V='Vector_'+va; bits=o['gc']
        def sub(x,call=1):
            for b,f in enumerate(('nSize','nCapacity','pData','bNotOwned')):
                x=re.sub(r'(?<![\w.>])%s\b'%f,('%s.%s'%(g,f) if bits>>b&1 else 't.'+f),x)
            x=x.replace('(*this)[nIndex]',('%s.pData[nIndex]'%g if bits&4 else 't.pData[nIndex]'))
            x=re.sub(r'(?<![\w.:>])(Allocate|MoveRange|DestroyRange)\(',V+r'::\1(',x)
            return re.sub(r'(?<![\w.:>])Reserve\(','Reserve_'+va+'(t, ' if not o.get('grd') else 'Reserve_'+va+'('+g+', ',x)
        a=s.index('    __forceinline void Reserve('); b=s.index('\n    }\n',a)+7; res=s[a:b]; tail=s[b:]
        m=re.search(r'\n(\S+) Vector_%s::(\w+)\((.*?)\)\n\{\n(.*)\Z'%va,tail,re.S); rt,ps,body=m[1],m[3],m[4]
        head=s[:a].rstrip()+'\n};\nextern %s %s;   // 0x0000000%s\n\n'%(V,g,o['glob'])
        rb=res.split('{\n',1)[1]
        head+='__forceinline void Reserve_%s(%s& t, unsigned long long nWanted)\n{\n'%(va,V)+re.sub(r'(?m)^    ','',sub(rb))+'\n'
        head=re.sub(r'(?m)^    __forceinline Item& operator\[\].*\n','',head)
        s=head+'// 0x0000000%s\n%s sub_0000000%s(%s%s)\n{\n    %s& t = %s;\n'%(va,rt,va,'void* pThis' if not o.get('nothis') else '',(', ' if not o.get('nothis') else '')+ps if ps else '',V,g)+sub(body)
    if o.get('xf'): s=o['xf'](s)
    return re.sub(r'\bItem\b',o.get('nm') or 'Item_'+va,s)
def unit(va,T,desc,o):
    if o['kind']=='gap' and '\n' in (o.get('els') or '') and not o['els'].startswith('{'): o=dict(o,els='{\n                '+o['els'].replace('            ','                ')+'\n            }')
    s=unit0(va,T,desc,o)
    if o.get('af') and o['kind']=='gap':   # the place after the gap is worked out twice
        s,n=re.subn(r'\n *Item_\w+\* const pAfter = (pFirst \+ [^;]*);','',s)
        if n: s=re.sub(r'\bpAfter\b','pFirst + nCount',s)
    if o.get('wr') and o['kind']=='gap':   # the place is read through a reference (1), a reference to a copy (2), or a copy (3)
        i=s.index('::InsertGap('); i=s.index('\n{\n',i)+3; I='Item_%s'%va
        s=s[:i]+['','    %s*& pAt = pWhere;\n','    %s* pHere = pWhere;\n    %s*& pAt = pHere;\n'.replace('%s*& ','%s*& '),'    %s* const pAt = pWhere;\n'][o['wr']].replace('%s',I)+re.sub(r'\bpWhere\b','pAt',s[i:])
    return s

def run(va,kind,T,desc,Ts=None,**fix):
    os.makedirs(f'/tmp/vars/{va}',exist_ok=True); Ts=Ts or {'':T}
    ax={k:AX[k] for k in USE[kind]}; oth={}
    if fix.get('glob') and kind!='gap': ax={'gc':[0,3,2,1,4,5,6,7,8,9,10,11,12,13,14,15],**ax}
    if fix.get('glob') and kind=='gap': ax={'gc':[16,0,15,4,11,2,8,1,3,5,6,7,9,10,12,13,14],**ax}
    for k,x in fix.items():
        if k in ax: ax[k]=x if isinstance(x,list) else [x]
        else: oth[k]=x
    if fix.get('mem')=='cea': ax['al']=['v']
    if fix.get('xmove'): ax.update({k:v[:1] for k,v in ax.items() if k in('mr','inc')})
    if kind=='gap' and fix.get('glob'): ax['gm']=[0]
    if kind=='gap' and not fix.get('els'): ax.pop('gl')
    if fix.get('reloc'): ax.update({k:v[:1] for k,v in ax.items() if k in('mr','inc','mo','old')}); ax['dt']=['p']
    if fix.get('xdtor') or fix.get('plain'): ax['dt']=['r']
    full=lambda o:dict({k:x[0] for k,x in AX.items()},kind=kind,**oth,**{}) | o
    seen={}; best=None
    def tryall(L):
        L=[x for x in {n:(n,o,t) for n,o,t in L}.values() if x[0] not in seen]
        with ThreadPoolExecutor(4) as ex:
            for (n,o,t),r in zip(L,ex.map(job,[(va,n,unit(va,Ts[t],desc,full(o))) for n,o,t in L])): seen[n]=(r,o,t)
    nm=lambda o,t:t+'_'+''.join('%x'%ax[k].index(o[k]) for k in ax)
    base={k:x[0] for k,x in ax.items()}
    tryall([(nm(base,t),base,t) for t in Ts])
    for rnd in range(int(os.environ.get('RND','4'))):
        (k,n,_,_),o,t=min(seen.values(),key=lambda x:x[0][0])
        if k==0 or best==n: break
        best=n; tryall([(nm(dict(o,**{a:x}),t),dict(o,**{a:x}),t) for a in ax for x in ax[a]]+[(nm(o,u),o,u) for u in Ts])
    if os.environ.get('FULL') and min(x[0][0] for x in seen.values())>0:
        import random; random.seed(int(os.environ.get('SEED','1')))
        L=[]
        for _ in range(int(os.environ['FULL'])):
            o={k:random.choice(x) for k,x in ax.items()}; t=random.choice(list(Ts)); L.append((nm(o,t),o,t))
        tryall(L)
    R=sorted(seen.values(),key=lambda x:x[0][0])
    for r,o,t in R[:int(os.environ.get('TOP','2'))]: print(va,r[0],r[1],r[2],r[3][:110])
    n=R[0][0][1]; os.makedirs(f'work/{va}',exist_ok=True)
    open(f'work/{va}/candidate.cpp','w').write(open(f'/tmp/vars/{va}/{n}.cpp').read())
    if R[0][0][0]==0:
        open(f'/tmp/fc/{va}.cpp','w').write(open(f'/tmp/vars/{va}/{n}.cpp').read())
        print(subprocess.run(['python3',os.path.join(os.path.dirname(os.path.abspath(__file__)),'fixcons.py'),va],capture_output=True,text=True,env=dict(os.environ,F='/tmp/fc')).stdout.strip())
