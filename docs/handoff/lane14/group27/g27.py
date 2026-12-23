import os,re
R='/home/claude/iblis-2r/'
M64=(1<<64)-1
def h(x):
    x^=x>>33; x=x*0xff51afd7ed558ccd&M64; x^=x>>33; x=x*0xc4ceb9fe1a85ec53&M64; return x^(x>>33)
C={'140183680':(0x825996a80be4b12e,0xf171426dc91f2d97,8),'14013DAA0':(0x2515a21977428376,0x76aef776420873f3,8),'14010CF60':(0x16477489467fdf53,0xae27289007417be3,8),'140183930':(0x838e27f92c679132,0x8cfa4cd5c8419ded,4),'14015C480':(0x7d8f57e3857c067d,0xb0a009ffb490064a,4),'1401E17F0':(0x10db8212b20202b4,0x918fed1164de6c2d,4),'1401ED710':(0xb412003129e211ed,0xce126743ae74dad3,0x1c),'14010D3B0':(0x1ef600dd246074c7,0x25d52ef20e4035f9,4),'1401EBF40':(0xb2736cc213d5f07d,0xd3ce2da43e331062,1),'140CD04C0':(0x75fa1c54953502c6,0xe01c5126be0fbc44,4),'140D08CA0':(0x7a85d4bf27b07daf,0x92ad9be696113006,0xc),'140D06EE0':(0x6d7ae5124a736863,0xd0ccdfd6399d6ba4,0x10)}
def key(v):
    a,b,n=C[v]
    if h(a)==b: return a,n
    if h(b)==a: return b,n
    return None,n
def port(t,v):
    k,n=key(v); a0=key('140183680')[0]
    return t.replace('140183680',v).replace('0x%Xull'%a0,'0x%Xull'%k).replace('pSource, 8);','pSource, %d);'%n)
if __name__=='__main__':
    for v in C: print(v,key(v))
