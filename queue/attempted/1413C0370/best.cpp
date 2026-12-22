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

bool sub_000000014071FC60(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::int32* value);   // 0x000000014071FC60
bool sub_0000000140735CE0(int tag_size, ::google::protobuf::uint32 tag, ::google::protobuf::io::CodedInputStream* input, ::google::protobuf::RepeatedField< ::google::protobuf::int32>* values);   // 0x0000000140735CE0
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
bool sub_00000001407360B0(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::RepeatedField< ::google::protobuf::int32>* values);   // 0x00000001407360B0
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
bool sub_00000001413BFBD0(void* pThis, ::google::protobuf::io::CodedInputStream* input);   // 0x00000001413BFBD0
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
struct Msg_1413BFBD0
{
    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input)
    {
        return sub_00000001413BFBD0(this, input);
    }
};
void* sub_00000001413BE600(void* pMessage);   // 0x00000001413BE600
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

struct Message_1413C0370
{
    const void* pVtbl;   // 0x00
    void* pMetadata;   // 0x08
    char pad10[0x20];
    ::google::protobuf::uint32 _has_bits_[1];   // 0x30
    int _cached_size_;
    ::google::protobuf::RepeatedField< ::google::protobuf::int32> field2_;   // 0x38
    ::google::protobuf::int32 field1_;   // 0x48
    bool field4_;   // 0x4C
    ::google::protobuf::RepeatedField< ::google::protobuf::int32> field3_;   // 0x50
    Msg_1413BFBD0* field6_;   // 0x60
    ::google::protobuf::int32 field5_;   // 0x68

    inline void set_has_field1() { _has_bits_[0] |= 0x00000001u; }
    inline void set_has_field4() { _has_bits_[0] |= 0x00000008u; }
    inline void set_has_field5() { _has_bits_[0] |= 0x00000010u; }
    inline Msg_1413BFBD0* mutable_field6() { return static_cast<Msg_1413BFBD0*>(sub_00000001413BE600(this)); }
};

// 0x00000001413C0370
bool sub_00000001413C0370(Message_1413C0370* pThis, ::google::protobuf::io::CodedInputStream* input)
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
      // field 1 (Int32o)
      case 1: {
        if (tag == 8) {
          DO_((sub_000000014071FC60(input, &pThis->field1_)));
          pThis->set_has_field1();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(16)) goto parse_field2;
        break;
      }

      // field 2 (prim)
      case 2: {
        if (tag == 16) {
         parse_field2:
          DO_((sub_0000000140735CE0(1, 16, input, &pThis->field2_)));
        } else if (tag == 18) {
          DO_((sub_00000001407360B0(input, &pThis->field2_)));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(16)) goto parse_field2;
        if (input->ExpectTag(24)) goto parse_field3;
        break;
      }

      // field 3 (prim)
      case 3: {
        if (tag == 24) {
         parse_field3:
          DO_((sub_0000000140735CE0(1, 24, input, &pThis->field3_)));
        } else if (tag == 26) {
          DO_((sub_00000001407360B0(input, &pThis->field3_)));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(24)) goto parse_field3;
        if (input->ExpectTag(32)) goto parse_field4;
        break;
      }

      // field 4 (Bool)
      case 4: {
        if (tag == 32) {
         parse_field4:
          DO_(((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &pThis->field4_))));
          pThis->set_has_field4();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(40)) goto parse_field5;
        break;
      }

      // field 5 (Int32o)
      case 5: {
        if (tag == 40) {
         parse_field5:
          DO_((sub_000000014071FC60(input, &pThis->field5_)));
          pThis->set_has_field5();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(50)) goto parse_field6;
        break;
      }

      // field 6 (msg)
      case 6: {
        if (tag == 50) {
         parse_field6:
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
                input, pThis->mutable_field6()));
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
