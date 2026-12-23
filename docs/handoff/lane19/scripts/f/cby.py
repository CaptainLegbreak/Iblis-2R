exec(open('/home/claude/s/f/cb.py').read())
AX['S']=AX['S'][:1];AX['DD']=AX['DD'][:1];AX['GC']=AX['GC'][2:3];AX['ID']=AX['ID'][:5]
LIMIT=4000
AX['VM']=[x for x in AX['VM'] if 'nMonsterId = ' not in x]
