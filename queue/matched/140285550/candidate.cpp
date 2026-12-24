// argument 11 of sub_0000000140284210 (counting this, where there is one): never read, so the link dropped it, and what the original passed isn't known; the 0 stands for it
struct Unit;
struct Property_140284210
{
    int property;                           // 0x00
    int parameter;                          // 0x04
    int min;                                // 0x08
    int max;                                // 0x0C
};
int sub_0000000140284210(unsigned char version, int type, Unit* owner, Unit* item, const Property_140284210* property, int stat, int negate, int force, int state, int flags, int unused);   // 0x0000000140284210

// Property function: rolls the property's value into stat 0x7F and answers the stat it was asked for.
// 0x0000000140285550
int sub_0000000140285550(unsigned char version, int type, Unit* owner, Unit* item, const Property_140284210* property, int stat, int negate, int state, int flags)
{
    sub_0000000140284210(version, type, owner, item, property, 0x7F, negate, 0, state, flags, 0);
    return stat;
}
