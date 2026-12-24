// Scalar deleting destructor: destroys the object, then frees it when asked (sized when flag 4 is set).

class Heap_140186810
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

struct Owner_140186870;
void sub_0000000140186700(Owner_140186870* pObject);   // 0x0000000140186700
void sub_0000000140063C80(void* pMemory, unsigned long long nSize);   // 0x0000000140063C80
// iblis: differs the stub definition takes no parameters; this caller passes the object and its size

// 0x0000000140186810
void* sub_0000000140186810(void* pObject, unsigned int nFlags)
{
    sub_0000000140186700((Owner_140186870*)pObject);
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((Heap_140186810*)((char*)&g_0000000141998D18))->Free(pObject);
        else
            sub_0000000140063C80(pObject, 0xA88);
    }
    return pObject;
}
