# Never-attempted functions, build 95032

Check the address column before claiming a fresh target. This scan excludes jump tables. The smallest fresh function at the start was 161 bytes. None were 64 bytes or shorter.

The table covers 137 distinct addresses. Of these, 118 reached the matched queue, 13 were released after comparison and 6 were released untried.

The latest round added 45 addresses. Local MSVC 19.28.29924 and the target verifier confirmed 40 matches across 18 destructors, 3 audio wrappers, 14 serializers and 5 UI handlers. Four container callers and one audio wrapper remain open with saved sources. Byte comparisons below list the compiled value first and the original second.

| Address | Bytes | Behavior | Result |
| --- | ---: | --- | --- |
| 0x140069A60 | 173 | Locks and activates the next 136-byte slot, allocating one slot on first use. | Matched (EQUAL), submitted and verified |
| 0x140172040 | 180 | Marks protobuf field 2 present and lazily creates its 152-byte submessage. | Matched (EQUAL), submitted and verified |
| 0x14067B430 | 176 | Destroys two strings and the base object, then conditionally frees the 2832-byte widget. | Matched (EQUAL), submitted and verified |
| 0x140C1D870 | 178 | Looks up a window handle and returns its range end on success. | Matched (EQUAL), submitted and verified |
| 0x140C86BD0 | 173 | Locks and activates the next 176-byte slot, allocating ten on first use. | Matched (EQUAL), submitted and verified |
| 0x140D007F0 | 176 | Destroys two strings and the base object, then conditionally frees the 2776-byte widget. | Matched (EQUAL), submitted and verified |
| 0x140D01C00 | 176 | Destroys two strings and the base object, then conditionally frees the 2192-byte widget. | Matched (EQUAL), submitted and verified |
| 0x140064CD0 | 185 | Marks the first protobuf string present, allocates on first assignment and copies a C string. | Matched (EQUAL), submitted and verified |
| 0x14059F9F0 | 182 | Removes an indexed 88-byte payload by moving the last entry into its place. | Matched (EQUAL), submitted and verified |
| 0x140C87190 | 184 | Returns a 64-byte slot to the pool, resets it and advances the ring under lock (initial capacity 10). | Matched (EQUAL), submitted and verified |
| 0x140C87490 | 184 | Returns a 64-byte slot to the pool, resets it and advances the ring under lock (initial capacity 10). | Matched (EQUAL), submitted and verified |
| 0x140C87B90 | 184 | Returns a 64-byte slot to the pool, resets it and advances the ring under lock (initial capacity 8). | Matched (EQUAL), submitted and verified |
| 0x140C89410 | 184 | Returns a 64-byte slot to the pool, resets it and advances the ring under lock (initial capacity 4). | Matched (EQUAL), submitted and verified |
| 0x140C8BAE0 | 184 | Returns a 64-byte slot to the pool, resets it and advances the ring under lock (initial capacity 2). | Matched (EQUAL), submitted and verified |
| 0x140C86AA0 | 187 | Returns a 176-byte slot to the pool, resets it and advances the ring under lock (initial capacity 10). | Matched (EQUAL), submitted and verified |
| 0x140C86D70 | 188 | Returns a 72-byte slot to the pool, resets it and advances the ring under lock (initial capacity 10). | Matched (EQUAL), submitted and verified |
| 0x140C878F0 | 187 | Returns a 176-byte slot to the pool, resets it and advances the ring under lock (initial capacity 1). | Matched (EQUAL), submitted and verified |
| 0x140C89070 | 188 | Returns an 80-byte slot to the pool, resets it and advances the ring under lock (initial capacity 4). | Matched (EQUAL), submitted and verified |
| 0x140C89630 | 188 | Returns a 72-byte slot to the pool, resets it and advances the ring under lock (initial capacity 8). | Matched (EQUAL), submitted and verified |
| 0x140C8A980 | 188 | Returns a 96-byte slot to the pool, resets it and advances the ring under lock (initial capacity 1). | Matched (EQUAL), submitted and verified |
| 0x140C8CD70 | 187 | Returns a 136-byte slot to the pool, resets it and advances the ring under lock (initial capacity 1). | Matched (EQUAL), submitted and verified |
| 0x140C8AC10 | 188 | Returns a 96-byte slot to the pool, resets it and advances the ring under lock (initial capacity 1). | Matched (EQUAL), submitted and verified |
| 0x140C8C540 | 188 | Returns a 48-byte slot to the pool, resets it and advances the ring under lock (initial capacity 8). | Matched (EQUAL), submitted and verified |
| 0x140C8CA10 | 191 | Returns a 144-byte slot to the pool, resets it and advances the ring under lock (initial capacity 1). | Matched (EQUAL), submitted and verified |
| 0x1413F8C60 | 184 | Creates a shared message with strong and weak counts and its object in one 88-byte allocation. | Matched (EQUAL), submitted and verified |
| 0x141426180 | 184 | Creates a shared message with strong and weak counts and its object in one 88-byte allocation. | Matched (EQUAL), submitted and verified |
| 0x141325F00 | 163 | Moves a handle, checks its reference count and dispatches the VarInfo Config Values callback (14131DAA0). | Matched (EQUAL), submitted and verified |
| 0x141325FD0 | 163 | Moves a handle, checks its reference count and dispatches the VarInfo Startup Values callback (14131D7B0). | Matched (EQUAL), submitted and verified |
| 0x14132B9A0 | 163 | Moves a handle, checks its reference count and dispatches the Log Flush callback (14132B070). | Matched (EQUAL), submitted and verified |
| 0x14132BA70 | 163 | Moves a handle, checks its reference count and dispatches the Log Destinations callback (14132AD80). | Matched (EQUAL), submitted and verified |
| 0x14132BB40 | 163 | Moves a handle, checks its reference count and dispatches the `None` callback (14132A950). | Matched (EQUAL), submitted and verified |
| 0x140D006D0 | 282 | Accepts option changes and unloads the HDR calibration panel. | Matched (EQUAL), submitted and verified |
| 0x140D0E6F0 | 282 | Accepts option changes and unloads the gamma calibration panel. | Matched (EQUAL), submitted and verified |
| 0x14134D2A0 | 210 | Removes a 64-bit key from a hash set and frees the unlinked node. | Matched (EQUAL), submitted and verified |
| 0x141395AD0 | 219 | Creates the shared payload at offset 0x28 on demand and releases the previous reference. | Matched (EQUAL), submitted and verified |
| 0x141395C90 | 219 | Creates the shared payload at offset 0x48 on demand and releases the previous reference. | Matched (EQUAL), submitted and verified |
| 0x140597970 | 297 | Destroys component storage in reverse order, calls 0x14059DF60 to clear the dense vector and conditionally frees the owner. | Matched (EQUAL), submitted and verified |
| 0x1405982E0 | 297 | Destroys component storage in reverse order, calls 0x14059CD40 to clear the dense vector and conditionally frees the owner. | Matched (EQUAL), submitted and verified |
| 0x140598860 | 297 | Destroys component storage in reverse order, calls 0x14059C930 to clear the dense vector and conditionally frees the owner. | Matched (EQUAL), submitted and verified |
| 0x1405B7690 | 297 | Destroys component storage in reverse order, calls 0x1405BB230 to clear the dense vector and conditionally frees the owner. | Matched (EQUAL), submitted and verified |
| 0x1405B78F0 | 297 | Destroys component storage in reverse order, calls 0x1405BAB00 to clear the dense vector and conditionally frees the owner. | Matched (EQUAL), submitted and verified |
| 0x1405B7B50 | 297 | Destroys component storage in reverse order, calls 0x1405BA990 to clear the dense vector and conditionally frees the owner. | Matched (EQUAL), submitted and verified |
| 0x14016FDA0 | 172 | Picks the median of three pivot candidates with comparator 0x14016F3F0. | Released with source. DIFF, 180 vs 172 bytes. MSVC clears ECX four times for an unused comparator argument omitted by the original build. |
| 0x14016FE50 | 172 | Picks the median of three pivot candidates with comparator 0x14016F830. | Released with source. DIFF, 180 vs 172 bytes. MSVC clears ECX four times for an unused comparator argument omitted by the original build. |
| 0x1407B9460 | 172 | Picks the median of three pivot candidates with comparator 0x1407B8C10. | Released with source. DIFF, 180 vs 172 bytes. MSVC clears ECX four times for an unused comparator argument omitted by the original build. |
| 0x1400698E0 | 178 | Locks the ring and activates the next 48-byte slot (initial capacity 8). | Matched (EQUAL), submitted and verified |
| 0x1400699A0 | 181 | Locks the ring and activates the next 144-byte slot (initial capacity 1). | Matched (EQUAL), submitted and verified |
| 0x1400859D0 | 178 | Locks the ring and activates the next 96-byte slot (initial capacity 1). | Matched (EQUAL), submitted and verified |
| 0x1401448F0 | 178 | Locks the ring and activates the next 80-byte slot (initial capacity 4). | Matched (EQUAL), submitted and verified |
| 0x140B7FF40 | 161 | Suffix-lookup table scan with strlen and comparator 140BA0270. | Matched (EQUAL), submitted and verified |
| 0x140EFAA70 | 161 | Grows a Buffer by 1.5x+8 when needed, resets it and forwards a view to 140F52880. | Matched (EQUAL), submitted and verified |
| 0x1408C19A0 | 161 | Moves 0x70-byte elements from a range into an output range, then calls 1405B6FD0. | Released. 144 vs 161, register allocation differs (dest/src rbx/rdi swap). |
| 0x1408C9850 | 161 | Copies 0x290-byte inline objects into an output range, then calls 1405B70D0. | Released. 162 vs 161, compiler keeps both induction pointers. The original uses delta+dest. |
| 0x140B6DC70 | 161 | SEH retry wrapper around 140B6E520 with 500 ms Sleep on fault. | Released. 22 bytes differ only in __except reload order (r9,r8,rdx,rbx vs rbx,r9,r8,rdx). |
| 0x140CB9170 | 161 | Looks up a record, sets item key, calls virtual slot 0xb8, scans 0x1e8 entries and calls 1406B1890. | Released. 6 bytes differ, pObject kept in rdi vs original rsi. Everything else equal. |
| 0x140CD1B70 | 161 | Applies one of two stored setting triples with globals 141EBE4B7/141EC1670. | Released. 157 vs 161, bool/int register roles and OptionalInt flag store order differ. |
| 0x14136AB90 | 161 | Destroys two inline strings, clears a deque and its proxy, tail-calls 14136BB50. | Matched (EQUAL), submitted and verified |
| 0x140FB6970 | 161 | Locks critical section, branches on global, calls 1407EEF60 (needs LTCG dropped arg0) and inits fields. | Released untried. Needs LTCG dropped-argument support for 1407EEF60. |
| 0x1410836C0 | 161 | Builds stack-cookie local record and calls 141086A50. | Released untried. Needs exact local layout. |
| 0x1413269B0 | 161 | Builds two stack-cookie local records and calls 140D3D990/141327D60/1403265B0. | Released untried. Needs exact local layout. |
| 0x14143BD60 | 161 | Destroys/moves member strings, resets +0x40 object with virtual call, calls 14143C730, returns 1. | Released untried. Needs exact member types. |
| 0x14034FAA0 | 162 | Not examined (batch ended). | Released untried |
| 0x140556460 | 162 | Not examined (batch ended). | Released untried |
| 0x140653F40 | 214 | Posts the IMEChangeComposition event with a 56-byte payload and returns the UI response flag. | Matched (EQUAL), submitted and verified |
| 0x140654020 | 214 | Posts the IMEStartComposition event with a 56-byte payload and returns the UI response flag. | Matched (EQUAL), submitted and verified |
| 0x140654100 | 214 | Posts the IMEEndComposition event with a 56-byte payload and returns the UI response flag. | Matched (EQUAL), submitted and verified |
| 0x1406541E0 | 214 | Posts the IMEChangeCandidates event with a 56-byte payload and returns the UI response flag. | Matched (EQUAL), submitted and verified |
| 0x1406542C0 | 214 | Posts the IMECloseCandidates event with a 56-byte payload and returns the UI response flag. | Matched (EQUAL), submitted and verified |
| 0x1411E8DB0 | 181 | Caches the wire size of three optional submessages and unknown fields. The third field uses 0x1411AD3C0. | Matched (EQUAL), submitted and verified |
| 0x1411E9F60 | 181 | Caches the wire size of three optional submessages and unknown fields. The third field uses 0x14118E1C0. | Matched (EQUAL), submitted and verified |
| 0x1411EA940 | 181 | Caches the wire size of three optional submessages and unknown fields. The third field uses 0x1411F7D90. | Matched (EQUAL), submitted and verified |
| 0x1411EB1F0 | 181 | Caches the wire size of three optional submessages and unknown fields. The third field uses 0x1411F81E0. | Matched (EQUAL), submitted and verified |
| 0x1411EBA70 | 181 | Caches the wire size of three optional submessages and unknown fields. The third field uses 0x1411F81E0. | Matched (EQUAL), submitted and verified |
| 0x141263D40 | 181 | Caches the wire size of three optional submessages and unknown fields. The third field uses 0x141266710. | Matched (EQUAL), submitted and verified |
| 0x1411808A0 | 242 | Releases an owned string, the element array and metadata, then conditionally frees the message. | Matched (EQUAL), submitted and verified |
| 0x1411A3250 | 242 | Releases an owned string, the element array and metadata, then conditionally frees the message. | Matched (EQUAL), submitted and verified |
| 0x1412A58B0 | 242 | Destroys the owned string, metadata and base data, then conditionally frees the message. | Matched (EQUAL), submitted and verified |
| 0x1412BB4A0 | 242 | Releases an owned string, the element array and metadata, then conditionally frees the message. | Matched (EQUAL), submitted and verified |
| 0x1413C5D40 | 373 | Releases three owned strings and the inline string buffer, then restores the base vtable. | Matched (EQUAL), submitted and verified |
| 0x1413D5B00 | 373 | Releases three owned strings and the inline string buffer, then restores the base vtable. | Matched (EQUAL), submitted and verified |
| 0x141419700 | 373 | Releases three owned strings and the inline string buffer, then restores the base vtable. | Matched (EQUAL), submitted and verified |
| 0x140269F60 | 305 | Resizes a 460-byte record array, zeroes new records and sets the field at +0x90 to -1. | Matched (EQUAL), submitted and verified |
| 0x1402C03B0 | 305 | Resizes a 772-byte record array, zeroes new records and sets the field at +0x2FC to -1. | Matched (EQUAL), submitted and verified |
| 0x14059E450 | 311 | Reserves space for 232-byte records, copies them and destroys the old elements. | Matched (EQUAL), submitted and verified |
| 0x1408DD040 | 313 | Reserves space for 136-byte records and destroys old elements with flags set to zero. | Matched (EQUAL), submitted and verified |
| 0x140C023D0 | 314 | Reserves space for 600-byte records and destroys old elements through the vtable. | Matched (EQUAL), submitted and verified |
| 0x1411A9100 | 181 | Caches the encoded size of three optional submessages and unknown fields. The third field uses 0x1411AE1E0. | Matched (EQUAL), submitted and verified |
| 0x1411AB610 | 181 | Caches the encoded size of three optional submessages and unknown fields. The third field uses 0x14118E1C0. | Matched (EQUAL), submitted and verified |
| 0x140D80250 | 253 | Validates the sound handle and forwards two 32-bit arguments to 0x140D9A810. | Matched (EQUAL), submitted and verified |
| 0x140D80490 | 242 | Resolves the sound handle and calls 0x140D9A170 with a data pointer and flags true and false. | Matched (EQUAL), submitted and verified |
| 0x140D81400 | 235 | Checks the sound handle and forwards an integer to 0x140D9AEC0. | Matched (EQUAL), submitted and verified |
| 0x140D814F0 | 235 | Checks the sound handle and forwards an integer to 0x140D9B2A0. | Matched (EQUAL), submitted and verified |
| 0x1411BE820 | 382 | Destroys three owned strings, a non-default child and message metadata. | Matched (EQUAL), submitted and verified |
| 0x1413C2860 | 426 | Releases three owned strings and the inline buffer, then conditionally frees the object. | Matched (EQUAL), submitted and verified |
| 0x1413D69C0 | 465 | Releases four owned strings and the inline buffer, then restores the base vtable. | Matched (EQUAL), submitted and verified |
| 0x14141E880 | 426 | Releases three owned strings and the inline buffer, then conditionally frees the object. | Matched (EQUAL), submitted and verified |
| 0x1414322A0 | 465 | Releases four owned strings and the inline buffer, then restores the base vtable. | Matched (EQUAL), submitted and verified |
| 0x141515450 | 426 | Releases three owned strings and the inline buffer, then conditionally frees the object. | Matched (EQUAL), submitted and verified |
| 0x14151E880 | 465 | Releases four owned strings and the inline buffer, then restores the base vtable. | Matched (EQUAL), submitted and verified |
| 0x14073F790 | 474 | Frees four owned strings, a child on non-default instances and metadata. | Matched (EQUAL), submitted and verified |
| 0x141197790 | 474 | Frees four owned strings, a child on non-default instances and metadata. | Matched (EQUAL), submitted and verified |
| 0x1413D9120 | 513 | Frees four owned strings and the inline buffer, then conditionally frees the message. | Matched (EQUAL), submitted and verified |
| 0x1414332D0 | 513 | Frees four owned strings and the inline buffer, then conditionally frees the message. | Matched (EQUAL), submitted and verified |
| 0x141514610 | 473 | Releases three strings, two non-default children and an inline buffer, then conditionally frees the message. | Matched (EQUAL), submitted and verified |
| 0x1415159F0 | 513 | Frees four owned strings and the inline buffer, then conditionally frees the message. | Matched (EQUAL), submitted and verified |
| 0x14152CB10 | 473 | Releases three strings, two non-default children and an inline buffer, then conditionally frees the message. | Matched (EQUAL), submitted and verified |
| 0x14058C3E0 | 327 | Reserves and appends a 232-byte record with a shared owner and value blocks. | Released with best source. DIFF, 410 vs 327 bytes (+83). At +0x00, 48 vs 40, MSVC saves RBX in its home slot instead of pushing it. The surveyed range ends at a branch to 0x14058C56F, before the reference release and return. |
| 0x140C00FC0 | 663 | Converts 552-byte records to named entries and appends them via the 600-byte vector. | Released with best source. DIFF, 661 vs 663 bytes (-2). At +0x04, 57 vs 56, MSVC pushes R15 instead of R14. Stack frame 0x300 vs 0x310. |
| 0x140C01260 | 708 | Converts 504-byte records to named entries and appends them via the 600-byte vector. | Released with best source. DIFF, 707 vs 708 bytes (-1). At +0x03, 55 vs 41, MSVC pushes RBP instead of R14. Stack frame 0x360 vs 0x370. |
| 0x140C01530 | 663 | Converts 552-byte records to named entries and appends them via the 600-byte vector. | Released with best source. DIFF, 661 vs 663 bytes (-2). At +0x04, 57 vs 56, MSVC pushes R15 instead of R14. Stack frame 0x300 vs 0x310. |
| 0x140D7F510 | 202 | Validates a sound handle and forwards flags 0x5F to 0x140D98D60. | Released with best source. DIFF, 202 bytes each. One byte differs at +0x19, 44 vs 4C. MSVC copies ECX into R9D where the original copies RCX into R9. A 64-bit handle swaps R9 and R10, differing in six bytes. |
| 0x140D7F5E0 | 236 | Resolves a sound handle and passes a Boolean flag to 0x140D99270. | Matched (EQUAL), submitted and verified |
| 0x140D80140 | 259 | Checks the handle and range 0 through 256, stores the value at +0x11C and applies it. | Matched (EQUAL), submitted and verified |
| 0x140D81310 | 227 | Resolves a sound handle, clears the output flag on lookup failure and otherwise calls 0x140D9A490. | Matched (EQUAL), submitted and verified |
| 0x141198DA0 | 220 | Writes an optional string, then an optional nested message and unknown fields. | Matched (EQUAL), submitted and verified |
| 0x1411B9E70 | 220 | Writes an optional nested message, then an optional string and unknown fields. | Matched (EQUAL), submitted and verified |
| 0x1411EF600 | 220 | Writes an optional string, then an optional nested message and unknown fields. | Matched (EQUAL), submitted and verified |
| 0x141205540 | 220 | Writes an optional nested message, then an optional string and unknown fields. | Matched (EQUAL), submitted and verified |
| 0x141253710 | 220 | Writes an optional nested message, then an optional string and unknown fields. | Matched (EQUAL), submitted and verified |
| 0x140CCA260 | 187 | Stores the selected loot-filter rule and opens the rename dialog. | Matched (EQUAL), submitted and verified |
| 0x140CCA320 | 187 | Stores the selected loot-filter rule and opens the copy dialog. | Matched (EQUAL), submitted and verified |
| 0x140CCA3E0 | 187 | Stores the selected loot-filter rule and opens the delete dialog. | Matched (EQUAL), submitted and verified |
| 0x140CFE9D0 | 183 | Applies a screen calibration setting and closes the screen-space calibration panel. | Matched (EQUAL), submitted and verified |
| 0x140D08A70 | 198 | Restores saved key bindings and toggles the key-binding menu. | Matched (EQUAL), submitted and verified |
| 0x140D73EF0 | 231 | Writes a nested message, then an optional 64-bit varint and unknown fields. | Matched (EQUAL), submitted and verified |
| 0x14123EB70 | 231 | Writes a nested message, then an optional 64-bit varint and unknown fields. | Matched (EQUAL), submitted and verified |
| 0x141241DB0 | 231 | Writes an optional 64-bit varint, then a nested message and unknown fields. | Matched (EQUAL), submitted and verified |
| 0x141242E00 | 231 | Writes an optional 64-bit varint, then a nested message and unknown fields. | Matched (EQUAL), submitted and verified |
| 0x14126B700 | 231 | Writes a nested message, then an optional 64-bit varint and unknown fields. | Matched (EQUAL), submitted and verified |
| 0x1412AC270 | 231 | Writes an optional 64-bit varint, then a nested message and unknown fields. | Matched (EQUAL), submitted and verified |
| 0x1412216B0 | 229 | Writes a nested message, then a 32-bit varint and unknown fields. | Matched (EQUAL), submitted and verified |
| 0x141227D30 | 229 | Writes a 32-bit varint, then a nested message and unknown fields. | Matched (EQUAL), submitted and verified |
| 0x14128BA90 | 229 | Writes a 32-bit varint, then a nested message and unknown fields. | Matched (EQUAL), submitted and verified |
| 0x1413B8500 | 483 | Releases four string fields, two arrays of strings and the inline buffer. | Matched (EQUAL), submitted and verified |
| 0x141407920 | 435 | Cleans up three strings, an element array and an inline buffer, then conditionally frees the message. | Matched (EQUAL), submitted and verified |
| 0x1414281A0 | 382 | Destroys three strings, a string array and the inline buffer. | Matched (EQUAL), submitted and verified |
| 0x141526D50 | 476 | Releases three strings, two non-default children and an inline buffer, then conditionally frees the message. | Matched (EQUAL), submitted and verified |
