// Refreshes the object's list when its state check passes; always succeeds.

struct List;
struct Object
{
    unsigned char pad0[0x158];
    unsigned char aList[1];
};

bool sub_0000000140F0A190(Object* pObject);   // 0x0000000140F0A190
void sub_0000000140782400(void* pList);   // 0x0000000140782400

// 0x0000000140F09F20
bool sub_0000000140F09F20(Object* pObject)
{
    if (sub_0000000140F0A190(pObject))
    {
        sub_0000000140782400(pObject->aList);
    }
    return true;
}
