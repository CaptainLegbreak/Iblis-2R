// Refreshes the object's list when its state check passes; always succeeds.

struct List;
struct Object
{
    unsigned char pad0[0x158];
    unsigned char aList[1];
};

bool sub_0000000140F8E4C0(Object* pObject);   // 0x0000000140F8E4C0
void sub_00000001407F3520(void* pList);   // 0x00000001407F3520

// 0x0000000140F8E250
bool sub_0000000140F8E250(Object* pObject)
{
    if (sub_0000000140F8E4C0(pObject))
    {
        sub_00000001407F3520(pObject->aList);
    }
    return true;
}
