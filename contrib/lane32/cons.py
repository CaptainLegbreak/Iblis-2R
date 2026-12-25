import re,sys
for v in sys.argv[1:]:
    p='work/%s/candidate.cpp'%v; s=open(p).read()
    s=re.sub(r"extern char g_0000000141998D18\[\];","struct IAllocator_0000000141527E90;\nextern IAllocator_0000000141527E90 g_0000000141998D18;",s)
    s=re.sub(r"(?<![&\w])g_0000000141998D18(?=\))","&g_0000000141998D18",s)
    s=s.replace("extern bool g_0000000141C79061;","extern unsigned char g_0000000141C79061;")
    for f in ('00000001400909B0','0000000140090750'):
        m=re.search(r"bool sub_%s\([^;]*;"%f,s)
        if m: s=s.replace(m[0],"void sub_%s(int nPanel, int bOpen);"%f)
    open(p,'w').write(s)
