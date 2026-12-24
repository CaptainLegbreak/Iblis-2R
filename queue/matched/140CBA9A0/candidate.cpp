// Scalar deleting destructor: destroys the object, then frees it when bit 0 is set, through the sized delete when
// bit 2 is also set and through the global heap otherwise.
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
void sub_0000000140063C80(void* pMemory, unsigned long long nSize);   // 0x0000000140063C80
// iblis: differs the sized delete takes the block and its size; this caller passes both
struct Object_140622D30;
void sub_0000000140622D30(Object_140622D30* pThis);   // 0x0000000140622D30

// 0x0000000140CBA9A0
char* sub_0000000140CBA9A0(char* pThis, unsigned int nFlags)
{
    sub_0000000140622D30((Object_140622D30*)pThis);
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((Heap*)((char*)&g_0000000141998D18))->free(pThis);
        else
            sub_0000000140063C80(pThis, 0x228);
    }
    return pThis;
}
