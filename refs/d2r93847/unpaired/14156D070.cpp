// Runs 0x1408567F0 on the object, then the second virtual function of the object embedded at +0x558.

struct sub_000000014156D070_Inner
{
    virtual void Virtual0();
    virtual void Virtual1();
};

struct sub_000000014156D070_Object
{
    char _unk0x000[0x558];
    sub_000000014156D070_Inner tInner;               // +0x558
};

void sub_00000001408567F0(sub_000000014156D070_Object* pObject);   // 0x00000001408567F0

// 0x000000014156D070
void sub_000000014156D070(sub_000000014156D070_Object* pObject)
{
    sub_00000001408567F0(pObject);
    pObject->tInner.Virtual1();
}
