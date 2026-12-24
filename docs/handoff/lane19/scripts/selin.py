# selin.py VA..: puts the body of 0x1404C9460 in new/VA.cpp in place of its declaration or old body
import sys,re
inc=open('/home/claude/s/f/sel1404C9460.inc').read()
for va in sys.argv[1:]:
    p='/home/claude/new/%s.cpp'%va; t=open(p).read()
    if 'FindSelected_1404C9460' in t: print(va,'has it'); continue
    if va=='140D37300':
        i=t.index('// The selected character of one roster.'); j=t.index('struct Rect_140D37300 {')
        t=t[:i]+inc.split('\n',1)[1]+'\nstruct Owner_140D37580;\n'+t[j:]
        t=re.sub(r'inline (int|void) Limit[23]_140D37300.*?\n}\n\n','',t,flags=re.S)
    else:
        m=re.search(r'^(extern )?(\w+)\* ?sub_00000001404C9460\([^\n]*\n',t,re.M)
        if not m: print(va,'no declaration'); continue
        ty=m.group(2); b=inc.replace('struct Item_140D37580;\n','').replace('Item_140D37580',ty).replace('(struct Owner_140D37580*)','()')
        for g in re.findall(r'^extern [^\n]* (g_\w+);',b,re.M):
            if re.search(r'\b%s\b'%g,t[:m.start()]+t[m.end():]): print('  also declared:',g)
        t=t[:m.start()]+b+t[m.end():]
        print(va,m.group(0).strip())
    open(p,'w').write(t)
