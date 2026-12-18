// The address past the header of the block at +0x08: the block plus the 16-bit header size 0x141A6A9B0 reads from
// it; null without an object or a block. Written from the disassembly.

struct sub_0000000141A67600_Object
{
    void* p00;                                       // +0x00
    unsigned char* pBlock;                           // +0x08
};

unsigned short sub_0000000141A6A9B0(unsigned char* pBlock);   // 0x0000000141A6A9B0

// 0x0000000141A67600
unsigned char* sub_0000000141A67600(sub_0000000141A67600_Object* pObject)
{
    if (!pObject || !pObject->pBlock)
    {
        return nullptr;
    }

    return pObject->pBlock + sub_0000000141A6A9B0(pObject->pBlock);
}
