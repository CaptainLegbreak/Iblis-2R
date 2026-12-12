struct Iface_140A5D790 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(void* pValue); };
struct Arg_140A5D790 { char pad[0x30]; void* pValue; };
struct Obj_140A5D790 { char pad[0x10]; Iface_140A5D790* pTarget; };

// 0x0000000140A5D790
void sub_0000000140A5D790(Obj_140A5D790* pThis, Arg_140A5D790* pArg)
{
    pThis->pTarget->v27(pArg->pValue);
}
