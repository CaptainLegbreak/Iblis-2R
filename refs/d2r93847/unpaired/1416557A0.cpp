// 16-byte aligned allocation: allocates 0x17 more bytes, aligns up and keeps the raw pointer just below the
// returned block. Written from the disassembly.

void* sub_00000001412F0DFC(unsigned long long nSize);   // 0x00000001412F0DFC

// 0x00000001416557A0
void* sub_00000001416557A0(unsigned long long nSize)
{
    void* pRaw = sub_00000001412F0DFC(nSize + 0x17);
    if (pRaw)
    {
        void** pAligned = reinterpret_cast<void**>((reinterpret_cast<unsigned long long>(pRaw) + 0x17) & ~0xFull);
        pAligned[-1] = pRaw;
        return pAligned;
    }

    return pRaw;
}
