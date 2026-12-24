// Scalar deleting destructor: destroys the object, then frees it when asked (sized when flag 4 is set).

class Heap_1405E80C0
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* pMemory);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct Object_1405E8060;
void sub_00000001405E8060(Object_1405E8060* pObject);   // 0x00000001405E8060
void sub_0000000140063C80(void* pMemory, unsigned long long nSize);   // 0x0000000140063C80
// iblis: differs the stub definition takes no parameters; this caller passes the object and its size

// 0x00000001405E80C0
void* sub_00000001405E80C0(void* pObject, unsigned int nFlags)
{
    sub_00000001405E8060((Object_1405E8060*)pObject);
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((Heap_1405E80C0*)((char*)&g_0000000141998D18))->Free(pObject);
        else
            sub_0000000140063C80(pObject, 0xD0);
    }
    return pObject;
}
