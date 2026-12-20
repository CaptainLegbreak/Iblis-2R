// Move-constructs in place: copies the flag and the two 16-byte-aligned blocks, and takes over the four-pointer buffer,
// leaving the source's buffer empty.
struct __declspec(align(16)) BlockA_000000014057CDD0
{
    float a[28];                        // 0x70 bytes
};

struct __declspec(align(16)) BlockB_000000014057CDD0
{
    float a[12];                        // 0x30 bytes
};

struct Buffer_000000014057CDD0
{
    void* p00;
    void* p08;
    void* p10;
    void* p18;
};

struct Object_000000014057CDD0
{
    bool bFlag;                         // 0x00
    BlockA_000000014057CDD0 tA;         // 0x10
    BlockB_000000014057CDD0 tB;         // 0x80
    Buffer_000000014057CDD0 tBuffer;    // 0xB0
};

// 0x000000014057CDD0
Object_000000014057CDD0* sub_000000014057CDD0(Object_000000014057CDD0* pThis, Object_000000014057CDD0* pOther)
{
    pThis->bFlag = pOther->bFlag;
    pThis->tA = pOther->tA;
    pThis->tB = pOther->tB;
    pThis->tBuffer.p00 = pOther->tBuffer.p00;
    pOther->tBuffer.p00 = 0;
    pThis->tBuffer.p08 = pOther->tBuffer.p08;
    pThis->tBuffer.p10 = pOther->tBuffer.p10;
    pOther->tBuffer.p08 = 0;
    pOther->tBuffer.p10 = 0;
    pThis->tBuffer.p18 = pOther->tBuffer.p18;
    pOther->tBuffer.p18 = 0;
    return pThis;
}
