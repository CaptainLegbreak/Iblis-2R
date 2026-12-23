import sys; v,f=sys.argv[1:3]; sys.argv=['x']; import mass
s=open(__import__('os').path.abspath(__file__).rsplit('/contrib/',1)[0]+'/work/%s/%s.cpp'%(v,f)).read(); print(mass.sdiff(mass.orig(int(v,16)),mass.code(int(v,16),[s])[0],2))
