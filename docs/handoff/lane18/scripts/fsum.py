import sys,re
# terse field summary: for each has-bit test region, list loads from this and calls
for va in sys.argv[1:]:
    t=open(f'/home/claude/iblis-2r/work/{va}/BRIEF.md').read()
    d=t.split('```\n')[1]
    L=[re.sub(r'\s{2,}',' ',l[18:].strip()) for l in d.splitlines() if l.strip()]
    keep=[]
    for l in L:
        if re.search(r'shr \w+, \d+$|test \w+, 0x[0-9a-f]+00$|test \w+, 1$|test \w+, 0x1fe|0x140a6bcc0|call |\+ 0x[0-9a-f]+\]|jns|js |lea \w+, \[r\w+ \+ (2|9|5|10|3)\]|add \w+, (2|3|4|5|8|9)$|cmove|g_0',l):
            if re.match(r'(mov|lea) \w+, (dword|qword) ptr \[rsp',l) or 'ptr [rsp' in l: continue
            keep.append(l.replace('; runtime sub_0000000140A6BCC0 (no marker needed)','VS64'))
    print('==',va); print(' | '.join(keep))
