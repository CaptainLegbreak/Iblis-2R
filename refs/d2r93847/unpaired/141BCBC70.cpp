// The value 0x141BCD100 reads from entry nIndex of the 0x20-byte entries at +0x40..+0x48; the default when the index
// is out of range. Written from the disassembly.

struct sub_0000000141BCBC70_Entry
{
    unsigned char aData[0x20];
};

struct sub_0000000141BCBC70_Object
{
    char _unk0x00[0x40];
    sub_0000000141BCBC70_Entry* pBegin;              // +0x40
    sub_0000000141BCBC70_Entry* pEnd;                // +0x48
};

unsigned int sub_0000000141BCD100(sub_0000000141BCBC70_Entry* pEntry);   // 0x0000000141BCD100

// 0x0000000141BCBC70
unsigned long long sub_0000000141BCBC70(sub_0000000141BCBC70_Object* pObject, unsigned long long nIndex, unsigned long long nDefault)
{
    if (nIndex >= static_cast<unsigned long long>(pObject->pEnd - pObject->pBegin))
    {
        return nDefault;
    }

    return sub_0000000141BCD100(&pObject->pBegin[nIndex]);
}
