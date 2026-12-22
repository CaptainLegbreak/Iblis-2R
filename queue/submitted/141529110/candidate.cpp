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

bool sub_0000000140711F50(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::uint32* value);   // 0x0000000140711F50
bool sub_0000000140753F60(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::uint32* value);   // 0x0000000140753F60
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
static __forceinline bool ReadFloat(::google::protobuf::io::CodedInputStream* input, float* value)
{
    ::google::protobuf::uint32 temp;
    if (!sub_0000000140753F60(input, &temp)) return false;
    *value = ::google::protobuf::internal::WireFormatLite::DecodeFloat(temp);
    return true;
}
struct Msg_1415280D0;
bool sub_00000001415280D0(::google::protobuf::io::CodedInputStream* input, Msg_1415280D0* value);   // 0x00000001415280D0
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
void* sub_0000000141528270(void* pMessage);   // 0x0000000141528270
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
void* sub_0000000141528330(void* pMessage);   // 0x0000000141528330
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
void* sub_00000001415283F0(void* pMessage);   // 0x00000001415283F0
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
void* sub_00000001415284B0(void* pMessage);   // 0x00000001415284B0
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
    CodedOutput_1413D2BF0() {}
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

struct Message_141529110
{
    const void* pVtbl;   // 0x00
    void* pMetadata;   // 0x08
    char pad10[0x20];
    ::google::protobuf::uint32 _has_bits_[1];   // 0x30
    int _cached_size_;
    ::google::protobuf::string* field1_;   // 0x38
    ::google::protobuf::string* field2_;   // 0x40
    ::google::protobuf::string* field5_;   // 0x48
    ::google::protobuf::uint64 field4_;   // 0x50
    ::google::protobuf::uint32 field3_;   // 0x58
    float field100_;   // 0x5C
    ::google::protobuf::uint64 field101_;   // 0x60
    ::google::protobuf::uint64 field102_;   // 0x68
    float field103_;   // 0x70
    float field104_;   // 0x74
    ::google::protobuf::uint32 field105_;   // 0x78
    ::google::protobuf::uint32 field106_;   // 0x7C
    ::google::protobuf::uint32 field107_;   // 0x80
    ::google::protobuf::uint32 field108_;   // 0x84
    ::google::protobuf::uint32 field109_;   // 0x88
    float field110_;   // 0x8C
    Msg_1415280D0* field111_;   // 0x90
    float field112_;   // 0x98
    float field113_;   // 0x9C
    Msg_1415280D0* field114_;   // 0xA0
    Msg_1415280D0* field115_;   // 0xA8
    Msg_1415280D0* field200_;   // 0xB0

    inline void set_has_field1() { _has_bits_[0] |= 0x00000001u; }
    inline ::google::protobuf::string* mutable_field1() {
      set_has_field1();
      if (field1_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field1_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field1_;
    }
    inline const ::google::protobuf::string& field1() const { return *field1_; }
    inline void set_has_field2() { _has_bits_[0] |= 0x00000002u; }
    inline ::google::protobuf::string* mutable_field2() {
      set_has_field2();
      if (field2_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field2_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field2_;
    }
    inline const ::google::protobuf::string& field2() const { return *field2_; }
    inline void set_has_field3() { _has_bits_[0] |= 0x00000008u; }
    inline void set_has_field4() { _has_bits_[0] |= 0x00000010u; }
    inline void set_has_field5() { _has_bits_[0] |= 0x00000004u; }
    inline ::google::protobuf::string* mutable_field5() {
      set_has_field5();
      if (field5_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field5_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field5_;
    }
    inline const ::google::protobuf::string& field5() const { return *field5_; }
    inline void set_has_field100() { _has_bits_[0] |= 0x00000020u; }
    inline void set_has_field101() { _has_bits_[0] |= 0x00000040u; }
    inline void set_has_field102() { _has_bits_[0] |= 0x00000080u; }
    inline void set_has_field103() { _has_bits_[0] |= 0x00000100u; }
    inline void set_has_field104() { _has_bits_[0] |= 0x00000200u; }
    inline void set_has_field105() { _has_bits_[0] |= 0x00000400u; }
    inline void set_has_field106() { _has_bits_[0] |= 0x00000800u; }
    inline void set_has_field107() { _has_bits_[0] |= 0x00001000u; }
    inline void set_has_field108() { _has_bits_[0] |= 0x00002000u; }
    inline void set_has_field109() { _has_bits_[0] |= 0x00004000u; }
    inline void set_has_field110() { _has_bits_[0] |= 0x00008000u; }
    inline Msg_1415280D0* mutable_field111() { return static_cast<Msg_1415280D0*>(sub_0000000141528270(this)); }
    inline void set_has_field112() { _has_bits_[0] |= 0x00020000u; }
    inline void set_has_field113() { _has_bits_[0] |= 0x00040000u; }
    inline Msg_1415280D0* mutable_field114() { return static_cast<Msg_1415280D0*>(sub_0000000141528330(this)); }
    inline Msg_1415280D0* mutable_field115() { return static_cast<Msg_1415280D0*>(sub_00000001415283F0(this)); }
    inline Msg_1415280D0* mutable_field200() { return static_cast<Msg_1415280D0*>(sub_00000001415284B0(this)); }
};

// 0x0000000141529110
bool sub_0000000141529110(Message_141529110* pThis, ::google::protobuf::io::CodedInputStream* input)
{
  StringOutput_1413D2BF0 tUnknownString;
  tUnknownString.pVtbl = g_00000001417708F0;
  tUnknownString.pTarget = &pThis->pMetadata;
    CodedOutput_1413D2BF0 tUnknown;
    void* pData;
    tUnknown.pOutput = &tUnknownString;
    tUnknown.pBuffer = nullptr;
    tUnknown.nBufferSize = 0;
    tUnknown.nTotalBytes = 0;
    tUnknown.bHadError = false;
    tUnknown.bAliasing = false;
    {
        OutputNext_1413D2BF0 pfNext = (OutputNext_1413D2BF0)tUnknown.pOutput->pVtbl[1];
        if (pfNext(tUnknown.pOutput, &pData, &tUnknown.nBufferSize))
        {
            tUnknown.pBuffer = (unsigned char*)pData;
            tUnknown.nTotalBytes += tUnknown.nBufferSize;
        }
        else
        {
            tUnknown.pBuffer = nullptr;
            tUnknown.nBufferSize = 0;
        }
        tUnknown.bHadError = false;
    }
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(16383);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // field 1 (string)
      case 1: {
        if (tag == 10) {
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, pThis->mutable_field1()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(18)) goto parse_field2;
        break;
      }

      // field 2 (string)
      case 2: {
        if (tag == 18) {
         parse_field2:
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, pThis->mutable_field2()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(24)) goto parse_field3;
        break;
      }

      // field 3 (UInt32)
      case 3: {
        if (tag == 24) {
         parse_field3:
          DO_((sub_0000000140711F50(input, &pThis->field3_)));
          pThis->set_has_field3();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(32)) goto parse_field4;
        break;
      }

      // field 4 (UInt64)
      case 4: {
        if (tag == 32) {
         parse_field4:
          DO_(((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint64, ::google::protobuf::internal::WireFormatLite::TYPE_UINT64>(
                 input, &pThis->field4_))));
          pThis->set_has_field4();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(42)) goto parse_field5;
        break;
      }

      // field 5 (string)
      case 5: {
        if (tag == 42) {
         parse_field5:
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, pThis->mutable_field5()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(805)) goto parse_field100;
        break;
      }

      // field 100 (Float)
      case 100: {
        if (tag == 805) {
         parse_field100:
          DO_((ReadFloat(input, &pThis->field100_)));
          pThis->set_has_field100();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(808)) goto parse_field101;
        break;
      }

      // field 101 (UInt64)
      case 101: {
        if (tag == 808) {
         parse_field101:
          DO_(((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint64, ::google::protobuf::internal::WireFormatLite::TYPE_UINT64>(
                 input, &pThis->field101_))));
          pThis->set_has_field101();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(816)) goto parse_field102;
        break;
      }

      // field 102 (UInt64)
      case 102: {
        if (tag == 816) {
         parse_field102:
          DO_(((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint64, ::google::protobuf::internal::WireFormatLite::TYPE_UINT64>(
                 input, &pThis->field102_))));
          pThis->set_has_field102();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(829)) goto parse_field103;
        break;
      }

      // field 103 (Float)
      case 103: {
        if (tag == 829) {
         parse_field103:
          DO_((ReadFloat(input, &pThis->field103_)));
          pThis->set_has_field103();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(837)) goto parse_field104;
        break;
      }

      // field 104 (Float)
      case 104: {
        if (tag == 837) {
         parse_field104:
          DO_((ReadFloat(input, &pThis->field104_)));
          pThis->set_has_field104();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(840)) goto parse_field105;
        break;
      }

      // field 105 (UInt32)
      case 105: {
        if (tag == 840) {
         parse_field105:
          DO_((sub_0000000140711F50(input, &pThis->field105_)));
          pThis->set_has_field105();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(848)) goto parse_field106;
        break;
      }

      // field 106 (UInt32)
      case 106: {
        if (tag == 848) {
         parse_field106:
          DO_((sub_0000000140711F50(input, &pThis->field106_)));
          pThis->set_has_field106();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(856)) goto parse_field107;
        break;
      }

      // field 107 (UInt32)
      case 107: {
        if (tag == 856) {
         parse_field107:
          DO_((sub_0000000140711F50(input, &pThis->field107_)));
          pThis->set_has_field107();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(864)) goto parse_field108;
        break;
      }

      // field 108 (UInt32)
      case 108: {
        if (tag == 864) {
         parse_field108:
          DO_((sub_0000000140711F50(input, &pThis->field108_)));
          pThis->set_has_field108();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(872)) goto parse_field109;
        break;
      }

      // field 109 (UInt32)
      case 109: {
        if (tag == 872) {
         parse_field109:
          DO_((sub_0000000140711F50(input, &pThis->field109_)));
          pThis->set_has_field109();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(885)) goto parse_field110;
        break;
      }

      // field 110 (Float)
      case 110: {
        if (tag == 885) {
         parse_field110:
          DO_((ReadFloat(input, &pThis->field110_)));
          pThis->set_has_field110();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(890)) goto parse_field111;
        break;
      }

      // field 111 (msg)
      case 111: {
        if (tag == 890) {
         parse_field111:
          DO_(sub_00000001415280D0(input, pThis->mutable_field111()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(901)) goto parse_field112;
        break;
      }

      // field 112 (Float)
      case 112: {
        if (tag == 901) {
         parse_field112:
          DO_((ReadFloat(input, &pThis->field112_)));
          pThis->set_has_field112();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(909)) goto parse_field113;
        break;
      }

      // field 113 (Float)
      case 113: {
        if (tag == 909) {
         parse_field113:
          DO_((ReadFloat(input, &pThis->field113_)));
          pThis->set_has_field113();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(914)) goto parse_field114;
        break;
      }

      // field 114 (msg)
      case 114: {
        if (tag == 914) {
         parse_field114:
          DO_(sub_00000001415280D0(input, pThis->mutable_field114()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(922)) goto parse_field115;
        break;
      }

      // field 115 (msg)
      case 115: {
        if (tag == 922) {
         parse_field115:
          DO_(sub_00000001415280D0(input, pThis->mutable_field115()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(1602)) goto parse_field200;
        break;
      }

      // field 200 (msg)
      case 200: {
        if (tag == 1602) {
         parse_field200:
          DO_(sub_00000001415280D0(input, pThis->mutable_field200()));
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
