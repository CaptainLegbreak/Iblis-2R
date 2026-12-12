class Handler_0000000141537180
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Release(void* pObject);   // vtable slot 2
};
void sub_00000001415369E0(void* pObject);   // 0x00000001415369E0
Handler_0000000141537180** sub_0000000141536450();   // 0x0000000141536450

class Object_0000000141537180
{
public:
    ~Object_0000000141537180();
    void* pObject;
    int nMode;
    int nPad;
    char aMember[8];
};

// 0x0000000141537180
Object_0000000141537180::~Object_0000000141537180()
{
    sub_00000001415369E0(aMember);
    if (pObject && nMode == 1)
    {
        (*sub_0000000141536450())->Release(pObject);
    }
}
