from atom import W
import re,os
s=open(f'{W}1400EDBA0/q3008.cpp').read()
a=s.index("inline unsigned long long Hash("); b=s.index("struct IdObjectMap_1400DD120",a); s=s[:a]+s[b:]
s=s.replace("const void* pThird;                     // 0x10","Node_1400EDBA0** ppEnd;                  // 0x10").replace("const void* third","Node_1400EDBA0** end").replace("pThird = third","ppEnd = end")
s=s.replace("        struct Found { Node","        // the found node goes through a small struct, which keeps it in its own register\n        struct Found { Node")
F={'1400EDBA0':('AE27289007417BE3','8'),'1400EDFF0':('25D52EF20E4035F9','4'),'140C86810':('92AD9BE696113006','0xC'),'140131460':('7D8F57E3857C067D','4'),'1401A9970':('D3CE2DA43E331062','1'),'1401AB040':('B412003129E211ED','0x1C'),'140C55440':('E01C5126BE0FBC44','4'),'140C84A50':('6D7AE5124A736863','0x10')}
for v,(k,n) in F.items():
    t=s.replace('0xAE27289007417BE3','0x'+k+'ull').replace('Set(pSource, 8)',f'Set(pSource, {n})').replace('1400EDBA0',v)
    os.makedirs(W+v,exist_ok=True); open(f'{W}{v}/fin.cpp','w').write(t)
