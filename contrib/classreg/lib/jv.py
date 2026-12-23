import sys; _w=sys.argv[1:]
from addv import *
from shl import shlall
def jv(t):
    a,m,z=split(t)
    yield '0',t
    R={}
    R['noref']=m.replace('EntryArray& tMine = pOwn->tEntries;','').replace('tMine.','pOwn->tEntries.').replace('&tMine','&pOwn->tEntries')
    R['direct']=m.replace('            Entry tEntry(tOther.tEntries.pData[i].szName, tOther.tEntries.pData[i].nValue);\n            tMine.PushBack(tEntry);','            tMine.PushBack(Entry(tOther.tEntries.pData[i].szName, tOther.tEntries.pData[i].nValue));')
    R['src']=m.replace('            Entry tEntry(tOther.tEntries.pData[i].szName, tOther.tEntries.pData[i].nValue);','            const Entry& tFrom = tOther.tEntries.pData[i];\n            Entry tEntry(tFrom.szName, tFrom.nValue);')
    for k,x in R.items(): yield k,a+x+z
    AP='''    // Adds copies of another array's elements.
    void Append(const EntryArray& tOther)
    {
        unsigned int nCount = tOther.nSize;
        if (nCount)
        {
            unsigned int nTotal = nSize + nCount;
            if (nTotal > nCapacity)
                sub_0000000140816520((Array_140816520*)this, nTotal);
            for (unsigned int i = 0; i < nCount; ++i)
            {
                Entry tEntry(tOther.pData[i].szName, tOther.pData[i].nValue);
                PushBack(tEntry);
            }
        }
    }
'''
    k='    __forceinline ~EntryArray()\n'
    u=(a+'    pOwn->tEntries.Append(tOther.tEntries);\n'+z).replace(k,AP+k,1); yield 'append',u
    yield 'append fi',u.replace('    void Append(','    __forceinline void Append(')
    yield 'append d',u.replace('                Entry tEntry(tOther.pData[i].szName, tOther.pData[i].nValue);\n                PushBack(tEntry);','                PushBack(Entry(tOther.pData[i].szName, tOther.pData[i].nValue));')
    yield 'append lt',u.replace('i < nCount','i < tOther.nSize')
    for nm,s in (('0',t),('append',u)):
        yield nm+' void',re.sub(r'return -1;','return;',s.replace('    int PushBack','    void PushBack')).replace('            new (pSlot) Entry(tEntry);\n        return nIndex;','            new (pSlot) Entry(tEntry);')
        yield nm+' bool',re.sub(r'return -1;','return false;',s.replace('    int PushBack','    bool PushBack')).replace('            new (pSlot) Entry(tEntry);\n        return nIndex;','            new (pSlot) Entry(tEntry);\n        return true;')
        yield nm+' shl',shlall(s); yield nm+' own',s.replace('IntSettings* pOwn = (IntSettings*)((char*)this + 0x40);','IntSettings& tOwn = *(IntSettings*)((char*)this + 0x40);').replace('pOwn->','tOwn.').replace(')pOwn,',')&tOwn,')
        yield nm+' trait',s.replace('IntSettings* pOwn = (IntSettings*)((char*)this + 0x40);','IntSettings* pOwn = (IntSettings*)pTraits;')
if __name__=='__main__':
    for v in _w:
        V=int(v,16); t=open('work/%s/draft.cpp'%v).read(); R=ev(V,list(jv(t))); print(v)
        for r in R[:9]: print('  ',r[1],r[0],r[2])
        open('work/%s/jv.cpp'%v,'w').write(sorted(R,key=lambda r:r[1])[0][3])
