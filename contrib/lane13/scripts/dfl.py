# known 'differs' lines
import sys,re
p=sys.argv[1]; s=open(p).read()
K={'0000000140281300':'its third parameter is unused, and the callers in this build leave r8 unset'}
for a,t in K.items(): s=re.sub(r'(void UNITS_SetOverlay\([^,()]*,[^,()]*\);[^\n]*0x%s\n)(?!// iblis: differs)'%a,lambda m:m[1]+'// iblis: differs '+t+'\n',s)
open(p,'w').write(s)
