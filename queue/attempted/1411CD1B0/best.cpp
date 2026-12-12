struct Unknown_1411CD1B0
{
    void* pNode;
    unsigned char* Serialize(unsigned char* pTarget);   // 0x0000000140A6CCA0
};

unsigned char* sub_0000000140719C70(int nField, int nValue, unsigned char* pTarget);   // 0x0000000140719C70

class Message_1411CD1B0
{
public:
    void* pVtbl;                // 0x00
    Unknown_1411CD1B0 tUnknown;        // 0x08
    unsigned int nHasBits;      // 0x10
    int nValue;                 // 0x18

    unsigned char* sub_00000001411CD1B0(unsigned char* pTarget);
};

// Writes field 1 when present, then any unknown fields.
// 0x00000001411CD1B0
unsigned char* Message_1411CD1B0::sub_00000001411CD1B0(unsigned char* pTarget)
{
    if (nHasBits & 1)
        pTarget = sub_0000000140719C70(1, nValue, pTarget);
    if (tUnknown.pNode && ((void**)tUnknown.pNode)[1])
        return tUnknown.Serialize(pTarget);
    return pTarget;
}
