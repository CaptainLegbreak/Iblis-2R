from atom import w,W
import re,random,glob,os
v='1412B3B10'; s=open(f'{W}{v}/o.cpp').read()
s=re.sub(r'static __forceinline void VanishingCheck.*\n','',s)
P=re.findall(r'VanishingCheck\(.*?\);',s); print(len(P))
random.seed(5)
opt=['','VanishingLoop(0);','VanishingLoop(1);','VanishingLoop(2);','VanishingLoop(1); VanishingLoop(1);','if (VanishingLoop(1) != 0) VanishingLoop(1);','VanishingLoop(VanishingLoop(1));','VanishingLoop(0); VanishingLoop(1);']
for f in glob.glob(f'{W}{v}/r*.cpp'): os.remove(f)
for n in range(150):
    t=s
    for p in P: t=t.replace(p,random.choice(opt),1)
    w(v,f'r{n:03d}',t)
