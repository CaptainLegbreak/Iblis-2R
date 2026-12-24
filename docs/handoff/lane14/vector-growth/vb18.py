exec(open('/home/claude/s/en.py').read()); A=set(sys.argv[1:])
PS=[a+b+'n' for a in 'nte' for b in 'ntfld']
for v,s,cp,dr,um,ch in (('140558D50',0x70,'140558C40','1405288B0','1405622B0','140562220'),('140559AD0',0x68,'1405599E0','140528B00','140562690','140562600'),('140558110',0x6a0,'140557FA0','140528B80','1405627D0','140562740'),('140857A70',0x290,'1408540B0','140548600','140858350','140846C60')):
    if A and v not in A: continue
    for cr_ in ('inline','loop'):
        en(v,'Value_'+v,opaque('Value_'+v,s,copy='decl',move='decl',dtor=bool(dr)),[['']],Ps=PS,construct=(cp,'c'),copyr=cr_,umove=um,change=ch,drange=dr)
