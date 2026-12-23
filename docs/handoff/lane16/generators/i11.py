import itertools,sys; sys.path.insert(0,'/root/s/tx'); import i7,i5
def gen():
    d=dict(i7.e3())
    TD='''        if (p && p->Drop())
            p->Delete();
    }
    Ref_1407E32A0 sub_00000001407E5EB0'''
    RD='''    __forceinline ~Raw_1407E32A0()
    {
        if (p)
            p->Release();
    }
'''
    FR='''{
            p->Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(p, 0);
            else
                sub_00000001407E3030(p, 0);
        }
'''
    forms=['        if (p && p->Drop())\n            p->Delete();\n','        if (p && p->nRefs-- == 1)\n            p->Delete();\n','        if (p && p->nRefs-- == 1)\n        '+FR,'        if (p)\n        {\n            if (p->nRefs-- == 1)\n                p->Delete();\n        }\n',
           '        if (p)\n            p->Release();\n','        Shared_0000000140614050* pOld = p;\n        if (pOld)\n            pOld->Release();\n','        Shared_0000000140614050* pOld = p;\n        if (pOld && pOld->nRefs-- == 1)\n            p->Delete();\n']
    for k in('010','011','012'):
        s=d[k]; assert TD in s and RD in s
        REFD='    __forceinline ~Ref_1407E32A0()\n    {\n'+i5.OLDD
        assert REFD in s
        for (ti,t),(ri,r),(fi,f) in itertools.product(enumerate(forms),enumerate(forms),enumerate(forms[1:6:2]+forms[4:5])):
            x=s.replace(TD,t+'    }\n    Ref_1407E32A0 sub_00000001407E5EB0').replace(RD,RD.replace(i5.OLDD,r)).replace(REFD,'    __forceinline ~Ref_1407E32A0()\n    {\n'+f)
            yield k+'%d%d%d'%(ti,ri,fi),x
