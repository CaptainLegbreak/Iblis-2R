struct D2Object14018B1E0Strc
{
    char pad0x00[0x128];
    unsigned int dwFlags;               // 0x128
};

// Sets flag 0x40000 on its object.
// 0x000000014018B1E0
void sub_000000014018B1E0(D2Object14018B1E0Strc* pObject)
{
    if (pObject)
    {
        pObject->dwFlags |= 0x40000;
    }
}
