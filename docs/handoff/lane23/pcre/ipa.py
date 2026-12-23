# ipa.py: is a callee's own copy inside its caller's unit equal (link-like knowledge from callers)?
import sys; sys.path.insert(0,'/root/pcre')
from clib import *; import specs
def inunit(top,M,fs,edit=None,tag='ipa'):
    t=G.gen(top,modes=M,**specs.base(top,M))[0]
    if edit: t=edit(t)
    print(top,score(top,t,tag)); s='/tmp/cl/%X.%s'%(G.FN[top],tag); obj=Obj(s+'.obj'); d=markers(s+'.cpp')[0]
    for f in fs:
        va=G.FN[f]; q=[x for x in obj.functions() if d.get(undecorate_base(x['name']))==va or d.get(x['name'])==va]
        if not q: print('  ',f,'gone'); continue
        q=q[0]; n,B=orig(va); D=nb(obj,q,obj.sections[q['sec']-1]['data'][q['value']:]); z=D.find(b'\0'*12); z=len(D) if z<0 else z; k=len(D)-z
        print('  ',f,len(D),n,round(difflib.SequenceMatcher(None,L(D[:z],0),L(idx.rd(va,n-k),va) if k else B,autojunk=False).ratio(),4))
if __name__=='__main__':
    inunit('pcre_study',{'set_start_bits':'b','set_type_bits':'b','set_nottype_bits':'b','set_table_bit':'b'},['set_start_bits','set_type_bits','set_nottype_bits'])
    inunit('compile_iterator_matchingpath',{'get_iterator_parameters':'b','next_opcode':'b'},['get_iterator_parameters'])
