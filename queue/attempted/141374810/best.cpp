struct Handler_0000000141374810
{
    virtual void Slot0();
    virtual void Begin(int nFlags);
    virtual void Commit();
};

struct Owner_0000000141374810
{
    void* pUnknown;                       // 0x00
    Handler_0000000141374810* pHandler;   // 0x08
    char aPad[0x90];
    void* pValue;                         // 0xA0
    void SetValue(void* pNewValue);
};

// 0x0000000141374810
void Owner_0000000141374810::SetValue(void* pNewValue)
{
    Handler_0000000141374810& handler = *pHandler;
    handler.Begin(0);
    pValue = pNewValue;
    handler.Commit();
}
