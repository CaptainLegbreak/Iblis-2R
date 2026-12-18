// 0x14163A070's value rounded to the nearest integer (adds 0.5 and truncates).

double sub_000000014163A070(void* pObject, int nValue);   // 0x000000014163A070

// 0x000000014163A160
long long sub_000000014163A160(void* pObject)
{
    return (long long)(sub_000000014163A070(pObject, 0) + 0.5);
}
