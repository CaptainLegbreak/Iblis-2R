struct Object140107760
{
    char pad000[0xA8];
    void* pAttachment;                      // 0xA8
    char padB0[0x74];
    unsigned int nFlags124;                 // 0x124
    unsigned int nFlags128;                 // 0x128
};

struct Light_140087830;
void sub_0000000140087A40(Light_140087830* pLight);   // 0x0000000140087A40
void sub_000000014010EBA0(Object140107760* pObject,float delta);   // 0x000000014010EBA0
// Modern callback receives and forwards actual float delta in XMM1.

inline void MarkDead(Object140107760*u){if(u)u->nFlags124|=0x10000;}
inline void FreeLight(Object140107760*u){if(u&&u->pAttachment){sub_0000000140087A40((Light_140087830*)u->pAttachment);u->pAttachment=nullptr;}}
// Non-original direct modern finished-flag view replaces classic animation-cycle calculation; exact observed one flag read.
// Full primary Client/UNIT/Missile.cpp2801. Restores actual if(finished){mark/free}else{Common} arm; old best inverted this behavior. Both modern inputs retained.
// 0x1400F86E0
void sub_00000001400F86E0(Object140107760*u,float delta){if(u&&(u->nFlags128&0x8000000)){MarkDead(u);FreeLight(u);}else{sub_000000014010EBA0(u,delta);}}
