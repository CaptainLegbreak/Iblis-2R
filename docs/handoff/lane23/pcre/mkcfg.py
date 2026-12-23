import sys,re
v=sys.argv[1]
s=open(f's{v}/config.h.generic').read()
print(len(s)); print([l for l in s.splitlines() if re.match(r'#(define|undef)|/\* #undef',l)])
