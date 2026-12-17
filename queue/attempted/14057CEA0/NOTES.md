
## 2r-mkh0 (esk), 2026-12-17 07:47:46

Documented original image via guarded runner; recovered pages excluded. One faithful baseline165/native167. Actual16-bit resource ref release plus shared control uses/weaks and final buffer cleanup. Sole residue is native weak-release LEA EAX,[EDI-1]/TEST EAX versus compiler CMP EDI,1, exactly the known1B0260 atomic return-expression phase gate. Previously tested equivalent decrement/stdatomic/inlineReleaseWeak families were all inert; not repeated. All operational fields/virtual slots/callees retained. No fake stdsharedptr identity or unusual atomic wrapper adopted.
