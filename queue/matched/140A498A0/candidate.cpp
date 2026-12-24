bool sub_0000000140A47560(void* p1, void* p2);   // 0x0000000140A47560
// iblis: differs its autogen declaration says void(); callers use the bool it returns in al

// 0x0000000140A498A0
bool sub_0000000140A498A0(void* p1, void* p2)
{
    if (p1 == p2)
        return true;
    if (p1 && p2)
        return sub_0000000140A47560(p1, p2);
    return false;
}
