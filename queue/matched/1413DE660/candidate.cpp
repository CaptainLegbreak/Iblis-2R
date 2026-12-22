// A protobuf 2.6 lite message's MergePartialFromCodedStream as protoc 2.6.1 writes it (drafted from the tags, readers
// and accessors the original uses).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/message.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/generated_message_util.h"
#include "google/protobuf/repeated_field.h"
#include "google/protobuf/io/coded_stream_ltcg.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format.h"
#include <assert.h>

struct Msg_1413DFDB0;
bool sub_00000001413DFDB0(::google::protobuf::io::CodedInputStream* input, Msg_1413DFDB0* value);   // 0x00000001413DFDB0
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
void* sub_00000001413D9090(void* pMessage);   // 0x00000001413D9090
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it


// the string output stream's function table
extern const void* const g_00000001417708F0[];   // 0x00000001417708F0

typedef bool (*OutputNext_1413D2BF0)(void* pStream, void** ppData, int* pSize);
typedef void (*OutputBackUp_1413D2BF0)(void* pStream, int nCount);

struct StringOutput_1413D2BF0
{
    const void* const* pVtbl;
    void* pTarget;
};

// protobuf's CodedOutputStream, which collects the unknown fields into the message's string
struct CodedOutput_1413D2BF0
{
    StringOutput_1413D2BF0* pOutput;    // 0x00
    unsigned char* pBuffer;             // 0x08
    int nBufferSize;                    // 0x10
    int nTotalBytes;                    // 0x14
    bool bHadError;                     // 0x18
    bool bAliasing;                     // 0x19

    CodedOutput_1413D2BF0(StringOutput_1413D2BF0* pStream)
        : pOutput(pStream), pBuffer(nullptr), nBufferSize(0), nTotalBytes(0), bHadError(false), bAliasing(false)
    {
        Refresh();
        bHadError = false;
    }
    ~CodedOutput_1413D2BF0()
    {
        if (nBufferSize > 0)
            ((OutputBackUp_1413D2BF0)pOutput->pVtbl[2])(pOutput, nBufferSize);
    }
    void Refresh()
    {
        void* pData;
        OutputNext_1413D2BF0 pfNext = (OutputNext_1413D2BF0)pOutput->pVtbl[1];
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

bool sub_0000000140A7C0B0(::google::protobuf::io::CodedInputStream* pInput, unsigned int nTag, CodedOutput_1413D2BF0* pUnknown);   // 0x0000000140A7C0B0

struct Message_1413DE660
{
    const void* pVtbl;   // 0x00
    void* pMetadata;   // 0x08
    char pad10[0x20];
    ::google::protobuf::uint32 _has_bits_[1];   // 0x30
    int _cached_size_;
    Msg_1413DFDB0* field1_;   // 0x38

    inline void set_has_field1() { _has_bits_[0] |= 0x00000001u; }
    inline Msg_1413DFDB0* mutable_field1() {
      set_has_field1();
      if (field1_ == NULL) {
        void* pMemory = GetAllocator()->Allocate(0x88, 16);
        field1_ = pMemory == NULL ? NULL : static_cast<Msg_1413DFDB0*>(sub_00000001413D9090(pMemory));
      }
      return field1_;
    }
};

// 0x00000001413DE660
bool sub_00000001413DE660(Message_1413DE660* pThis, ::google::protobuf::io::CodedInputStream* input)
{
  StringOutput_1413D2BF0 tUnknownString;
  tUnknownString.pVtbl = g_00000001417708F0;
  tUnknownString.pTarget = &pThis->pMetadata;
  CodedOutput_1413D2BF0 tUnknown(&tUnknownString);
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // field 1 (msg)
      case 1: {
        if (tag == 10) {
          DO_(sub_00000001413DFDB0(input, pThis->mutable_field1()));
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
        DO_(sub_0000000140A7C0B0(input, tag, &tUnknown));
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
