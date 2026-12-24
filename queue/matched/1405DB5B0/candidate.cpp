struct Obj_1405DB5B0;
struct Sink_1405DB5B0 { virtual void v0(); virtual void v1(); virtual void Accept(Obj_1405DB5B0* pObj); };
struct Obj_1405DB5B0
{
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual Sink_1405DB5B0* GetSink();
};
struct Holder_1405DB5B0 { Obj_1405DB5B0* pObj; };

// 0x00000001405DB5B0
bool sub_00000001405DB5B0(Holder_1405DB5B0* pHolder)
{
    Obj_1405DB5B0* pObj = pHolder->pObj;
    pObj->GetSink()->Accept(pObj);
    return true;
}
