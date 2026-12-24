struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
extern void* g_000000014165B680[];   // 0x000000014165B680

struct Buffer_14066CB00
{
    void* pData;                            // 0x00
    char aUnk08[0x10 - 0x08];
    long long nCapacity;                    // 0x10

    ~Buffer_14066CB00()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Object_14066CB00
{
    void** volatile pVtbl;
    char aMember08[0x70 - 0x08];            // 0x08, destroyed by sub_000000014066B430
    Buffer_14066CB00 tBuffer;               // 0x70
    char aUnk88[0x130 - 0x88];
    char aMember130[8];                     // 0x130, destroyed by sub_0000000140678620
};

void sub_000000014066CB60(Object_14066CB00* pThis);   // 0x000000014066CB60
struct Array_140678620;
void sub_0000000140678620(Array_140678620* pThis);   // 0x0000000140678620
struct Object_14066B430;
void sub_000000014066B430(Object_14066B430* pObject);   // 0x000000014066B430

// Destructor body: resets the object, then destroys its members in reverse order.
// 0x000000014066CB00
void sub_000000014066CB00(Object_14066CB00* pThis)
{
    pThis->pVtbl = g_000000014165B680;
    sub_000000014066CB60(pThis);
    sub_0000000140678620((Array_140678620*)pThis->aMember130);
    pThis->tBuffer.~Buffer_14066CB00();
    sub_000000014066B430((Object_14066B430*)pThis->aMember08);
}
