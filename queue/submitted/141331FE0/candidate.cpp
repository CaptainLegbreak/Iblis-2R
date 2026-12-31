// non-original: internal linkage tells the compiler what link-time code generation knew, that no pointer reaches this global.
struct IAllocator;
static IAllocator* g_pAllocator;   // 0x0000000141E3F510
// A protobuf 2.6 generated message: MergePartialFromCodedStream as protoc 2.6.1 writes it (written from the tags, readers
// and accessors the original uses).
#define IBLIS_NAMED_VARINT
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/generated_message_util.h"
#include "google/protobuf/repeated_field.h"
// the varint and limit functions of coded_stream.cc are inlined at every sub-message here
#define inline __forceinline
#include "google/protobuf/io/coded_stream_ltcg.h"
#include "google/protobuf/wire_format_lite_inl.h"
#undef inline
#include "google/protobuf/wire_format.h"

bool sub_00000001406A2250(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::uint32* value);   // 0x00000001406A2250
bool sub_00000001406AFF60(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::int32* value);   // 0x00000001406AFF60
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

struct Message_141330270;
struct Owner_141330270;
Message_141330270* sub_0000000141330270(Owner_141330270* pThis);   // 0x0000000141330270
bool sub_00000001406C5FE0(int tag_size, ::google::protobuf::uint32 tag, ::google::protobuf::io::CodedInputStream* input, ::google::protobuf::RepeatedField< ::google::protobuf::int32>* value);   // 0x00000001406C5FE0
bool sub_00000001406C63B0(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::RepeatedField< ::google::protobuf::int32>* values);   // 0x00000001406C63B0
struct Message_141331840;
bool sub_0000000141331840(Message_141331840* pThis, ::google::protobuf::io::CodedInputStream* input);   // 0x0000000141331840
struct Message_141331840
{
    inline bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input) { return sub_0000000141331840(this, input); }
};

struct Message_141331FE0
{
    const void* pVtbl;                                      // 0x00
    void* pMetadata;                                        // 0x08
    char unk0x10[0x20];
    ::google::protobuf::uint32 _has_bits_[1];               // 0x30
    char unk0x34[0x4];
    ::google::protobuf::RepeatedField< ::google::protobuf::int32> field2_;// 0x38
    ::google::protobuf::int32 field1_;                      // 0x48
    bool field4_;                                           // 0x4C
    char unk0x4D[0x3];
    ::google::protobuf::RepeatedField< ::google::protobuf::int32> field3_;// 0x50
    char unk0x60[0x8];
    ::google::protobuf::int32 field5_;                      // 0x68
};

// 0x0000000141331FE0
bool sub_0000000141331FE0(Message_141331FE0* pThis, ::google::protobuf::io::CodedInputStream* input)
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
      // optional int32 field1 = 1;
      case 1: {
        if (tag == 8) {
          DO_(sub_00000001406AFF60(input, &pThis->field1_));
          pThis->_has_bits_[0] |= 0x00000001u;
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(16)) goto parse_field2;
        break;
      }

      // repeated int32 field2 = 2;
      case 2: {
        if (tag == 16) {
         parse_field2:
          DO_((sub_00000001406C5FE0(1, 16, input, &pThis->field2_)));
        } else if (tag == 18) {
          DO_((sub_00000001406C63B0(input, &pThis->field2_)));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(16)) goto parse_field2;
        if (input->ExpectTag(24)) goto parse_field3;
        break;
      }

      // repeated int32 field3 = 3;
      case 3: {
        if (tag == 24) {
         parse_field3:
          DO_((sub_00000001406C5FE0(1, 24, input, &pThis->field3_)));
        } else if (tag == 26) {
          DO_((sub_00000001406C63B0(input, &pThis->field3_)));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(24)) goto parse_field3;
        if (input->ExpectTag(32)) goto parse_field4;
        break;
      }

      // optional bool field4 = 4;
      case 4: {
        if (tag == 32) {
         parse_field4:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &pThis->field4_)));
          pThis->_has_bits_[0] |= 0x00000008u;
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(40)) goto parse_field5;
        break;
      }

      // optional int32 field5 = 5;
      case 5: {
        if (tag == 40) {
         parse_field5:
          DO_(sub_00000001406AFF60(input, &pThis->field5_));
          pThis->_has_bits_[0] |= 0x00000010u;
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(50)) goto parse_field6;
        break;
      }

      // optional message field6 = 6;
      case 6: {
        if (tag == 50) {
         parse_field6:
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
                input, reinterpret_cast<Message_141331840*>(sub_0000000141330270(reinterpret_cast<Owner_141330270*>(pThis)))));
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
