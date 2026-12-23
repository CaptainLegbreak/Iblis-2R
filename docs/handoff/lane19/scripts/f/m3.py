import os
VA=os.environ['VA_']; LIMIT=2500
s=open('/home/claude/iblis-2r/queue/attempted/1404935D0/best.cpp').read()
i=s.index('// 0x00000001404935D0\n'); HEAD=s[:i]
HEAD=HEAD.replace('struct Record_14006CAE0{','struct POINT_4935D0{int x; int y;};\nstruct Record_14006CAE0{',1)
def C(n,off,cond=''):
    return '    case %d:\n%s%s        break;\n'%(n,cond,off)
def t(x,y,m='0x3C01'): return '''        nMask = %s;
        pTarget = sub_000000014029DA80(pRoom, %s, %s);
        if (!pTarget)
            return 0;
        if (COLLISION_CheckCollisionMaskWithAdjacentCells(pTarget, %s, %s, nMask))
            return 0;
'''%(m,x,y,x,y)
BODY='''inline int Test(D2ActiveRoomStrc* pRoom, int nX, int nY, int nMask)
{
    @IN@
}
inline int TestP(D2ActiveRoomStrc* pRoom, int nX, int nY, int nDX, int nDY, int nMask)
{
    nX += nDX;
    nY += nDY;
    @IN@
}
// @VA@
int Do(unsigned char nVersion, int nClassId, D2ActiveRoomStrc* pRoom, int nX, int nY, int bSkip)
{
    @DECL@
    switch ((short)GetBaseId(nVersion, nClassId))
    {
@S@
    }
    @END@
}
'''
IN=['D2ActiveRoomStrc* pTarget = sub_000000014029DA80(pRoom, nX, nY);\n    if (!pTarget)\n        return 0;\n    if (COLLISION_CheckCollisionMaskWithAdjacentCells(pTarget, nX, nY, nMask))\n        return 0;\n    return 1;',
'D2ActiveRoomStrc* pTarget = sub_000000014029DA80(pRoom, nX, nY);\n    return pTarget && !COLLISION_CheckCollisionMaskWithAdjacentCells(pTarget, nX, nY, nMask);',
'pRoom = sub_000000014029DA80(pRoom, nX, nY);\n    if (!pRoom || COLLISION_CheckCollisionMaskWithAdjacentCells(pRoom, nX, nY, nMask))\n        return 0;\n    return 1;']
def sw(f):
    r=''
    for n,dx,dy,m in [(206,0,3,'0x3C01'),(228,0,2,'0x3C01'),(298,0,0,'0x3C01'),(334,-2,-2,'0x1C0'),(528,2,4,'0x3C01')]:
        r+='    case %d:\n'%n+('        if (bSkip)\n            break;\n' if n==298 else '')+f(dx,dy,m)
    return r
def e(v,d): return v if not d else '%s %s %d'%(v,'+' if d>0 else '-',abs(d))
def asg(dx,dy): return ''.join('        %s += %d;\n'%(v,d) if d>0 else '        %s -= %d;\n'%(v,-d) for v,d in (('nX',dx),('nY',dy)) if d)
T='''        if (!%s)
            return 0;
        break;
'''
S=[sw(lambda dx,dy,m:T%('Test(pRoom, %s, %s, %s)'%(e('nX',dx),e('nY',dy),m))),
   sw(lambda dx,dy,m:T%('TestP(pRoom, nX, nY, %d, %d, %s)'%(dx,dy,m))),
   sw(lambda dx,dy,m:asg(dx,dy)+T%('Test(pRoom, nX, nY, %s)'%m)),
   sw(lambda dx,dy,m:'        return Test(pRoom, %s, %s, %s);\n'%(e('nX',dx),e('nY',dy),m)),
   sw(lambda dx,dy,m:asg(dx,dy)+'        return Test(pRoom, nX, nY, %s);\n'%m),
   sw(lambda dx,dy,m:'    {\n        POINT_4935D0 pt = { %s, %s };\n'%(e('nX',dx),e('nY',dy))+T.replace('break;\n','break;\n    }\n')%('Test(pRoom, pt.x, pt.y, %s)'%m)),
   sw(lambda dx,dy,m:asg(dx,dy)+t('nX','nY',m)+'        break;\n'),
   sw(lambda dx,dy,m:t(e('nX',dx),e('nY',dy),m)+'        break;\n'),
   ]
AX=dict(IN=IN,DECL=['','D2ActiveRoomStrc* pTarget;\n    int nMask;'],S=S,END=['return 1;'])
KEEP=lambda c:(c['S']>=6)==(c['DECL']==1)
A=s[i:].split('\n',1)[1]
A=A.replace('sub_00000001404935D0','Do')
a=A.index('    case 334:'); b=A.index('    case 528:'); c=A.index('    }\n    return 1;')
BODY='''inline int Test(D2ActiveRoomStrc* pRoom, int nX, int nY, int nMask)
{
    D2ActiveRoomStrc* pTarget = sub_000000014029DA80(pRoom, nX, nY);
    if (!pTarget)
        return 0;
    if (COLLISION_CheckCollisionMaskWithAdjacentCells(pTarget, nX, nY, nMask))
        return 0;
    return 1;
}
inline int TestR(D2ActiveRoomStrc* pRoom, const int& nX, const int& nY, int nMask)
{
    D2ActiveRoomStrc* pTarget = sub_000000014029DA80(pRoom, nX, nY);
    if (!pTarget)
        return 0;
    if (COLLISION_CheckCollisionMaskWithAdjacentCells(pTarget, nX, nY, nMask))
        return 0;
    return 1;
}
inline int TestD(D2ActiveRoomStrc* pRoom, int nX, int nY, int nDX, int nDY, int nMask)
{
    nX += nDX;
    nY += nDY;
    return Test(pRoom, nX, nY, nMask);
}
// @VA@
'''+A[:a].replace('    int nMask;\n','    int nMask;@D@\n')+'@Q@@R@'+A[c:]
def forms(n,dx,dy,m):
    ex,ey=e('nX',dx),e('nY',dy)
    R=[]
    tt=t('%X','%Y',m).replace('%X','{X}').replace('%Y','{Y}')
    def F(x,y,pre='',m1=1):
        q=t('\1','\2',m).replace('\1',x).replace('\2',y)
        if not m1: q=q.replace('        nMask = %s;\n'%m,'').replace(', nMask)',', '+m+')')
        return pre+q+'        break;\n'
    R+=[F(ex,ey),F('nX','nY',asg(dx,dy)),F('nX','nY',asg(dx,dy),0),F(ex,ey,'',0)]
    R+=[F('nX','nY','        nX = %s;\n        nY = %s;\n'%(ex,ey)), F('nX','nY','        nY += %d;\n        nX += %d;\n'%(dy,dx))]
    R+=[F('nX2','nY2','        nX2 = %s;\n        nY2 = %s;\n'%(ex,ey)),F('nX2','nY2','        nX2 = %s;\n        nY2 = %s;\n'%(ex,ey),0)]
    R+=['        if (!Test(pRoom, %s, %s, %s))\n            return 0;\n        break;\n'%(ex,ey,m),'        if (!TestR(pRoom, %s, %s, %s))\n            return 0;\n        break;\n'%(ex,ey,m),'        if (!TestD(pRoom, nX, nY, %d, %d, %s))\n            return 0;\n        break;\n'%(dx,dy,m),asg(dx,dy)+'        if (!TestR(pRoom, nX, nY, %s))\n            return 0;\n        break;\n'%(m)]
    return ['    case %d:\n'%n+r for r in R]
AX=dict(D=['','\n    int nX2, nY2;'],Q=forms(334,-2,-2,'0x1C0'),R=forms(528,2,4,'0x3C01'))
KEEP=lambda c:(c['Q'] in (6,7) or c['R'] in (6,7))==(c['D']==1)
HEAD=HEAD.replace('inline int GetBaseId','__forceinline int GetBaseId').replace('inline int MonsterCount','__forceinline int MonsterCount')
