// Source/D2Render/render_components.cpp
// Releases the held render object: 0x140F6A020 on it, then 0x140E1FB40 on the settings block with the slot, and
// clears the slot. Written from the disassembly.

void sub_0000000140F6A020(void* pObject);   // 0x0000000140F6A020
unsigned char* sub_0000000140E21140();   // 0x0000000140E21140
void sub_0000000140E1FB40(void* pThis, void** ppObject);   // 0x0000000140E1FB40

// 0x0000000140EEA8B0
void sub_0000000140EEA8B0(void** ppObject)
{
    sub_0000000140F6A020(*ppObject);
    unsigned char* pBlock = sub_0000000140E21140();
    sub_0000000140E1FB40(pBlock, ppObject);
    *ppObject = nullptr;
}
