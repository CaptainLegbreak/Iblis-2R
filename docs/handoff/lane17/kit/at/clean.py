"""clean.py IN OUT: drop prototypes, inline helpers and structs that nothing uses; repeat until stable"""
import re,sys
s=open(sys.argv[1]).read()
def used(name,s,skip): return len(re.findall(r'\b%s\b'%re.escape(name),re.sub(r'//[^\n]*','',s[:skip[0]]+s[skip[1]:])))
while True:
    n=s
    for m in re.finditer(r'(?m)^(?!static )[\w][^\n(){}=]*?\b(\w+)\([^\n{]*\);[^\n]*\n(// iblis: differs[^\n]*\n)?',s):
        if not used(m[1],s,m.span()): s=s[:m.start()]+s[m.end():]; break
    if s!=n: continue
    for m in re.finditer(r'(?m)^(?:__force)?inline [^\n(]*?\b(\w+)\([^\n]*\)(?: \{[^\n]*\}\n|\n\{\n.*?\n\}\n)',s,re.S):
        m2=re.match(r'(?:__force)?inline [^\n(]*?\b(\w+)\(',m[0])
        if not used(m2[1],s,m.span()): s=s[:m.start()]+s[m.end():]; break
    if s!=n: continue
    for m in re.finditer(r'(?ms)^struct (\w+)(?:;\n|\n\{\n.*?\n\};\n)',s):
        if not used(m[1],s,m.span()): s=s[:m.start()]+s[m.end():]; break
    if s==n: break
for m in list(re.finditer(r'(?m)^extern [^\n]*?(\w+)(\[\w*\])?;[^\n]*\n(// iblis: differs[^\n]*\n)?',s))[::-1]:
    if not used(m[1],s,m.span()): s=s[:m.start()]+s[m.end():]
s=re.sub(r'\n\n\n+','\n\n',s)
open(sys.argv[2],'w').write(s)
