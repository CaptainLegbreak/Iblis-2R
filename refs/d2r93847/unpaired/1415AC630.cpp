// FMOD (fmod4) OS wrapper: releases the section; 37 (invalid parameter) for an invalid handle, else 0 (FMOD_OK).

void sub_00000001415E2510(void* hSection);   // 0x00000001415E2510

// 0x00000001415AC630
int sub_00000001415AC630(void* hSection)
{
    if (hSection == (void*)-1)
    {
        return 37;
    }

    sub_00000001415E2510(hSection);
    return 0;
}
