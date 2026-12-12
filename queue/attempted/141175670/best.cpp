struct Unknown_141175670
{
    void* pNode;
    unsigned char* Serialize(unsigned char* pTarget);   // 0x0000000140A6CCA0
};

unsigned char* sub_0000000140A6C720(int nField, int nValue, unsigned char* pTarget);   // 0x0000000140A6C720

class Message_141175670
{
public:
    void* pVtbl;                // 0x00
    Unknown_141175670 tUnknown;        // 0x08
    unsigned int nHasBits;      // 0x10
    int nValue;                 // 0x18

    unsigned char* sub_0000000141175670(unsigned char* pTarget);
};

// Writes field 1 when present, then any unknown fields.
// 0x0000000141175670
unsigned char* Message_141175670::sub_0000000141175670(unsigned char* pTarget)
{
    if (nHasBits & 1)
        pTarget = sub_0000000140A6C720(1, nValue, pTarget);
    if (tUnknown.pNode && ((void**)tUnknown.pNode)[1])
        return tUnknown.Serialize(pTarget);
    return pTarget;
}
