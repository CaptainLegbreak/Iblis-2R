struct Unit_140F8F2F0;
struct Handler_140F8F2F0
{
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6();
    virtual void OnEvent(int nKind, Unit_140F8F2F0* pUnit, void* pContext);
};
struct Type_140F8F2F0 { char pad[0x58]; Handler_140F8F2F0* pHandler; };
struct Data_140F8F2F0 { char pad[0x10]; Type_140F8F2F0* pType; };
struct Unit_140F8F2F0 { char pad[0x98]; Data_140F8F2F0* pData; };

// 0x0000000140F8F2F0
void sub_0000000140F8F2F0(void* pContext, Unit_140F8F2F0* pUnit)
{
    if (pUnit)
    {
        Handler_140F8F2F0* pHandler = pUnit->pData->pType->pHandler;
        if (pHandler)
            pHandler->OnEvent(1, pUnit, pContext);
    }
}
