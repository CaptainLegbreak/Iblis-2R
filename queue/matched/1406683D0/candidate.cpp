// Deletes every object in a range of owned pointers: runs its virtual destructor, then frees it on the global heap.
class Heap
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void free(void* p);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

struct Object_1406683D0
{
    virtual void Destroy(unsigned int nFlags);
};

// 0x00000001406683D0
void sub_00000001406683D0(Object_1406683D0** ppFirst, Object_1406683D0** ppLast)
{
    for (; ppFirst != ppLast; ++ppFirst)
    {
        Object_1406683D0* pObject = *ppFirst;
        if (pObject)
        {
            pObject->Destroy(0);
            ((Heap*)((char*)&g_0000000141A87F18))->free(pObject);
        }
    }
}
