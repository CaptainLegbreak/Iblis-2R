"""nr.py VA file : the difference with register names blanked out"""
import re,difflib,subprocess,sys
o=subprocess.run(['python3','/home/claude/scripts/mt.py','diff',sys.argv[1],sys.argv[2],'900'],capture_output=True,text=True).stdout
a=[];b=[]
for l in o.split('\n'):
    if l[:3] in('---','+++') or l.startswith('@@'): continue
    x=re.sub(r'\b([re]?(ax|bx|cx|dx|si|di|bp|sp)|r\d+[dwb]?|[abcd]l|[sd]il|bpl|xmm\d+)\b',lambda m:'rsp' if m[0]=='rsp' else 'R',l[1:]) if l else ''
    if l[:1] in ' -': a.append(x)
    if l[:1] in ' +': b.append(x)
for l in list(difflib.unified_diff(a,b,lineterm='',n=1))[2:]: print(l)
