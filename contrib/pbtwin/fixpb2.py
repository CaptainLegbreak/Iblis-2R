# usage: fixpb2.py VA member accessor_addr  (on work/VA/clone_draft.cpp -> candidate.cpp)
import json,re,sys
r=json.load(open('build/registry.json'))['functions']
va,mem,acc=sys.argv[1],sys.argv[2],sys.argv[3]
s=open(f'work/{va}/clone_draft.cpp').read()
cls=re.search(r'class (Object_\w+) : public',s).group(1)
s=s.replace(cls,'Object_%s'%va)
s=re.sub(r'    \w+\* '+mem+r'\(\);   // 0x[0-9A-F]+\n','',s)
k='0x%016X'%int(acc,16); e=r.get(k)
if e and '::' in e['name']:
    c,m=e['name'].split('::'); ret=e['proto'].split('*')[0]
    decl=f'class {ret};\nclass {c}\n{{\npublic:\n    {ret}* {m}();   // {k}\n}};\n'; expr=f'reinterpret_cast<{c}*>(this)->{m}()'
elif e:
    ret,arg=re.match(r'(\w+)\*\((\w+)\*\)',e['proto']).groups()
    decl=('' if ret=='void' else f'class {ret};\n')+('' if arg=='void' else f'class {arg};\n')+f'{ret}* {e["name"]}({arg}* pThis);   // {k}\n'; expr=f'{e["name"]}(reinterpret_cast<{arg}*>(this))'
else:
    n='sub_%016X'%int(acc,16); decl=f'void* {n}(void* pThis);   // {k}\n'; expr=f'{n}(this)'
m=re.search(r'DO_\((sub_\w+)\(input, '+mem+r'\(\)\)\);',s); reader=m.group(1)
km=re.search(r'bool '+reader+r'\(::google::protobuf::io::CodedInputStream\* input, (\w+)\* value\);   // (0x[0-9A-F]+)\n',s)
rt,kr=km.groups(); er=r.get(kr)
if er:
    A,B=re.match(r'bool\((\w+)\*,(\w+)\*\)',er['proto']).groups()
    s=s.replace(km.group(0),f'class {A};\nclass {B};\nbool {reader}({A}* input, {B}* value);   // {kr}\n')
    call=f'DO_({reader}(reinterpret_cast<{A}*>(input), reinterpret_cast<{B}*>({expr})));'
else:
    call=f'DO_({reader}(input, reinterpret_cast<{rt}*>({expr})));'
s=s.replace(m.group(0),call)
i=s.index('class Object_%s'%va); i=s.rfind('\n// the message',0,i)+1 or i
s=s[:i]+decl+'\n'+s[i:]
s=re.sub(r'^    (Message|Sub|Value)_[0-9A-F]+\* (field\d+_);',r'    void* \2;',s,flags=re.M)
open(f'work/{va}/candidate.cpp','w').write(s)
