// 0x0000000140375F80  Source/D2Common/Items/Items.cpp
// True when the byte at the record's start sets no bit in either of two masks.

extern const unsigned int gInTownMask; // 0x0000000141D996D8
extern const unsigned int gLesserUndeadClassMask; // 0x0000000141D996DC

// 0x0000000140375F80
bool sub_0000000140375F80_CheckMasks(unsigned char* pRecord)
{
    if (gInTownMask & pRecord[0])
    {
        return false;
    }

    if (gLesserUndeadClassMask & pRecord[0])
    {
        return false;
    }

    return true;
}
