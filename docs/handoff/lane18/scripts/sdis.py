import sys,re
# condensed disassembly from BRIEF.md: collapses inline VarintSize32 ladders
for va in sys.argv[1:]:
    t=open(f'/home/claude/iblis-2r/work/{va}/BRIEF.md').read()
    d=t.split('```\n')[1] if '```\n' in t else ''
    L=[l[18:].rstrip() for l in d.splitlines() if l.strip()]
    L=[re.sub(r'\s+;.*runtime sub_0000000140A6BCC0.*',' ;VS64',l) for l in L]
    L=[re.sub(r'\s{2,}',' ',l) for l in L]
    out=[];i=0
    while i<len(L):
        if re.match(r'cmp \w+, 0x80$',L[i]):
            j=i
            while j<len(L) and not re.match(r'add \w+, 5$',L[j]): j+=1
            if j<len(L) and j-i<16:
                out.append(f'VARINT32({L[i].split()[1][:-1]})'); i=j+1; continue
        out.append(L[i]); i+=1
    print('==',va,len(L),'insns'); print('\n'.join(out))
    cg=t.split('## Call graph')[1].split('##')[0]
    print('\n'.join(l for l in cg.splitlines() if l.startswith('- ')))
