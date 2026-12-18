// D2R-only: looks the entry up through the virtual at +0x10 and, when found, applies the value to it. Written from
// the disassembly.

struct Unk_1417F6800
{
    virtual void V00(); virtual void V01();
    virtual void* Find(void* pKey);   // +0x10
};

void sub_00000001417F0080(void* pEntry, void* pValue);   // 0x00000001417F0080

// 0x00000001417F6800
void sub_00000001417F6800(Unk_1417F6800* pThis, void* pKey, void* pValue)
{
    if (void* pEntry = pThis->Find(pKey))
    {
        sub_00000001417F0080(pEntry, pValue);
    }
}
