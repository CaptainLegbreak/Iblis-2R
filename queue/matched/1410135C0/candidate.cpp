struct Unit_1410135C0;
struct Handler_1410135C0
{
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6();
    virtual void OnEvent(int nKind, Unit_1410135C0* pUnit, void* pContext);
};
struct Type_1410135C0 { char pad[0x58]; Handler_1410135C0* pHandler; };
struct Data_1410135C0 { char pad[0x10]; Type_1410135C0* pType; };
struct Unit_1410135C0 { char pad[0x98]; Data_1410135C0* pData; };

// 0x00000001410135C0
void sub_00000001410135C0(void* pContext, Unit_1410135C0* pUnit)
{
    if (pUnit)
    {
        Handler_1410135C0* pHandler = pUnit->pData->pType->pHandler;
        if (pHandler)
            pHandler->OnEvent(1, pUnit, pContext);
    }
}
