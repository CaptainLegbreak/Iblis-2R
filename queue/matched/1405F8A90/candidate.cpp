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
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct Object_1405F8A90
{
    virtual void Destroy(unsigned int nFlags);
};

// 0x00000001405F8A90
void sub_00000001405F8A90(Object_1405F8A90** ppFirst, Object_1405F8A90** ppLast)
{
    for (; ppFirst != ppLast; ++ppFirst)
    {
        Object_1405F8A90* pObject = *ppFirst;
        if (pObject)
        {
            pObject->Destroy(0);
            ((Heap*)((char*)&g_0000000141998D18))->free(pObject);
        }
    }
}
