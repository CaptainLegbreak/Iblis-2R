struct Task_140D1E730{virtual void Destroy(int);virtual void Execute();};
struct Queue_140D1E730{Task_140D1E730*** map;unsigned long long mapSize,offset,size;Task_140D1E730* Front()const{return map[(offset/8)&(mapSize-1)][offset%8];} void PopFront(){auto task=Front();if(task)task->Destroy(1);--size;++offset;}};
struct Owner_140D1E730{char unknown[0x60];Queue_140D1E730 queue;};
// Inferred task deque consume: execute then delete one pointer and advance ring offset.
// 0x0000000140D1E730
bool sub_0000000140D1E730(Owner_140D1E730* self){auto& queue=self->queue;if(queue.size){auto task=queue.Front();if(task)task->Execute();queue.PopFront();return true;}return false;}
