// D2R-only: a byte buffer that owns a block of the size it is given. Written from the disassembly.

void* operator new(unsigned long long nSize);   // 0x000000014123AFD0

struct Unk_14128E9A0
{
    unsigned long long nSize;   // +0x00
    void* pData;                // +0x08

    Unk_14128E9A0(unsigned long long nBytes);
};

// 0x000000014128E9A0
Unk_14128E9A0::Unk_14128E9A0(unsigned long long nBytes)
    : nSize(nBytes), pData(nullptr)
{
    pData = operator new(nBytes);
}
