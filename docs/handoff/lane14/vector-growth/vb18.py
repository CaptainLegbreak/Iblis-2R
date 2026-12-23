exec(open('/home/claude/s/en.py').read()); A=set(sys.argv[1:])
PS=[a+b+'n' for a in 'nte' for b in 'ntfld']
for v,s,cp,dr,um,ch in (('1405C7900',0x70,'1405C77F0','1405971E0','1405D0E60','1405D0DD0'),('1405C8680',0x68,'1405C8590','140597430','1405D1240','1405D11B0'),('1405C6CC0',0x6a0,'1405C6B50','1405974B0','1405D1380','1405D12F0'),('1408C8F70',0x290,'1408C55B0','1405B70D0','1408C9850','1408B8160')):
    if A and v not in A: continue
    for cr_ in ('inline','loop'):
        en(v,'Value_'+v,opaque('Value_'+v,s,copy='decl',move='decl',dtor=bool(dr)),[['']],Ps=PS,construct=(cp,'c'),copyr=cr_,umove=um,change=ch,drange=dr)
