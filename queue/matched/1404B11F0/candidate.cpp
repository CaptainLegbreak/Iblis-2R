// Dispatches a packed handle (table index in the low four bits, id above) to its table's handler.

struct Table;
struct Owner_140589D90;
void sub_0000000140589D90(Owner_140589D90* pOwner, short nHandle);   // 0x0000000140589D90
extern Table* g_0000000141D26F10[16];   // 0x0000000141D26F10

// 0x00000001404B11F0
void sub_00000001404B11F0(unsigned int* pHandle)
{
    if (*pHandle >> 4)
    {
        sub_0000000140589D90((Owner_140589D90*)(g_0000000141D26F10[*pHandle & 0xF]), (unsigned short)(*pHandle >> 4));
    }
}
