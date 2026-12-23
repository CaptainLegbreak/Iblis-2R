"""labelna.py IN OUT : tidy the noalias words a sweep added and label them as non-original"""
import sys,re
s=open(sys.argv[1]).read()
s=re.sub(r'(?m)^__declspec\(noalias\)([ \t]+)(?=\S)',lambda m:(m[1] if len(m[1])>1 else '')+'__declspec(noalias) ',s)
if 'noalias on ' not in s:
    i=re.search(r'(?m)^// (?!iblis|include).*\n(?=(?://.*\n)*// 0x0*%s\b)|^// 0x0*%s\b'%((sys.argv[3],)*2),s,re.I).start()
    s=s[:i]+"// Not original: noalias on the callees says what the link knew of their bodies, that they reach none of the memory this\n// function keeps in registers across the calls.\n"+s[i:]
open(sys.argv[2],'w').write(s)
