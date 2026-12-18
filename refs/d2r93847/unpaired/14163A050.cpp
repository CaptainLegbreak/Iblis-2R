// The double 0x14163A070 returns, narrowed to float.

double sub_000000014163A070(void* pObject);   // 0x000000014163A070

// 0x000000014163A050
float sub_000000014163A050(void* pObject)
{
    return static_cast<float>(sub_000000014163A070(pObject));
}
