# lp.py VA n: takes the best n labels of the last en run and varies the record copy loop
import sys,subprocess,re
v,n=sys.argv[1],int(sys.argv[2]); g={}; exec(open(f'/home/claude/s/en_{v}.py').read(),g)
o=subprocess.run(['qz',v,f'/home/claude/s/en_{v}.py','400'],capture_output=True,text=True).stdout.split('\n')
labs=[l.split(' ',1)[1].split(' (')[0].strip() for l in o if l and l[0].isdigit()][:n]
A='''    for (; pFirst != pLast; ++pFirst)
        tBackout._Emplace_back(*pFirst);
'''
E=re.search(r'_Uninitialized_backout_al<std::allocator<(\w+)>> tBackout',g['TEXTS'][0])[1]
F={'post':'    while (pFirst != pLast)\n        tBackout._Emplace_back(*pFirst++);\n',
'own':f'    for ({E}* p = pFirst; p != pLast; ++p)\n        tBackout._Emplace_back(*p);\n',
'cown':f'    for (const {E}* p = pFirst; p != pLast; ++p)\n        tBackout._Emplace_back(*p);\n',
'ref':f'    while (pFirst != pLast)\n    {{\n        {E}& tItem = *pFirst;\n        ++pFirst;\n        tBackout._Emplace_back(tItem);\n    }}\n',
'cr':f'    {E}* const& p = pFirst;\n    for (; p != pLast; ++pFirst)\n        tBackout._Emplace_back(*p);\n',
'crl':f'    {E}* const& pEnd = pLast;\n    for (; pFirst != pEnd; ++pFirst)\n        tBackout._Emplace_back(*pFirst);\n',
'idx':f'    for (size_t i = 0; pFirst + i != pLast; ++i)\n        tBackout._Emplace_back(pFirst[i]);\n',
'dst':f'    for (; pFirst != pLast; ++pFirst, ++pTo)\n        ::new (static_cast<void*>(pTo)) {E}(*pFirst);\n',
'dstp':f'    while (pFirst != pLast)\n        ::new (static_cast<void*>(pTo++)) {E}(*pFirst++);\n',
'dstc':f'    {E}* const& p = pFirst;\n    for (; p != pLast; ++pFirst, ++pTo)\n        ::new (static_cast<void*>(pTo)) {E}(*p);\n'}
L=[];X=[]
for l in labs:
    t=g['TEXTS'][g['LAB'].index(l)]; assert A in t
    for k,f in F.items():
        s=t.replace(A,f)
        if k.startswith('dst'): s=re.sub(r'    std::_Uninitialized_backout_al<.*tBackout\{.*\n','',s).replace('    tBackout._Release();\n','')
        L.append(l+' '+k); X.append(s)
open(f'/home/claude/s/en_{v}.py','w').write('LAB=%r\nTEXTS=%r\n'%(L,X))
print(subprocess.run(['qz',v,f'/home/claude/s/en_{v}.py','8'],capture_output=True,text=True).stdout[:1500])
