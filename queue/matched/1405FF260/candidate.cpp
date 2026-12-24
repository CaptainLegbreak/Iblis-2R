// Scalar deleting destructor: destroys the 8-element member array and base, then frees the object when asked.

class Heap_1405FF260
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

void sub_0000000140063C80(void* pMemory, unsigned long long nSize);   // 0x0000000140063C80
// iblis: differs the stub definition takes no parameters; this caller passes the object and its size

struct Base_1405FF260
{
    char aPad[0x680];
    ~Base_1405FF260();   // 0x00000001405FF300
};

struct Elem_1405FF260
{
    char aPad[0x230];
    ~Elem_1405FF260();   // 0x0000000140186690
};

struct Obj_1405FF260 : Base_1405FF260
{
    Elem_1405FF260 aItems[8];
    char aTail[0x20];
};

// 0x00000001405FF260
void* sub_00000001405FF260(Obj_1405FF260* pObject, unsigned int nFlags)
{
    pObject->~Obj_1405FF260();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((Heap_1405FF260*)((char*)&g_0000000141998D18))->Free(pObject);
        else
            sub_0000000140063C80(pObject, 0x1820);
    }
    return pObject;
}
