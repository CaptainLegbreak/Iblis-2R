import re
D=open('/root/s/masks.txt').read().split('\n')[:2]
def mk(s):
    """extern mask tables become the const definitions the game's own unit has (values from the image)"""
    for a,d in (('165ABB0',D[0]),('165AC60',D[1])):
        m=re.search(r'^extern (?:const )?[\w ]*?\b(\w+)\s*\[\w*\];[^\n]*0x0*14%s[^\n]*\n'%a,s,re.M)
        if m: s=s[:m.start()]+re.sub(r'g_dw(?:Inv)?BitMasks(?=\[)',m[1],d)+'\n'+s[m.end():]
    return s
