// The id 0x14099E0C0 gives for the held object when 0x14099E200 accepts it, else 0xFFFFF. Written from the
// disassembly.

bool sub_000000014099E200(void* pObject);   // 0x000000014099E200
int* sub_000000014099E0C0(void* pObject);   // 0x000000014099E0C0

// 0x00000001407EE380
int sub_00000001407EE380(void** ppObject)
{
    if (sub_000000014099E200(*ppObject))
        return *sub_000000014099E0C0(*ppObject);
    return 0xFFFFF;
}
