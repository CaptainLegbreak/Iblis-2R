// a custom protobuf parser: unknowns go to a CodedOutput text stream (drafted by work/pbcgen.py)
#include <new>

#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/generated_message_util.h"
#include "google/protobuf/wire_format.h"

class ProtoString_14132B2C0;
bool sub_0000000140A02E70(::google::protobuf::io::CodedInputStream* pInput, ProtoString_14132B2C0* pValue);   // 0x0000000140A02E70
class Message_141344420;
// protobuf's RepeatedPtrFieldBase: the elements, how many are in use, how many exist, the array's size
struct RepeatedPtrField_1412FD460
{
    void** ppElements;   // 0x00
    int nSize;           // 0x08
    int nAllocated;      // 0x0C
    int nCapacity;       // 0x10
};
bool sub_0000000141367F80(::google::protobuf::io::CodedInputStream* input, Message_141344420* value);   // 0x0000000141367F80
struct Message_1412FD460;
Message_1412FD460* sub_00000001412FD460(RepeatedPtrField_1412FD460* pField);   // 0x00000001412FD460

// the string output stream's function table
extern const void* const g_00000001416836C0[];   // 0x00000001416836C0

typedef bool (*OutputNext_141344420)(void* pStream, void** ppData, int* pSize);
typedef void (*OutputBackUp_141344420)(void* pStream, int nCount);

struct StringOutput_141344420
{
    const void* const* pVtbl;
    void* pTarget;
};

struct CodedOutput_141344420
{
    StringOutput_141344420* pOutput;    // 0x00
    unsigned char* pBuffer;             // 0x08
    int nBufferSize;                    // 0x10
    int nTotalBytes;                    // 0x14
    bool bHadError;                     // 0x18
    bool bAliasing;                     // 0x19

    CodedOutput_141344420(StringOutput_141344420* pStream)
        : pOutput(pStream), pBuffer(nullptr), nBufferSize(0), nTotalBytes(0), bHadError(false), bAliasing(false)
    {
        Refresh();
        bHadError = false;
    }
    ~CodedOutput_141344420()
    {
        if (nBufferSize > 0)
            ((OutputBackUp_141344420)pOutput->pVtbl[2])(pOutput, nBufferSize);
    }
    void Refresh()
    {
        void* pData;
        OutputNext_141344420 pfNext = (OutputNext_141344420)pOutput->pVtbl[1];
        if (pfNext(pOutput, &pData, &nBufferSize))
        {
            pBuffer = (unsigned char*)pData;
            nTotalBytes += nBufferSize;
        }
        else
        {
            pBuffer = nullptr;
            nBufferSize = 0;
        }
    }
};

bool sub_0000000140A023A0(::google::protobuf::io::CodedInputStream* pInput, unsigned int nTag, CodedOutput_141344420* pUnknown);   // 0x0000000140A023A0

struct Message_1413882C0
{
    const void* pVtbl;
    void* pMetadata;
    char pad10[0x20];
    unsigned int _has_bits_[1];
    int _cached_size_;
    ProtoString_14132B2C0* field1_;
    RepeatedPtrField_1412FD460 field2_;
    RepeatedPtrField_1412FD460 field3_;
    ::google::protobuf::string* field4_;
    inline void set_has_field4() { _has_bits_[0] |= 0x00000008u; }
    ProtoString_14132B2C0* MutableStr();   // 0x00000001412BD420
    inline Message_141344420* add_field2() { return ((Message_141344420*)sub_00000001412FD460(&field2_)); }
    inline Message_141344420* add_field3() { return ((Message_141344420*)sub_00000001412FD460(&field3_)); }
    inline const ::google::protobuf::string& field4() const { return *field4_; }
    inline ::google::protobuf::string* mutable_field4() {
      set_has_field4();
      if (field4_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field4_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field4_;
    }
};
// 0x00000001413882C0
bool sub_00000001413882C0(Message_1413882C0* pThis, ::google::protobuf::io::CodedInputStream* input)
{
    StringOutput_141344420 tUnknownString;
    tUnknownString.pVtbl = g_00000001416836C0;
    tUnknownString.pTarget = &pThis->pMetadata;
    CodedOutput_141344420 tUnknown(&tUnknownString);
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional ProtoString_14132B2C0 field1 = 1;
      case 1: {
        if (tag == 10) {
          DO_(sub_0000000140A02E70(input, pThis->MutableStr()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(18)) goto parse_field2;
        break;
      }

      // repeated Message_141344420 field2 = 2;
      case 2: {
        if (tag == 18) {
         parse_field2:
          DO_(sub_0000000141367F80(input, pThis->add_field2()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(18)) goto parse_field2;
        if (input->ExpectTag(26)) goto parse_field3;
        break;
      }

      // repeated Message_141344420 field3 = 3;
      case 3: {
        if (tag == 26) {
         parse_field3:
          DO_(sub_0000000141367F80(input, pThis->add_field3()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(26)) goto parse_field3;
        if (input->ExpectTag(34)) goto parse_field4;
        break;
      }

      // optional bytes field4 = 4;
      case 4: {
        if (tag == 34) {
         parse_field4:
          DO_(::google::protobuf::internal::WireFormatLite::ReadBytes(
                input, pThis->mutable_field4()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectAtEnd()) goto success;
        break;
      }

      default: {
      handle_unusual:
        if (tag == 0 ||
            ::google::protobuf::internal::WireFormatLite::GetTagWireType(tag) ==
            ::google::protobuf::internal::WireFormatLite::WIRETYPE_END_GROUP) {
          goto success;
        }
        DO_(sub_0000000140A023A0(input, tag, &tUnknown));
        break;
      }
    }
  }
success:
  return true;
failure:
  return false;
#undef DO_
}
