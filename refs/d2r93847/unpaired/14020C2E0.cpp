// The member at +0x58 when 0x1400DA720 accepts the object, else the one at +0x3C; null without an object. Written
// from the disassembly.

bool sub_00000001400DA720(void* pObject);   // 0x00000001400DA720

// 0x000000014020C2E0
void* sub_000000014020C2E0(unsigned char* pObject)
{
    if (pObject)
    {
        if (sub_00000001400DA720(pObject))
            return pObject + 0x58;
        return pObject + 0x3C;
    }

    return nullptr;
}
