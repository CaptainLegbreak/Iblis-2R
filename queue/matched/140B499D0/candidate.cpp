void sub_0000000140B35D70(void* pTarget, void* pValue);   // 0x0000000140B35D70

// 0x0000000140B499D0
void sub_0000000140B499D0(char* pThis)
{
    if (*(unsigned char*)(pThis + 0x48) != 4)
    {
        void* pValue = *(void**)(pThis + 0x2E0);
        if (pValue)
            sub_0000000140B35D70(*(char**)(pThis + 0x10) + 0x450, pValue);
    }
}
