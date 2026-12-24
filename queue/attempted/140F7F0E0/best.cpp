float sub_0000000140F81470(void* pThis); // 0x0000000140F81470

struct Cache_140F7F0E0 { char pad[0x20]; bool bValid; float fValue; float Get(); };

// 0x0000000140F7F0E0
float Cache_140F7F0E0::Get()
{
    if (!bValid)
    {
        fValue = sub_0000000140F81470(this);
        bValid = true;
    }
    return fValue;
}
