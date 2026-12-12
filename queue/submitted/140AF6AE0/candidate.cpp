// Applies the mode reported by the object's attached controller.

struct Controller
{
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual int GetMode();
};

struct Object
{
    unsigned char pad0[0x150];
    Controller* pController;
};

void sub_0000000140AF69C0(Object* pObject, int nMode);   // 0x0000000140AF69C0

// 0x0000000140AF6AE0
void sub_0000000140AF6AE0(Object* pObject)
{
    sub_0000000140AF69C0(pObject, pObject->pController->GetMode());
}
