float sub_0000000141005740(void* pThis); // 0x0000000141005740

struct Cache_1410033B0 { char pad[0x20]; bool bValid; float fValue; float Get(); };

// 0x00000001410033B0
float Cache_1410033B0::Get()
{
    if (!bValid)
    {
        fValue = sub_0000000141005740(this);
        bValid = true;
    }
    return fValue;
}
