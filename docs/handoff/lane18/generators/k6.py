from atom import *
v='140C0E460'
for a in range(4):
    for na in(0,1):
        s=open(f'{W}{v}/b{a}{na}.cpp').read()
        s=s.replace("Add(const char* pText, unsigned long long nLength)","Add(const Text_140C0E460& tText)").replace("&pData[nSize], pText, nLength);\n        ++nSize","&pData[nSize], tText.pData, tText.nSize);\n        ++nSize")
        s=s.replace("Add(pBattleTag->pData, pBattleTag->nSize)","Add(*pBattleTag)").replace("Add(tName.pData, tName.nSize)","Add((const Text_140C0E460&)tName)")
        w(v,f'c{a}{na}',s)
        w(v,f'd{a}{na}',s.replace("            ((Vector_140C10050*)this)->Reserve(nCapacity + 1);\n","            ((Vector_140C10050*)this)->Reserve(nCapacity + 1);\n").replace("sub_000000014005CDA0((String_140035890*)&pData[nSize], tText.pData, tText.nSize);\n        ++nSize;","String_140C0E460* pNew = pData + nSize;\n        sub_000000014005CDA0((String_140035890*)pNew, tText.pData, tText.nSize);\n        nSize = nSize + 1;"))
