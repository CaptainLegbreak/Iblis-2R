// Creates the main-memory spatial storage through the factory at +0x10 (its virtual at +0x20); logs an error
// (category 0x1427D9E98) when that fails and returns the result.

class sub_0000000140B728E0_Factory
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void* Create();                          // vtable +0x20
};

struct sub_0000000140B728E0_Object
{
    char _unk0x00[0x10];
    sub_0000000140B728E0_Factory* pFactory;          // +0x10
};

extern int g_00000001427D9E98;   // 0x00000001427D9E98
void sub_0000000140A3D710(int nLevel, int nCategory, const char* szMessage);   // 0x0000000140A3D710

// 0x0000000140B728E0
void* sub_0000000140B728E0(sub_0000000140B728E0_Object* pObject)
{
    void* pStorage = pObject->pFactory->Create();
    if (!pStorage)
    {
        sub_0000000140A3D710(3, g_00000001427D9E98, "Failed creating MainMemory spatial storage !");
    }

    return pStorage;
}
