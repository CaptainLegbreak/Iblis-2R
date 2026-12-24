// Hands an object's pointer at +8 to a global interface's third virtual, when both exist.

struct sub_00000001409073F0_Interface
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2(void* pValue);
};

struct sub_00000001409073F0_Object
{
    void* pUnk0x00;                                  // +0x00
    void* pValue;                                    // +0x08
};

extern sub_00000001409073F0_Interface* g_0000000141E28C98;   // 0x0000000141E28C98

// 0x00000001409073F0
void sub_00000001409073F0(sub_00000001409073F0_Object* pObject)
{
    if (g_0000000141E28C98 && pObject->pValue)
        g_0000000141E28C98->Slot2(pObject->pValue);
}
