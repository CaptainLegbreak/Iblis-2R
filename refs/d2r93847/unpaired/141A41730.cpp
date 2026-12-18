// Runs 0x141A41CE0 on the pointer the object keeps at +0x08 and reports success.

struct sub_0000000141A41730_Object
{
    void* pVTable;                                   // +0x00
    void* pTarget;                                   // +0x08
};

void sub_0000000141A41CE0(void* pTarget);   // 0x0000000141A41CE0

// 0x0000000141A41730
bool sub_0000000141A41730(sub_0000000141A41730_Object* pObject)
{
    sub_0000000141A41CE0(pObject->pTarget);
    return true;
}
