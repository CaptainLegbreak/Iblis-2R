// Scalar deleting destructor: sets the vtable, runs the base destructor, then frees the object when asked (sized when flag 4 is set).

class Heap_1401AFC40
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
extern void* g_0000000141635278[];   // 0x0000000141635278

void sub_00000001401865C0(void* pObject);   // 0x00000001401865C0
void sub_0000000140063C80(void* pMemory, unsigned long long nSize);   // 0x0000000140063C80
// iblis: differs the stub definition takes no parameters; this caller passes the object and its size

// 0x00000001401AFC40
void* sub_00000001401AFC40(void* pObject, unsigned int nFlags)
{
    *(void***)pObject = g_0000000141635278;
    sub_00000001401865C0(pObject);
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((Heap_1401AFC40*)((char*)&g_0000000141998D18))->Free(pObject);
        else
            sub_0000000140063C80(pObject, 0x1A8);
    }
    return pObject;
}
