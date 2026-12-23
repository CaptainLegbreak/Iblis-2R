import re,ovl,os
D='/home/claude/iblis-2r/queue/matched/%s/candidate.cpp'
def conv(s,ad):
    src=open(D%ad).read()
    m=re.search(r'(?m)^(.*?)\b(\w+)::(\w+)\((.*?)\)\s*$\n\{',src); cls,meth=m[2],m[3]
    # types used by the parameters
    dep='';
    for ty in re.findall(r'(?m)^typedef [^;]*;',src):
        nm=re.search(r'\(\*(\w+)\)',ty)
        if nm and nm[1] in m[4]:
            for st in re.findall(r'\b(\w+Value)\b',ty):
                if 'struct %s;'%st not in dep: dep+='struct %s;\n'%st
            dep+=ty+'\n'
    par=re.sub(r'\bp\w+(?=,|$)','',m[4]).replace(' ,',','); 
    par=re.sub(r'\s+$','',par)
    lines=s.split('\n'); idx=[i for i,l in enumerate(lines) if re.match(r'void sub_0+%s\('%ad,l)]
    n=len(idx); body=[]; k=0
    for i in idx:
        l=lines[i]; a=re.search(r'\((.*)\);',l)[1]
        body.append('    static void %s(%s);   // 0x0000000%s'%(meth,par if not a else a,ad))
        if i+1<len(lines) and lines[i+1].startswith('// iblis: differs'): body.append('    '+lines[i+1]); lines[i+1]='@@'
        lines[i]='@@' if i!=idx[0] else '@@D'
    s='\n'.join(l for l in lines if l!='@@').replace('@@D',dep+'struct %s\n{\n%s\n};'%(cls,'\n'.join(body)))
    s=re.sub(r'\(void\*\)\(void \(\*\)\(\)\)&sub_0+%s'%ad,'(void*)(void (*)(%s))&%s::%s'%(par,cls,meth),s)
    return re.sub(r'&sub_0+%s\b'%ad,'&%s::%s'%(cls,meth),s)
if __name__=='__main__':
    import sys
    s=open(sys.argv[1]).read()
    for ad in sys.argv[3:]: s=conv(s,ad)
    open(sys.argv[2],'w').write(s)
