import re
s=open('/home/claude/gen/u1.py').read()
s=s.replace("tHeader.nE0, tHeader.nD0, 0, {a}, {b}","tHeader.nD, tHeader.nE, 0, {a}, {b}")
open('/home/claude/gen/u1.py','w').write(s)
