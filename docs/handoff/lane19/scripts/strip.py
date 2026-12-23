# strip.py FILE..: drops inline helper functions (and their marker-less declarations) that nothing in the file uses
import re,sys
for f in sys.argv[1:]:
    s=open(f).read()
    while True:
        ch=False
        for m in re.finditer(r'(?m)^(?:__forceinline|inline) [^\n(]*?\b(\w+)\([^\n]*\)\n\{\n.*?^\}\n',s,re.S):
            if len(re.findall(r'\b%s\b'%m[1],s))==1 or (len(re.findall(r'\b%s\b'%m[1],s))==len(re.findall(r'(?m)^(?:__forceinline|inline) [^\n(]*?\b%s\('%m[1],s))):
                s=s[:m.start()]+s[m.end():]; ch=True; break
        if ch: continue
        for m in re.finditer(r'(?m)^[A-Za-z_][^\n(={}]*?\b(\w+)\([^\n{}]*\);[ ]*// 0x[0-9A-Fa-f]+\n(// iblis: differs[^\n]*\n)?',s):
            if len(re.findall(r'\b%s\b'%m[1],s))==1: s=s[:m.start()]+s[m.end():]; ch=True; break
        if not ch: break
    open(f,'w').write(s)
