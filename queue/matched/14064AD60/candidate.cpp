struct Obj_14064AD60;
struct Sink_14064AD60 { virtual void v0(); virtual void v1(); virtual void Accept(Obj_14064AD60* pObj); };
struct Obj_14064AD60
{
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual Sink_14064AD60* GetSink();
};
struct Holder_14064AD60 { Obj_14064AD60* pObj; };

// 0x000000014064AD60
bool sub_000000014064AD60(Holder_14064AD60* pHolder)
{
    Obj_14064AD60* pObj = pHolder->pObj;
    pObj->GetSink()->Accept(pObj);
    return true;
}
