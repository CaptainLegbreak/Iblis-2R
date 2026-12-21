# Never-attempted functions, build 95032

Check the address column before claiming a fresh target. This scan excludes jump tables. The smallest fresh function at the start was 161 bytes. None were 64 bytes or shorter.

The table covers 151 distinct addresses. Of these, 122 reached the matched queue, 18 were released after comparison and 11 were released untried.

The latest round added 14 addresses. Local MSVC 19.28.29924 and the target verifier confirmed 4 matches; 5 were released after comparison with saved sources and 5 were released untried. Byte comparisons below list the compiled value first and the original second.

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
| 0x140065A60 | 168 | Selects aspect-ratio bounds by comparing low and high aspect values and calls an aspect helper. | Released with best source. DIFF, 168 bytes each, 42 bytes differ from +0x40; low/high aspect registers are swapped; tried many variants. |
| 0x140D5E210 | 162 | Evaluates a boolean comparison using a branchless setcc sequence. | Released with best source. DIFF, 146 vs 162 bytes; our compiler emits a direct je where the original uses setcc/branch. |
| 0x140F71CE0 | 162 | Wraps 1407EEF60 and initializes/merges fields at +8 and +C. | Released with best source. DIFF, 163 vs 162 bytes; needs LTCG dropped-argument support for 1407EEF60 and store-merge at +8/+C differs. |
| 0x1412CC3E0 | 168 | Updates state through a call with a delta memory operand. | Released with best source. DIFF, 167 vs 168 bytes; register allocation differs (rsi/rbp vs rbx/rsi) and the delta memory operand differs. |
| 0x14121EAF0 | 163 | Protobuf-style size probe calling open 14118F2C0 and middleware protobuf helpers. | Released untried. Protobuf size probes have helper and register mismatches. |
| 0x1413368C0 | 171 | Stack-cookie wrapper that builds POST text, calls open 141337050 and dispatches a virtual call. | Released untried. Needs exact stack-local and 6-argument call layout for 141337050. |
| 0x14016A0A0 | 173 | Wraps protected Arxan callees 140073B10/14006DD30 and open 140273980. | Released untried. Calls protected Arxan functions. |
| 0x140092CC0 | 174 | Critical-section/refcount cleanup calling 140090F10 and open 14007CA910/14007CB8B0/140092D70. | Released untried. Complex cleanup with three open callees. |
| 0x1401352C0 | 174 | Switches on type/mode fields and selects struct fields; calls open 1400D1BF0. | Released untried. Needs exact struct layout for the switch. |
| 0x1403AE7F0 | 164 | Dispatches a holder's inner type/id to 1403AE3C0, or queries 140295CA0 and stores a nonzero result. | Matched (EQUAL), submitted and verified |
| 0x140BA2160 | 166 | Finds the first '?' or '/' after an optional "//" prefix. | Matched (EQUAL), submitted and verified |
| 0x141434100 | 168 | Allocator callback dispatcher: routes allocate, realloc and free through configured hooks. | Matched (EQUAL), submitted and verified |
| 0x140603940 | 174 | Appends a C-string suffix to a tagged text pair and copies the result into an output string. | Matched (EQUAL), submitted and verified |
| 0x1403AEDB0 | 167 | Updates unit state and dispatches to 14029D850 or 14029D1C0 based on type, mode and flags. | Released with best source. DIFF after LTCG strip, 167 bytes each, 37 bytes differ from +0x30; branch layout and registers differ; nested, switch and bool variants gave 165/168/165 bytes. |

## Twin/sibling trail, round 2r-twin1 (50 closed, 0 released)

Method: `work/scan/round_twins_scan.py` compares every open function with every matched function of the same instruction-count and size (+-12) after masking immediates; results in `work/scan/round_twins.json`. A twin's verified source was copied and only the immediates, globals and callee names changed, taken from the sibling's disassembly. All rows below were submitted, recompiled by the verifier and matched (EQUAL).

| Address | Bytes | Family | Result |
| --- | ---: | --- | --- |
| 0x1415B2FF0 | 81 | Shared-pointer release at exit (twin 0x1415B6050) | Matched (EQUAL), submitted and verified |
| 0x1415B3050 | 81 | Shared-pointer release at exit (twin 0x1415B6050) | Matched (EQUAL), submitted and verified |
| 0x1415B30B0 | 81 | Shared-pointer release at exit (twin 0x1415B6050) | Matched (EQUAL), submitted and verified (needs `// iblis: differs` for the global's Control* declaration) |
| 0x1415B3160 | 81 | Shared-pointer release at exit (twin 0x1415B6050) | Matched (EQUAL), submitted and verified |
| 0x1415B63A0 | 81 | Shared-pointer release at exit (twin 0x1415B6050) | Matched (EQUAL), submitted and verified |
| 0x1415B6400 | 81 | Shared-pointer release at exit (twin 0x1415B6050) | Matched (EQUAL), submitted and verified |
| 0x1415DADD0 | 81 | Shared-pointer release at exit (twin 0x1415B6050) | Matched (EQUAL), submitted and verified |
| 0x1415DAE50 | 81 | Shared-pointer release at exit (twin 0x1415B6050) | Matched (EQUAL), submitted and verified |
| 0x1415DB030 | 81 | Shared-pointer release at exit (twin 0x1415B6050) | Matched (EQUAL), submitted and verified |
| 0x14189260 | 78 | Shared-pointer release from holder field +8 | Matched (EQUAL), submitted and verified |
| 0x1400D4F90 | 94 | Lazy static registry singleton getter (twin 0x1406156B0) | Matched (EQUAL), submitted and verified |
| 0x14028B4C0 | 94 | Lazy static registry singleton getter (twin 0x1406156B0) | Matched (EQUAL), submitted and verified |
| 0x140B51AB0 | 94 | Lazy static registry singleton getter (twin 0x1406156B0) | Matched (EQUAL), submitted and verified |
| 0x140C062C0 | 94 | Lazy static registry singleton getter (twin 0x1406156B0) | Matched (EQUAL), submitted and verified |
| 0x140A30BC0 | 74 | Owner::Enqueue request with bKind=2 (twin 0x140A30B10; bKind must be unsigned char) | Matched (EQUAL), submitted and verified |
| 0x140A35510 | 74 | Owner::Enqueue request, queue at +0x38, bKind=0 | Matched (EQUAL), submitted and verified |
| 0x140A355C0 | 74 | Owner::Enqueue request, queue at +0x38, bKind=1 | Matched (EQUAL), submitted and verified |
| 0x140A35670 | 74 | Owner::Enqueue request, queue at +0x38, bKind=2 | Matched (EQUAL), submitted and verified |
| 0x140FD0980 | 100 | Value pass-through to sub_140FCC920 (twin 0x140FD32A0; tag/kind/index vary) | Matched (EQUAL), submitted and verified |
| 0x140FD0B60 | 100 | Value pass-through to sub_140FCC920, value tag 0x22, kind 2, index -1 | Matched (EQUAL), submitted and verified |
| 0x140FD0D40 | 100 | Value pass-through to sub_140FCC920, value tag 0x21, kind 5, index -1 | Matched (EQUAL), submitted and verified |
| 0x140FD0F20 | 100 | Value pass-through to sub_140FCC920, kind 3, index -1 | Matched (EQUAL), submitted and verified |
| 0x140FD12D0 | 100 | Value pass-through to sub_140FCC920, kind 3, index 1 | Matched (EQUAL), submitted and verified |
| 0x140FD14B0 | 100 | Value pass-through to sub_140FCC920, kind 3, index 2 | Matched (EQUAL), submitted and verified |
| 0x140FD1690 | 100 | Value pass-through to sub_140FCC920, kind 3, index 3 | Matched (EQUAL), submitted and verified |
| 0x140FD3480 | 100 | Value pass-through to sub_140FCC920, kind 4, index 8 | Matched (EQUAL), submitted and verified |
| 0x140FD3660 | 100 | Value pass-through to sub_140FCC920, kind 4, index 9 | Matched (EQUAL), submitted and verified |
| 0x140237810 | 122 | String ctor from pointer+length, capacity 0x3F (twin 0x14008DAA0) | Matched (EQUAL), submitted and verified |
| 0x140237A10 | 122 | String ctor from pointer+length, capacity 0x1F | Matched (EQUAL), submitted and verified |
| 0x1404D4AF0 | 122 | String ctor from pointer+length, capacity 0x7F | Matched (EQUAL), submitted and verified |
| 0x140548BD0 | 122 | String ctor from pointer+length, capacity 0x2F | Matched (EQUAL), submitted and verified |
| 0x1404CAB30 | 125 | String ctor from pointer+length, capacity 0x3FF | Matched (EQUAL), submitted and verified |
| 0x14061D3B0 | 96 | Vector element destructor loop, element size 0x100 (twin 0x1408B66E0; helper differs) | Matched (EQUAL), submitted and verified |
| 0x14070EA50 | 96 | Vector element destructor loop, element size 0xB98 | Matched (EQUAL), submitted and verified |
| 0x1408B6300 | 96 | Vector element destructor loop, element size 0x2D0 | Matched (EQUAL), submitted and verified |
| 0x1408B6930 | 96 | Vector element destructor loop, element size 0x148 | Matched (EQUAL), submitted and verified |
| 0x1408B80E0 | 116 | Vector::ChangeArray, element size 0x38 (twin 0x1408B8060) | Matched (EQUAL), submitted and verified |
| 0x1408B81F0 | 116 | Vector::ChangeArray, element size 0x68 | Matched (EQUAL), submitted and verified |
| 0x1405BBA90 | 122 | Vector::ChangeArray, element size 0xD0 | Matched (EQUAL), submitted and verified |
| 0x1408391A0 | 122 | Vector::ChangeArray, element size 0x88 | Matched (EQUAL), submitted and verified |
| 0x140D71CB0 | 194 | Protobuf SerializeWithCachedSizesToArray, one optional submessage (twin 0x14128C200) | Matched (EQUAL), submitted and verified |
| 0x1411BCC80 | 194 | Protobuf SerializeWithCachedSizesToArray, one optional submessage | Matched (EQUAL), submitted and verified |
| 0x1411BDD90 | 194 | Protobuf SerializeWithCachedSizesToArray, one optional submessage | Matched (EQUAL), submitted and verified |
| 0x1411BE420 | 194 | Protobuf SerializeWithCachedSizesToArray, one optional submessage | Matched (EQUAL), submitted and verified |
| 0x1411CE910 | 194 | Protobuf SerializeWithCachedSizesToArray, one optional submessage | Matched (EQUAL), submitted and verified |
| 0x1411FB230 | 194 | Protobuf SerializeWithCachedSizesToArray, one optional submessage | Matched (EQUAL), submitted and verified |
| 0x141214130 | 194 | Protobuf SerializeWithCachedSizesToArray, one optional submessage | Matched (EQUAL), submitted and verified |
| 0x141218130 | 194 | Protobuf SerializeWithCachedSizesToArray, one optional submessage | Matched (EQUAL), submitted and verified |
| 0x141218730 | 194 | Protobuf SerializeWithCachedSizesToArray, one optional submessage | Matched (EQUAL), submitted and verified |
| 0x14122CBB0 | 194 | Protobuf SerializeWithCachedSizesToArray, one optional submessage | Matched (EQUAL), submitted and verified |

Trail left for other lanes: the same twin scan finds more open groups (e.g. 10 open at twin 0x140FD32A0 was fully closed; open groups worth a look include the 0x14128C200 shape was closed; check `round_twins.json` for the next groups: twin 0x1412A0B00 106 B (2), twin 0x1407BAE50 109 B (2), twin 0x140A35CB0 130 B (2), twin 0x14082E160 135 B (2), twin 0x140839220 133 B (2), twin 0x140CBAC30 133 B (2), twin 0x1414F2370 161 B (2), twin 0x1413BE3F0 173 B (2), twin 0x1408FF8A0 199 B (2), twin 0x140A2ADB0 201 B (2), twin 0x141349680 237 B (2)). Same generators also exist in contrib/families for many of these shapes.

## Round 2r-twin1 job 2, next twin pairs (5 closed, 9 released)

| Address | Bytes | Behavior | Result |
| --- | ---: | --- | --- |
| 0x140B23C50 | 77 | Scalar deleting destructor (GetAllocator inlined, /EHsc noexcept). | Matched (EQUAL), submitted and verified |
| 0x140BC1250 | 77 | Scalar deleting destructor (GetAllocator inlined, /EHsc noexcept). | Matched (EQUAL), submitted and verified |
| 0x140A363C0 | 130 | Destructor: worker stop, handle close, second release, member destroy (twin 0x140A35CB0, 8-byte StopResult). | Matched (EQUAL), submitted and verified |
| 0x140A367D0 | 130 | Destructor: worker stop, handle close, second release, member destroy (twin 0x140A35CB0). | Matched (EQUAL), submitted and verified |
| 0x14082E040 | 135 | Holder constructor: handlers, target notifier, source destroy (twin 0x14082E160). | Matched (EQUAL), submitted and verified |
| 0x140B23050 | 93 | Scalar deleting destructor; barrier fixes store/lea order; epilogue mov rax before restore rbx remains (6 B). | Released, best 6 |
| 0x140B23E50 | 93 | Scalar deleting destructor; same 6 B epilogue difference. | Released, best 6 |
| 0x140CFBCA0 | 137 | Widget factory; order matches with barrier/memset, but immediate-zero stores vs xor register (133 vs 137). | Released, best 133/137 |
| 0x140C9FE60 | 92 | Callable move ctor; final vtable lea rax vs original lea rdx (2 B). | Released, best 2 |
| 0x140C9FEC0 | 92 | Callable copy ctor; final vtable lea rax vs original lea rdx (2 B). | Released, best 2 |
| 0x1411A3350 | 149 | Protobuf New() factory; empty-string load rcx vs original rax (2 B). | Released, best 2 |
| 0x1411B3490 | 149 | Protobuf New() factory; empty-string load rcx vs original rax (2 B). | Released, best 2 |
| 0x140CCB270 | 160 | Object factory; vtable lea rcx early and store last vs late lea rax (6 B). | Released |
| 0x140CF6B50 | 160 | Object factory; same 6 B vtable schedule difference. | Released |

Job 1 exception copy ctor group (0x141547104, 0x141547158, 0x1415471DC, 0x141547260, 0x14154729C, 0x14156FA78, 0x14156FAB4):
_ReadWriteBarrier() after the base vtable store moves the store before `lea rdx,[rbx+8]` and keeps 60 bytes; only diff left is `xorps xmm0,xmm0` sunk after `mov [rbx],rcx` (6 bytes at +0x13). Released with best source.

## Method note: missing headers in verifier units

`<new>`, `<intrin.h>` and `<malloc.h>` all pull in headers that are missing in the verifier units. Do not include them. Use local placement-new declarations, local allocator declarations, and an inline `_InterlockedExchangeAdd` instead.
