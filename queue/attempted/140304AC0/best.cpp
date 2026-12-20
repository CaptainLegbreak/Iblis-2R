// Full primary OutWild229 MarkVertexDirections, with complete source helpers85/104/119. ExactAct1Outdoor567 independently proves oneLevel argument.
using U64=unsigned long long;struct Vertex{int x,y;unsigned char direction;unsigned flags;Vertex*next;};struct Grid{int x,y,width,height,flags;U64*cells;int*rows;};struct Outdoor{unsigned flags;Grid grids[4];int width,count,gridWidth,gridHeight;Vertex*vertex;};struct Level{char prefix[0x18];Outdoor*out;};
// Defined same-field Vertex projection of the source OutRect prefix view: bounds is the same next pointer and flags-byte queries consume only bit0. No alternate-object alias dereference is needed.
// The actual OutRect source member is unsigned char at offsetC; use legal object-representation byte access to that same Vertex flags byte, not a different typed-object alias.
inline unsigned char FlagByte(const Vertex*v){return *reinterpret_cast<const unsigned char*>(&v->flags);}
__forceinline int Adjacent(Vertex*rect,Vertex*other){Vertex*bounds=rect->next;if(rect->x<bounds->x&&other->y>rect->y&&!(FlagByte(rect)&1)&&!(FlagByte(other)&1))return 1;if(rect->y>bounds->y&&other->x>rect->x&&!(FlagByte(rect)&1)&&!(FlagByte(other)&1))return 1;return 0;}
__forceinline int Special(Vertex*v){Vertex*next=v->next;if(v->x>=next->x||next->y>=next->next->y||(v->flags&1)||(next->flags&1)){if(v->y<=next->y||next->x>=next->next->x||(v->flags&1)||(next->flags&1))return 0;}return 1;}
__forceinline int Blocking(Vertex*v){Vertex*next=v->next;if(v->y<next->y)return 1;if(v->x>next->x)return 1;if(v->flags&1)return 1;return static_cast<unsigned char>(next->flags)&1;}
// 0x0000000140304AC0
void sub_0000000140304AC0(Level* pLevel)
{
    Outdoor* out = pLevel->out;
    Vertex* vertex = out->vertex;
    Vertex* pPreviousVertex = vertex;
    int bBreak = 0;

    for (Vertex* i = vertex->next; i != vertex; i = i->next)
    {
        pPreviousVertex = i;
    }

    do
    {
        if (Adjacent(vertex,pPreviousVertex))
        {
            Vertex* pFirstVertex = vertex;
            Vertex* pSpecialVertex = 0;
            do
            {
                if (vertex == out->vertex)
                {
                    bBreak = 1;
                }

                if (Blocking(vertex))
                {
                    break;
                }

                if (Special(vertex))
                {
                    pSpecialVertex = vertex;
                }

                vertex = vertex->next;
            }
            while (vertex != pFirstVertex);

            if (pSpecialVertex)
            {
                Vertex* pTemp = pFirstVertex;
                for (; pTemp != pSpecialVertex; pTemp = pTemp->next)
                {
                    pTemp->direction = 1;
                }

                pTemp->direction = 1;
                out->flags |= 0x20;
            }
        }

        pPreviousVertex = vertex;
        vertex = vertex->next;
    }
    while (!bBreak && vertex != out->vertex);
}
