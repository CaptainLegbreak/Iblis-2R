struct IdentityHashTable_C9A10 { char aPad[0x18]; float fRate; };

void sub_000000014037DD60(IdentityHashTable_C9A10* pMap, unsigned long long nRequested);   // 0x000000014037DD60

// 0x000000014074BF80
void sub_000000014074BF80(IdentityHashTable_C9A10* pObject, unsigned __int64 nValue)
{
    sub_000000014037DD60(pObject, (unsigned __int64)((float)nValue / pObject->fRate + 0.5f));
}
