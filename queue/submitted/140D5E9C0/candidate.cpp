struct Settings_0000000140D5E9C0 { char pad0[0x1C]; int nValue; };
struct Holder_0000000140D5E9C0 { void* pFirst; Settings_0000000140D5E9C0* pSettings; };
extern Holder_0000000140D5E9C0* g_0000000141998658;   // 0x0000000141998658

class Object_0000000140D5E9C0
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual bool IsReady();   // vtable slot 5
};

// 0x0000000140D5E9C0
bool sub_0000000140D5E9C0(Object_0000000140D5E9C0* pObject, int* pValue)
{
    if (!pObject->IsReady())
    {
        return false;
    }
    if (pValue)
    {
        *pValue = g_0000000141998658->pSettings->nValue;
    }
    return true;
}
