import sys; sys.path.insert(0,'/root/s/eq'); from fmt import *; import ovl
VAA='140FE2730'
D1,B1,D5,D6='14061D930','1408B6BB0','14061D950','1408B6BD0'
def src(view='a',mode='tmp',cont='idx',endf='tern'):
    n=[0]
    def L(ind,u1,f1,u2,f2,fmt,name,**k):
        n[0]+=1; t=str(n[0]); return link(ind,u1+':'+t,f1,u2+':'+t,f2,fmt,name,mode=mode)
    R='g_00000001416D18E0'
    b='''// Links the script functions that read an animation path at a time, for one particle and for many, to their code.
// 0x0000000%s
bool sub_0000000%s()
{
    bool bLinked = true;
    const TextView_141083170 tScope("samplerAnimPath", 15);
    for (unsigned int nWay = 0; nWay < 2; ++nWay)
    {
        const char* szEnd = nWay ? "_pCtxI" : g_00000001415F6C40;
        Binding_141083170 tBinding;
'''%(VAA,VAA)
    b+='        for (int i = 0; i < 2; ++i)\n        {\n'
    b+=L(12,D1,R+'[i].pIndexed',B1,R+'[i].pPlain','%s_float%s',R+'[i].tName.pText')
    b+=L(12,D5,R+'[i].pIntIndexed',D1,R+'[i].pIntPlain','%s_float_int%s',R+'[i].tName.pText')
    b+='        }\n'
    b+=L(8,D1,'@140FE3CF0:@',B1,'@140FE4150:@','%s_float%s',R+'[2].tName.pText')
    b+=L(8,D5,'@140FE4800:@',D1,'@140FE4C70:@','%s_float_int%s',R+'[2].tName.pText')
    R='g_0000000141D26DE0'
    b+='        for (int i = 0; i < 4; ++i)\n        {\n'
    b+=L(12,D5,R+'[i].pIndexed',D1,R+'[i].pPlain','%s_float3_float%s',R+'[i].tName.pText')
    b+=L(12,D6,R+'[i].pIntIndexed',D5,R+'[i].pIntPlain','%s_float3_float_int%s',R+'[i].tName.pText')
    b+='        }\n'
    R='g_0000000141D26C30'
    b+='        for (int i = 0; i < 9; ++i)\n        {\n'
    b+=L(12,D1,R+'[i].pIndexed',B1,R+'[i].pPlain','%s_float%s',R+'[i].tName.pText')
    b+=L(12,D5,R+'[i].pIntIndexed',D1,R+'[i].pIntPlain','%s_float_int%s',R+'[i].tName.pText')
    b+='        }\n    }\n    return bLinked;\n}\n'
    h=head(VAA,VIEW[view])+ROW+'''extern const Row_VA g_00000001416D18E0[3];   // 0x00000001416D18E0
extern Row_VA g_0000000141D26DE0[4];   // 0x0000000141D26DE0
extern Row_VA g_0000000141D26C30[9];   // 0x0000000141D26C30
'''.replace('VA',VAA)
    p,b=ovl.resolve(b)
    return (h+p+'\n'+b).replace('Text_VA','Text_'+VAA)
if __name__=='__main__':
    a=dict(x.split('=') for x in sys.argv[1:]); print(src(**a),end='')
