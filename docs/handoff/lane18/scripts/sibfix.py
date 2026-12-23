# sibfix.py VA in out : the repeated field's element pointer through a local (gives the other base/index order)
import sys,re
v,a,b=sys.argv[1:4]; d=f'/home/claude/iblis-2r/work/{v}/'; t=open(d+a+'.cpp').read()
t=re.sub(r'(    const \w+\*?&? ?Get\(int nIndex\) const) \{ return (.*?)elements_\[nIndex\](\)?; ?)\}',lambda m:m[1]+'\n    {\n        void* const* ppElements = elements_;\n        return '+m[2]+'ppElements[nIndex]'+m[3].rstrip()+'\n    }',t)
open(d+b+'.cpp','w').write(t)
