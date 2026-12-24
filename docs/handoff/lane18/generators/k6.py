from atom import *
v='140B937A0'
for a in range(4):
    for na in(0,1):
        s=open(f'{W}{v}/b{a}{na}.cpp').read()
        s=s.replace("Add(const char* pText, unsigned long long nLength)","Add(const Text_140B937A0& tText)").replace("&pData[nSize], pText, nLength);\n        ++nSize","&pData[nSize], tText.pData, tText.nSize);\n        ++nSize")
        s=s.replace("Add(pBattleTag->pData, pBattleTag->nSize)","Add(*pBattleTag)").replace("Add(tName.pData, tName.nSize)","Add((const Text_140B937A0&)tName)")
        w(v,f'c{a}{na}',s)
        w(v,f'd{a}{na}',s.replace("            ((Vector_140B95390*)this)->Reserve(nCapacity + 1);\n","            ((Vector_140B95390*)this)->Reserve(nCapacity + 1);\n").replace("sub_000000014005CDB0((String_1400357E0*)&pData[nSize], tText.pData, tText.nSize);\n        ++nSize;","String_140B937A0* pNew = pData + nSize;\n        sub_000000014005CDB0((String_1400357E0*)pNew, tText.pData, tText.nSize);\n        nSize = nSize + 1;"))
