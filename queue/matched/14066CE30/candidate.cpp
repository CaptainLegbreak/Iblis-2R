struct Registry_1407B78F0;
void sub_000000014066CE60(Registry_1407B78F0* pRegistry, unsigned int nEntity);   // 0x000000014066CE60
void sub_00000001404EDD80(Registry_1407B78F0* pRegistry, unsigned int nEntity);   // 0x00000001404EDD80

// 0x000000014066CE30
void sub_000000014066CE30(void* p, int n)
{
    sub_000000014066CE60((Registry_1407B78F0*)p, n);
    sub_00000001404EDD80((Registry_1407B78F0*)p, n);
}
