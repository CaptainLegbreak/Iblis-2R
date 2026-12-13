// Move-constructs the object: copies the first word, runs the base routine on +0x08, then takes over the fields at
// +0x08..+0x24 and clears the source's pointers at +0x10 and +0x18.
void sub_0000000140085E30(char* pThis);   // 0x0000000140085E30
// iblis: differs base routine, only this is passed

struct Object_14057D390
{
    void* p0;                // 0x00
    void* p8;                // 0x08
    void* p10;               // 0x10
    void* p18;               // 0x18
    int n20;                 // 0x20
};

// 0x000000014057D390
Object_14057D390* sub_000000014057D390(Object_14057D390* pThis, Object_14057D390* pFrom)
{
    pThis->p0 = pFrom->p0;
    sub_0000000140085E30((char*)&pThis->p8);
    pThis->p8 = pFrom->p8;
    pThis->n20 = pFrom->n20;
    pThis->p18 = pFrom->p18;
    pThis->p10 = pFrom->p10;
    pFrom->p18 = 0;
    pFrom->p10 = 0;
    return pThis;
}
