// Scalar deleting destructor: sets the vtable, runs the base destructor, then frees the object when asked (sized when flag 4 is set).

class Heap_140186550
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
extern void* g_0000000141633910[];   // 0x0000000141633910

struct Object_00000001405F7690;
struct Object_00000001405F7690
{
    ~Object_00000001405F7690();   // 0x00000001405F7690
};
void sub_0000000140063C80(void* pMemory, unsigned long long nSize);   // 0x0000000140063C80
// iblis: differs the stub definition takes no parameters; this caller passes the object and its size

// 0x0000000140186550
void* sub_0000000140186550(void* pObject, unsigned int nFlags)
{
    *(void***)pObject = g_0000000141633910;
    ((Object_00000001405F7690*)pObject)->~Object_00000001405F7690();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((Heap_140186550*)((char*)&g_0000000141998D18))->Free(pObject);
        else
            sub_0000000140063C80(pObject, 0x108);
    }
    return pObject;
}
