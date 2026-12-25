# panel.py VA.. : sub_1400A03E0(n) is a plain read of the table 0x141DDF000 in 91923
import re,sys
for v in sys.argv[1:]:
    p='work/%s/candidate.cpp'%v; s=open(p).read()
    m=re.search(r"\w+ sub_00000001400A03E0\([^)]*\);.*\n",s)
    if not m: print(v,'no decl'); continue
    d='' if re.search(r"extern [^\n]*g_0000000141DDF000",s) else "extern bool g_0000000141DDF000[];   // 0x0000000141DDF000\n"
    s=s.replace(m[0],d)
    s=re.sub(r"sub_00000001400A03E0\(([^()]+)\)",r"g_0000000141DDF000[\1]",s)
    open(p,'w').write(s); print(v,'left' if 'A03E0' in s else 'ok')
