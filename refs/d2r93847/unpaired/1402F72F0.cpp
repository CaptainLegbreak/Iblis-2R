 // From D2MOO's STATLIST_SetState (MIT), adapted to the x64 stat-list layout.
struct D2StatListStrc { char pad[0x20]; int dwStateNo; };
// 0x00000001402F72F0
void STATLIST_SetState(D2StatListStrc* list, int state)
{
    if (list)
        list->dwStateNo = state;
}
