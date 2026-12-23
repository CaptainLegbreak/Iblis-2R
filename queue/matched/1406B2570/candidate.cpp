struct Vector_1406B2570
{
    float fX;                       // 0x00
    float fY;                       // 0x04
    float fZ;                       // 0x08
    float fW;                       // 0x0C
};

struct Body_1406B2570
{
    char pad_0000[0x5C8];           // 0x000
    unsigned char b5C8;             // 0x5C8
};

class Object_1406B2570
{
public:
    virtual void vfunc0();  virtual void vfunc1();  virtual void vfunc2();  virtual void vfunc3();
    virtual void vfunc4();  virtual void vfunc5();  virtual void vfunc6();  virtual void vfunc7();
    virtual void vfunc8();  virtual void vfunc9();  virtual void vfunc10(); virtual void vfunc11();
    virtual void vfunc12(); virtual void vfunc13(); virtual void vfunc14();
    virtual void Apply(Vector_1406B2570 vValue, unsigned char bFlag);

    char pad_0008[0xB8];            // 0x08
    Body_1406B2570* pBody;          // 0xC0
};

struct Owner_6B2930;
void sub_00000001406B2930(Owner_6B2930* owner);   // 0x00000001406B2930

// 0x00000001406B2570
void sub_00000001406B2570(Object_1406B2570* pObject, const Vector_1406B2570* pValue)
{
    if (!pObject->pBody)
    {
        sub_00000001406B2930((Owner_6B2930*)pObject);
        if (!pObject->pBody)
        {
            return;
        }
    }
    pObject->Apply(*pValue, pObject->pBody->b5C8);
}
