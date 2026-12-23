struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
extern void* g_0000000141748270[];   // 0x0000000141748270

struct Buffer_1406DC730
{
    void* pData;                            // 0x00
    char aUnk08[0x10 - 0x08];
    long long nCapacity;                    // 0x10

    ~Buffer_1406DC730()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Object_1406DC730
{
    void** volatile pVtbl;
    char aMember08[0x70 - 0x08];            // 0x08, destroyed by sub_00000001406DB060
    Buffer_1406DC730 tBuffer;               // 0x70
    char aUnk88[0x130 - 0x88];
    char aMember130[8];                     // 0x130, destroyed by sub_00000001406E8250
};

void sub_00000001406DC790(Object_1406DC730* pThis);   // 0x00000001406DC790
struct Array_1406E8250;
void sub_00000001406E8250(Array_1406E8250* pThis);   // 0x00000001406E8250
struct Object_1406DB060;
void sub_00000001406DB060(Object_1406DB060* pObject);   // 0x00000001406DB060

// Destructor body: resets the object, then destroys its members in reverse order.
// 0x00000001406DC730
void sub_00000001406DC730(Object_1406DC730* pThis)
{
    pThis->pVtbl = g_0000000141748270;
    sub_00000001406DC790(pThis);
    sub_00000001406E8250((Array_1406E8250*)pThis->aMember130);
    pThis->tBuffer.~Buffer_1406DC730();
    sub_00000001406DB060((Object_1406DB060*)pThis->aMember08);
}
