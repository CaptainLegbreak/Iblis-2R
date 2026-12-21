struct Obj1_140D5E210
{
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual bool v54(void* pArg);
};

struct P2_140D5E210
{
    char aPad00[8];
    int nValue;                     // 0x08
};

struct P3_140D5E210
{
    char aPad00[0xA4];
    unsigned int nFlagsA4;          // 0xA4
    unsigned int nFlagsA8;          // 0xA8
    char aPadAC[0x2C];
    void* pD8;                      // 0xD8
};

struct Root_140D5E210
{
    char aPad00[8];
    P2_140D5E210* pP2;              // 0x08
    P3_140D5E210* pP3;              // 0x10
};

struct Arg2_140D5E210
{
    Root_140D5E210* pRoot;          // 0x00
};

bool sub_0000000140D593E0(void* pArg1, Arg2_140D5E210* pArg2, int nValue);   // 0x0000000140D593E0


// 0x0000000140D5E210
bool sub_0000000140D5E210(Obj1_140D5E210* pObj, Arg2_140D5E210* pArg2, void* pArg3)
{
    if (pArg2->pRoot != nullptr && pArg2->pRoot->pP2 != nullptr && pArg2->pRoot->pP2->nValue != 0)
    {
        if (pObj->v54(pArg2))
            return false;
        P3_140D5E210* pP3 = pArg2->pRoot->pP3;
        if (pP3 == nullptr)
            return false;
        pP3->nFlagsA4 |= 0x400000;
        pP3->nFlagsA8 |= 0x400000;
        pP3->pD8 = pArg3;
        return sub_0000000140D593E0(pObj, pArg2, 0);
    }
    return false;
}
