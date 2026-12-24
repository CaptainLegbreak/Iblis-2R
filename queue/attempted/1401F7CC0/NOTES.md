
## 2r-lanes0709-esk (esk), 2026-12-17 00:41:08

Object pointerarray68/count70. ASSERTself,value,all entries nonnull,find result!=end. Erase matched pointer by memcpy(found,found+1,(end-found-1)*8),count--. Source240norm vs274 caches begin/end and simplifies search notfound directly toassert, native explicitly completes search then reloadscurrentcount/endforassert and retains initial bytecount/baseforcopy. Nativefirstloop+40; sourcefirstloop+33 unaligned. Actual pinned std::all_of/std::find identical to plainloops. GenericErase helper withassert andcopy alsoinert.3compiles; no flags modified. Earlierguardedimage/scratch flags unchanged.
