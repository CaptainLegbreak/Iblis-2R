# selin.py VA..: puts the body of 0x14047D030 in new/VA.cpp in place of its declaration or old body
import sys,re
inc=open('/home/claude/s/f/sel14047D030.inc').read()
for va in sys.argv[1:]:
    p='/home/claude/new/%s.cpp'%va; t=open(p).read()
    if 'FindSelected_14047D030' in t: print(va,'has it'); continue
    if va=='140CB3EF0':
        i=t.index('// The selected character of one roster.'); j=t.index('struct Rect_140CB3EF0 {')
        t=t[:i]+inc.split('\n',1)[1]+'\nstruct Owner_140CB4170;\n'+t[j:]
        t=re.sub(r'inline (int|void) Limit[23]_140CB3EF0.*?\n}\n\n','',t,flags=re.S)
    else:
        m=re.search(r'^(extern )?(\w+)\* ?sub_000000014047D030\([^\n]*\n',t,re.M)
        if not m: print(va,'no declaration'); continue
        ty=m.group(2); b=inc.replace('struct Item_140CB4170;\n','').replace('Item_140CB4170',ty).replace('(struct Owner_140CB4170*)','()')
        for g in re.findall(r'^extern [^\n]* (g_\w+);',b,re.M):
            if re.search(r'\b%s\b'%g,t[:m.start()]+t[m.end():]): print('  also declared:',g)
        t=t[:m.start()]+b+t[m.end():]
        print(va,m.group(0).strip())
    open(p,'w').write(t)
