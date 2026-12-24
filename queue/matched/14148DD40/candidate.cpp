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

bool sub_000000014148CD80(void* pThis, ::google::protobuf::io::CodedInputStream* input);   // 0x000000014148CD80
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
struct Msg_14148CD80
{
    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input)
    {
        return sub_000000014148CD80(this, input);
    }
};
void* sub_00000001412B9170(void* pField);   // 0x00000001412B9170
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
struct Msg_141367F80;
bool sub_0000000141367F80(::google::protobuf::io::CodedInputStream* input, Msg_141367F80* value);   // 0x0000000141367F80
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
void* sub_00000001412B90D0(void* pField);   // 0x00000001412B90D0
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
bool sub_00000001406A2250(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::uint32* value);   // 0x00000001406A2250


// the string output stream's function table
extern const void* const g_00000001416836C0[];   // 0x00000001416836C0

typedef bool (*OutputNext_141344420)(void* pStream, void** ppData, int* pSize);
typedef void (*OutputBackUp_141344420)(void* pStream, int nCount);

struct StringOutput_141344420
{
    const void* const* pVtbl;
    void* pTarget;
};

// protobuf's CodedOutputStream, which collects the unknown fields into the message's string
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

struct Message_14148DD40
{
    const void* pVtbl;   // 0x00
    void* pMetadata;   // 0x08
    char pad10[0x20];
    ::google::protobuf::uint32 _has_bits_[1];   // 0x30
    int _cached_size_;
    ::google::protobuf::RepeatedPtrField< Msg_14148CD80> field1_;   // 0x38
    ::google::protobuf::uint64 field2_;   // 0x50
    ::google::protobuf::RepeatedPtrField< Msg_141367F80> field5_;   // 0x58
    ::google::protobuf::uint32 field6_;   // 0x70

    inline Msg_14148CD80* add_field1() { return static_cast<Msg_14148CD80*>(sub_00000001412B9170(&field1_)); }
    inline void set_has_field2() { _has_bits_[0] |= 0x00000002u; }
    inline Msg_141367F80* add_field5() { return static_cast<Msg_141367F80*>(sub_00000001412B90D0(&field5_)); }
    inline void set_has_field6() { _has_bits_[0] |= 0x00000008u; }
};

// 0x000000014148DD40
bool sub_000000014148DD40(Message_14148DD40* pThis, ::google::protobuf::io::CodedInputStream* input)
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
      // field 1 (msg)
      case 1: {
        if (tag == 10) {
         parse_field1:
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
                input, pThis->add_field1()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(10)) goto parse_field1;
        if (input->ExpectTag(16)) goto parse_field2;
        break;
      }

      // field 2 (UInt64)
      case 2: {
        if (tag == 16) {
         parse_field2:
          DO_(((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint64, ::google::protobuf::internal::WireFormatLite::TYPE_UINT64>(
                 input, &pThis->field2_))));
          pThis->set_has_field2();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(42)) goto parse_field5;
        break;
      }

      // field 5 (msg)
      case 5: {
        if (tag == 42) {
         parse_field5:
          DO_(sub_0000000141367F80(input, pThis->add_field5()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(42)) goto parse_field5;
        if (input->ExpectTag(48)) goto parse_field6;
        break;
      }

      // field 6 (UInt32)
      case 6: {
        if (tag == 48) {
         parse_field6:
          DO_((sub_00000001406A2250(input, &pThis->field6_)));
          pThis->set_has_field6();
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
