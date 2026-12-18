// Releases the held object (0x141150C40) and clears the pointer, when there is one.

void sub_0000000141150C40(void* pObject);   // 0x0000000141150C40

// 0x00000001409FFF80
void sub_00000001409FFF80(void** ppObject)
{
    if (*ppObject)
    {
        sub_0000000141150C40(*ppObject);
        *ppObject = nullptr;
    }
}
