# genw.py VA : widget-lookup functions (FindTyped<type>(panel,"Name") per member)
import sys,os,re
sys.path.insert(0,'/home/claude/s'); os.chdir('/home/claude/iblis-2r')
import vt,json
from capstone import *
V=sys.argv[1].upper(); va=int(V,16)
n={int(e[0],16):e[1] for e in json.load(open('build/functions.json'))['functions']}[va]
md=Cs(CS_ARCH_X86,CS_MODE_64); o=vt.off(va)
items=[];cur=None
for i in md.disasm(vt.d[o:o+n],va):
    m=re.search(r'\[rip \+ (0x[0-9a-f]+)\]',i.op_str)
    if i.mnemonic=='lea' and m and i.op_str.startswith('rdx'):
        a=i.address+i.size+int(m.group(1),16); q=vt.off(a); st=vt.d[q:vt.d.index(b'\0',q)].decode()
        items.append([st,None,None])
    elif i.mnemonic=='call' and i.op_str.startswith('0x'):
        t=int(i.op_str,16)
        if t!=0x140667600: items[-1][1]='%016X'%t
    elif i.mnemonic=='mov':
        m=re.match(r'qword ptr \[r\w+ \+ (0x[0-9a-f]+)\], (rsi|rax|0|r\w+)$',i.op_str)
        if m and 'rsp' not in i.op_str:
            # store of the previous item
            idx=len(items)-1
            for k in range(len(items)):
                if items[k][2] is None: idx=k; break
            if items[idx][2] is None: items[idx][2]=int(m.group(1),16)
for x in items: print(x)
s=open('queue/matched/140D0BC50/candidate.cpp').read().replace('140D0BC50',V)
a=s.index('struct Panel_'); b=s.index('Widget* UI_FindDescendantByName')
fld=lambda x:'p'+re.sub(r'\W','',x[0])
L=sorted(items,key=lambda x:x[2]); at=8; p='struct Panel_%s : Widget\n{\n'%V
for x in L:
    if x[2]>at: p+='    char unk0x%03X[0x%X - 0x%X];\n'%(at,x[2],at)
    p+=('    Widget* %s;'%fld(x)).ljust(44)+'// 0x%03X\n'%x[2]; at=x[2]+8
p+='};\n\n'
s=s[:a]+p+s[b:]
D='WidgetType* sub_0000000140675C90();   // 0x0000000140675C90\n// iblis: differs this caller compares the returned type pointer with each ancestor type; other callers ignore it\n'
assert D in s
s=s.replace(D,''.join('WidgetType* sub_%s();   // 0x%s\n'%(t,t)+('// iblis: differs this caller compares the returned type pointer with each ancestor type; other callers ignore it\n') for t in dict.fromkeys(x[1] for x in items)))
i=s.index('// Looks up the three'); 
s=s[:i]+'// Looks up the panel\'s child widgets by name.\n// 0x0000000%s\nvoid sub_0000000%s(Panel_%s* pPanel)\n{\n'%(V,V,V)+''.join('    pPanel->%s = FindTyped_%s<sub_%s>(pPanel, "%s");\n'%(fld(x),V,x[1],x[0]) for x in items)+'}\n'
open('work/%s/candidate.cpp'%V,'w').write(s)
