import sys,os,re,json,subprocess
os.chdir('/home/claude/iblis-2r'); v=sys.argv[1]
n=[e[1] for e in json.load(open('build/functions.json'))['functions'] if int(e[0],16)==int(v,16)][0]
L=[l.split(' ',1)[1] for l in subprocess.run(['dis',v,str(n)],capture_output=True,text=True).stdout.split('\n') if ' ' in l]
F=[]
for k,l in enumerate(L):
    m=re.match(r'mov (\w+), qword \[(\w+) \+ (0x\w+)\]$',l)
    if m and m[2]!='rsp' and any(re.match(r'cmp %s, r'%m[1],x) for x in L[k+1:k+10]): F.append(int(m[3],16))
s=open('queue/matched/141516840/candidate.cpp').read()
a=s.index('// A generated submessage'); b=s.index('// the shared empty string'); s=s[:a]+s[b:]
i=s.index('extern const char g_0000000141820868')
o=s[:i]+'\n// A generated message with %d string fields.\nstruct Message_%s\n{\n'%(len(F),v)
at=0
for f in F:
    if f>at: o+='    char aPad%02X[0x%X];   // 0x%02X\n'%(at,f-at,at)
    o+='    ProtoString_1413B9650* pString%02X;   // 0x%02X\n'%(f,f); at=f+8
o+='\n    void SharedDtor();\n};\n\n// Frees the strings of its own that the message holds.\n// 0x0000000%s\nvoid Message_%s::SharedDtor()\n{\n'%(v,v)
for f in F: o+='    if (pString%02X != g_0000000141DEAF58)\n        delete pString%02X;\n'%(f,f)
open('work/%s/candidate.cpp'%v,'w').write(o+'}\n'); print(v,['%X'%f for f in F])
