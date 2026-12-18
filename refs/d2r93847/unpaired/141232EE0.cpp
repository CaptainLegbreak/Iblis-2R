// Fills a 16-byte UUID with random bytes (0x141239F60) and stamps it as version 4, variant 1 (RFC 4122); false when
// the random source fails.

struct sub_0000000141232EE0_Uuid
{
    unsigned char aBytes[16];
};

bool sub_0000000141239F60(void* pBuffer, unsigned long long nSize);   // 0x0000000141239F60

// 0x0000000141232EE0
bool sub_0000000141232EE0(sub_0000000141232EE0_Uuid* pUuid)
{
    if (!sub_0000000141239F60(pUuid, 16))
    {
        return false;
    }

    pUuid->aBytes[6] = (pUuid->aBytes[6] & 0x0F) | 0x40;
    pUuid->aBytes[8] = (pUuid->aBytes[8] & 0x3F) | 0x80;
    return true;
}
