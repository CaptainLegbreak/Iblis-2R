// Passes the pointer at +0x00 and the object itself to sub_00000001406FA3B0.

struct sub_00000001406F6DC0_Object
{
    void* pOwner;                   // +0x00
};

void sub_00000001406FA3B0(void* pOwner, sub_00000001406F6DC0_Object* pObject);   // 0x00000001406FA3B0

// 0x00000001406F6DC0
void sub_00000001406F6DC0(sub_00000001406F6DC0_Object* pObject)
{
    return sub_00000001406FA3B0(pObject->pOwner, pObject);
}
