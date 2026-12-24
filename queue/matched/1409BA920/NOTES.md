# 0x1409BA920

pm_dx12::CopyCmdListImpl<CopyCmdListTraits>::End (name from its own error string): clears the recording flag at +0x30, calls 0x1409ABFC0 on +0x38, closes the command list at +0x10 (virtual +0x48) and, on a negative HRESULT, returns the owner's error helper 0x1409A2A10 (this - 0x20; code 2, the function name, the device's 0x1409AF6D0 translation of the HRESULT, "Close Failed"); otherwise returns an all-zero 8-byte result. Shapes from 0x1409EAAC0. Two things matter: build the success result field by field in the return slot (a braced `return {0,0,0}` builds it on the stack and copies it), and keep the translated error in a local before the helper call (passing the call inline loads the strings in a different order).
Same body as 0x1409C2F20 (the BundleCmdListTraits instance).
