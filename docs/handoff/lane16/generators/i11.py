import itertools,sys; sys.path.insert(0,'/root/s/tx'); import i7,i5
def gen():
    d=dict(i7.e3())
    TD='''        if (p && p->Drop())
            p->Delete();
    }
    Ref_140772180 sub_0000000140774D90'''
    RD='''    __forceinline ~Raw_140772180()
    {
        if (p)
            p->Release();
    }
'''
    FR='''{
            p->Destroy(0);
            if (g_0000000141CF8068)
                g_0000000141CF8068(p, 0);
            else
                sub_0000000140771F10(p, 0);
        }
'''
    forms=['        if (p && p->Drop())\n            p->Delete();\n','        if (p && p->nRefs-- == 1)\n            p->Delete();\n','        if (p && p->nRefs-- == 1)\n        '+FR,'        if (p)\n        {\n            if (p->nRefs-- == 1)\n                p->Delete();\n        }\n',
           '        if (p)\n            p->Release();\n','        Shared_00000001405A5060* pOld = p;\n        if (pOld)\n            pOld->Release();\n','        Shared_00000001405A5060* pOld = p;\n        if (pOld && pOld->nRefs-- == 1)\n            p->Delete();\n']
    for k in('010','011','012'):
        s=d[k]; assert TD in s and RD in s
        REFD='    __forceinline ~Ref_140772180()\n    {\n'+i5.OLDD
        assert REFD in s
        for (ti,t),(ri,r),(fi,f) in itertools.product(enumerate(forms),enumerate(forms),enumerate(forms[1:6:2]+forms[4:5])):
            x=s.replace(TD,t+'    }\n    Ref_140772180 sub_0000000140774D90').replace(RD,RD.replace(i5.OLDD,r)).replace(REFD,'    __forceinline ~Ref_140772180()\n    {\n'+f)
            yield k+'%d%d%d'%(ti,ri,fi),x
