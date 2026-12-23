# diff with register names blanked: rd.py VA file
import sys; v,f=sys.argv[1:3]; sys.argv=['x']; import mass,re
N=lambda c:[re.sub(r'\b(r(si|di|bx|bp|1[2-5])|e(si|di|bx|bp)|r1[2-5]d)\b','R',re.sub(r'\[(rsp|rbp|r11)[^\]]*\]','[S]',x)) for x in c]
s=open(__import__('os').path.abspath(__file__).rsplit('/contrib/',1)[0]+'/work/%s/%s.cpp'%(v,f)).read(); a=mass.orig(int(v,16)); b=mass.code(int(v,16),[s])[0]
print(mass.sdiff(N(a),N(b))[:6000])
