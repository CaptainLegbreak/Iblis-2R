// Hands an object's pointer at +8 to a global interface's third virtual, when both exist.

struct sub_0000000140979E30_Interface
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2(void* pValue);
};

struct sub_0000000140979E30_Object
{
    void* pUnk0x00;                                  // +0x00
    void* pValue;                                    // +0x08
};

extern sub_0000000140979E30_Interface* g_0000000141F17F08;   // 0x0000000141F17F08

// 0x0000000140979E30
void sub_0000000140979E30(sub_0000000140979E30_Object* pObject)
{
    if (g_0000000141F17F08 && pObject->pValue)
        g_0000000141F17F08->Slot2(pObject->pValue);
}
