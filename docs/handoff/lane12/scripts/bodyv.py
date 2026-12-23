# bodyv.py VA FILE OUTPREFIX: holder/owner/return forms of the service creators
import re,sys
v,f,out=sys.argv[1:4]; S=open(f).read()
m=re.search(r'\{\n    SharedRef<(Holder_\w+)> tHolder = (MakeShared<[^;]*);\n    tHolder\.pObject->tService = (MakeShared<[^;]*);\n(    tList\.\w+\([^;]*;\n)    return tHolder\.pObject->tService\.pObject;\n\}',S)
assert m,'shape'
H,mh,make,app=m.groups(); SV=re.search(r'SharedRef<(\w+)> tService;',S).group(1)
hd='    SharedRef<%s> tHolder = %s;\n'%(H,mh)
heads={'0':'','p':'    %s* pHolder = tHolder.pObject;\n'%H,'r':'    %s& tObject = *tHolder.pObject;\n'%H,'s':'    SharedRef<%s>& tSlot = tHolder.pObject->tService;\n'%SV}
lhs={'0':'tHolder.pObject->tService','p':'pHolder->tService','r':'tObject.tService','s':'tSlot'}
apps={'0':app,'l':app.replace('tList.','tAll.').join(['    auto& tAll = tList;\n',''])}
i=app.index('Owner_141313C50(tHolder)') if 'Owner_141313C50(tHolder)' in app else -1
if i>=0: apps['o']='    Owner_141313C50 tOwner(tHolder);\n    '+re.search(r'tList\.\w+\(',app).group()+('reinterpret_cast<const Entry_141313EB0&>(tOwner)' if 'reinterpret' in app else 'tOwner')+');\n'
n=0
for a in heads:
  for b in ('','p','r','s'):
    if b==a or (a=='0' and b): continue
    names=a+b
    for L in dict.fromkeys(names+'0'):
      for tmp in (0,1,2):
        mk={0:'    %s = %s;\n'%(lhs[L],make),1:'    SharedRef<%s> tService = %s;\n    %s = static_cast<SharedRef<%s>&&>(tService);\n'%(SV,make,lhs[L],SV),2:'    %s.operator=(%s);\n'%(lhs[L],make)}[tmp]
        for ak,ap in apps.items():
          for r in dict.fromkeys('0v'+names):
            ret='    return %s.pObject;\n'%lhs[r] if r!='v' else '    %s* pService = tHolder.pObject->tService.pObject;\n    return pService;\n'%SV
            for late in ((0,1) if names!='0' else (0,)):
              if late and L!='0': continue
              body=hd+(mk+heads[a]+(heads[b] if b else '') if late else heads[a]+(heads[b] if b else '')+mk)+ap+ret
              open('%s_%s_%s%d%d_%s_%s.cpp'%(out,names,L,tmp,late,ak,r),'w').write(S[:m.start()]+'{\n'+body+'}'+S[m.end():]); n+=1
print(n)
