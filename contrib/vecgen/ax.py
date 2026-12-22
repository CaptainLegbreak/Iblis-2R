import subprocess,sys,re,os
for v in sys.argv[1:]:
    t=subprocess.run(['python3',os.path.dirname(os.path.abspath(__file__))+'/asm.py',v],capture_output=True,text=True).stdout.replace('0x7fffffffffffffff','MASK')
    t=re.sub(r'movabs \w+, 0x3fffffffffffffff;.*?call (r9|\[r\w+ \+ 8\]|r\w+);',lambda m:'<GROW%s%s>;'%(' cea' if '141D0CEA0' in m[0] else '',''.join(' '+x for x in re.findall(r'imul \w+, \w+, 0x[0-9a-f]+|lea rdx, \[[^;]*\]|shl \w+, \d+|mov r8d, 0x[0-9a-f]+|mov r8d, \d+|lea r8d[^;]*|mov \[rsp[^;]*|call r9',m[0]))) if len(m[0])<900 else m[0],t,flags=re.S)
    t=re.sub(r'call 140bb4bd0; mov rdx, (\w+); mov rcx, rax; mov r(\d), \[rax\]; call \[r\d \+ 0x20\];',r'<FREE \1>;',t)
    print(t.strip())
