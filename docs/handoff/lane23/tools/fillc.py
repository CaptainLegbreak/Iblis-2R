# fill.py in.cpp out.cpp [target-only] : optional vanishing fillers (empty loop, count of a literal, both) before each statement
import re,sys
s=open(sys.argv[1]).read(); va=re.findall(r'// 0x0000000(14[0-9A-Fa-f]{7})\n(?!.*;)',s)[-1]
i=s.index('// 0x0000000'+va+'\n'); 
C='''__forceinline void CountText(const char* szText)
{
    unsigned long long nLength = 0;
    while (szText[nLength])
        ++nLength;
}

'''
if 'CountText' in s: C=''
if len(sys.argv)>3: h,b=s[:i],s[i:]
else:
    # after the last #include / extern "C" pragma block: first struct/class
    j=re.search(r'^(struct|class|template|namespace|enum)\b',s,re.M).start(); h,b=s[:j],s[j:]
F=['for (int nOnce = 1; nOnce; --nOnce) {}','CountText("ab");','for (int nTwo = 0; nTwo < 2; ++nTwo) {}']
stackfn=False
o=[];prev='';n=0;depth=0
for l in b.split('\n'):
    p=prev.split('//')[0].rstrip()
    ok=re.match(r'(?:  +|\t+)(?!else|case|default|return;|public|private|\}|\{|template|virtual|static|operator|friend|using|typedef|struct|union|break)[A-Za-z_+*(-][^:]*[;({)]|  +(if|for|while|do|return)\b',l) and p.endswith((';','{','}')) and '__forceinline' not in l and 'inline ' not in l
    # a statement, not a member declaration: need to be inside parentheses-body; use brace stack
    if ok and stackfn: 
        ind=re.match(r' *',l)[0]; o.append('<<<'+''.join('|||'+ind+f+'\n' for f in F)+'>>>'+l); n+=1
    else: o.append(l)
    st=l.split('//')[0]
    if 'stack' not in globals(): stack=[]
    for ch in st:
        if ch=='{':
            head=(p if st.strip().startswith('{') else st)
            stack.append(bool(re.search(r'\)\s*(const|noexcept|:.*)?\s*$',(prev.split('//')[0] if st.strip()=='{' else st.split('{')[0]).rstrip()) or st.strip().startswith(('do','else')) or (stack and stack[-1])))
        elif ch=='}' and stack: stack.pop()
    stackfn=bool(stack and stack[-1])
    if st.strip(): prev=l
open(sys.argv[2],'w').write(h+C+'\n'.join(o)); print(n,'places')
