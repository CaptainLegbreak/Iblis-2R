import re,sys,os
MAC='''// Off in this build, but the compiler still counts their log messages.
#define GOOGLE_DCHECK_GE(A, B) while (false) GOOGLE_CHECK((A) >= (B))
#define GOOGLE_DCHECK_LT(A, B) while (false) GOOGLE_CHECK((A) < (B))
'''
for a in sys.argv[1:]:
    v,f=a.split(':'); p=f'/home/claude/iblis-2r/work/{v}/'; s=open(p+f+'.cpp').read()
    m=re.search(r'#define GOOGLE_CHECK\(EXPRESSION\) \\\n.*\n',s); s=s.replace(m[0],m[0]+MAC)
    s=re.sub(r"( const Get\(int (\w+)\) const | Get\(int (\w+)\) const )\{ return (.*?); \}\n",lambda q:q[1].rstrip()+f"\n    {{\n        GOOGLE_DCHECK_GE({q[2] or q[3]}, 0);\n        GOOGLE_DCHECK_LT({q[2] or q[3]}, current_size_);\n        return {q[4]};\n    }}\n",s)
    D="void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00\n"
    if D in s: s=s.replace(D,D+"// iblis: differs the same code serves as a (text, length) assign here, named operator= in the verified tree\n",1)
    open(p+'dc.cpp','w').write(s)
