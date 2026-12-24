struct Registry_140244490;
Registry_140244490* Events();   // 0x0000000140244490
void Notify(char* pTarget, const void* pEvent);   // 0x000000014006E4A0

// 0x000000014012DAC0
void sub_000000014012DAC0()
{
    char* pOwner = ((char*)Events());
    bool bValue = false;
    Notify(pOwner + 0x568, (const void*)&bValue);
}
