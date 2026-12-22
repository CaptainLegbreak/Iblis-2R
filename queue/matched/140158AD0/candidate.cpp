struct Registry_14028B4C0;
Registry_14028B4C0* Events();   // 0x000000014028B4C0
void Notify(char* pTarget, const void* pEvent);   // 0x00000001400780C0

// 0x0000000140158AD0
void sub_0000000140158AD0()
{
    char* pOwner = ((char*)Events());
    bool bValue = false;
    Notify(pOwner + 0x568, (const void*)&bValue);
}
