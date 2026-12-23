// argument 11 of sub_00000001402CDA70 (counting this, where there is one): never read, so the link dropped it, and what the original passed isn't known; the 0 stands for it
struct Unit;
struct Property_1402CDA70
{
    int property;                           // 0x00
    int parameter;                          // 0x04
    int min;                                // 0x08
    int max;                                // 0x0C
};
int sub_00000001402CDA70(unsigned char version, int type, Unit* owner, Unit* item, const Property_1402CDA70* property, int stat, int negate, int force, int state, int flags, int unused);   // 0x00000001402CDA70

// Property function: rolls the property's value for the item and adds it to the stat.
// 0x00000001402CDEE0
int sub_00000001402CDEE0(unsigned char version, int type, Unit* owner, Unit* item, const Property_1402CDA70* property, int stat, int negate, int state, int flags)
{
    return sub_00000001402CDA70(version, type, owner, item, property, stat, negate, 0, state, flags, 0);
}
