import sys,re
# parser summary: tag compares, calls, has-bit ors, stores to this (rsi/r14...), field offset leas
for va in sys.argv[1:]:
    t=open(f'/home/claude/iblis-2r/work/{va}/BRIEF.md').read()
    d=t.split('```\n')[1]
    L=[re.sub(r'\s{2,}',' ',l.strip()) for l in d.splitlines() if l.strip()]
    out=[]
    for l in L:
        a=l[:16]; x=l[17:]
        if re.search(r'cmp (e?\w+), (0x[0-9a-f]+|\d+)$',x) and not re.search(r'0x7f$|0x80$',x) or 'call' in x or re.search(r'or dword ptr \[\w+ \+ 0x30\]',x) or re.search(r'cmp byte ptr \[rax\], ',x) or re.search(r'lea r[cd]x, \[r\w+ \+ 0x[0-9a-f]+\]',x) or re.search(r'mov \w+ ptr \[(rsi|r14|r15|rdi|rbx|r12|r13) \+ 0x[3-9a-f][0-9a-f]\], ',x):
            out.append(a[-6:]+' '+x.replace('; runtime ','; ').replace(' (no marker needed)',''))
    print('==',va); print('\n'.join(out))
