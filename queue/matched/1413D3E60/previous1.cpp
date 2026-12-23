// a custom protobuf parser: unknowns go to a CodedOutput text stream (drafted by work/pbcgen.py)
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/generated_message_util.h"
#include "google/protobuf/io/coded_stream_ltcg.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format.h"

bool sub_00000001413D2BF0(void* pThis, ::google::protobuf::io::CodedInputStream* input);   // 0x00000001413D2BF0
// iblis: differs uses the header's CodedInputStream so the inline ReadMessageNoVirtual matches
// protobuf's RepeatedPtrFieldBase: the elements, how many are in use, how many exist, the array's size
struct RepeatedPtrField_14015C740
{
    void** ppElements;   // 0x00
    int nSize;           // 0x08
    int nAllocated;      // 0x0C
    int nCapacity;       // 0x10
};
void* sub_00000001413DFED0(RepeatedPtrField_14015C740* pField);   // 0x00000001413DFED0
class Message_1413D3450;
bool sub_00000001413DFBB0(::google::protobuf::io::CodedInputStream* input, Message_1413D3450* value);   // 0x00000001413DFBB0
Message_1413D3450* sub_0000000140C759A0(RepeatedPtrField_14015C740* pField);   // 0x0000000140C759A0
bool sub_0000000140711F50(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::uint32* value);   // 0x0000000140711F50

// the string output stream's function table
extern const void* const g_00000001417708F0[];   // 0x00000001417708F0

typedef bool (*OutputNext_1413D2BF0)(void* pStream, void** ppData, int* pSize);
typedef void (*OutputBackUp_1413D2BF0)(void* pStream, int nCount);

struct StringOutput_1413D2BF0
{
    const void* const* pVtbl;
    void* pTarget;
};

struct CodedOutput_1413D2BF0
{
    StringOutput_1413D2BF0* pOutput;    // 0x00
    unsigned char* pBuffer;             // 0x08
    int nBufferSize;                    // 0x10
    int nTotalBytes;                    // 0x14
    bool bHadError;                     // 0x18
    bool bAliasing;                     // 0x19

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

struct Msg_00000001413D2BF0
{
    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input)
    {
        return sub_00000001413D2BF0(this, input);
    }
};

struct Message_1413D3E60
{
    const void* pVtbl;
    void* pMetadata;
    char pad10[0x20];
    unsigned int _has_bits_[1];
    int _cached_size_;
    ::google::protobuf::string* field2_;
    ::google::protobuf::string* field3_;
    RepeatedPtrField_14015C740 field4_;
    ::google::protobuf::string* field6_;
    RepeatedPtrField_14015C740 field7_;
    ::google::protobuf::uint32 field9_;
    ::google::protobuf::uint32 field10_;
    ::google::protobuf::string* field12_;
    ::google::protobuf::uint32 field11_;
    bool field14_;
    ::google::protobuf::string* field13_;
    ::google::protobuf::uint32 field15_;
    inline void set_has_field2() { _has_bits_[0] |= 0x00000001u; }
    inline void set_has_field3() { _has_bits_[0] |= 0x00000002u; }
    inline void set_has_field6() { _has_bits_[0] |= 0x00000008u; }
    inline void set_has_field9() { _has_bits_[0] |= 0x00000020u; }
    inline void set_has_field10() { _has_bits_[0] |= 0x00000040u; }
    inline void set_has_field11() { _has_bits_[0] |= 0x00000080u; }
    inline void set_has_field12() { _has_bits_[0] |= 0x00000100u; }
    inline void set_has_field13() { _has_bits_[0] |= 0x00000200u; }
    inline void set_has_field14() { _has_bits_[0] |= 0x00000400u; }
    inline void set_has_field15() { _has_bits_[0] |= 0x00000800u; }
    inline const ::google::protobuf::string& field2() const { return *field2_; }
    inline ::google::protobuf::string* mutable_field2() {
      set_has_field2();
      if (field2_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field2_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field2_;
    }
    inline const ::google::protobuf::string& field3() const { return *field3_; }
    inline ::google::protobuf::string* mutable_field3() {
      set_has_field3();
      if (field3_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field3_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field3_;
    }
    inline Msg_00000001413D2BF0* add_field4() { return reinterpret_cast<Msg_00000001413D2BF0*>(sub_00000001413DFED0(&field4_)); }
    inline const ::google::protobuf::string& field6() const { return *field6_; }
    inline ::google::protobuf::string* mutable_field6() {
      set_has_field6();
      if (field6_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field6_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field6_;
    }
    inline Message_1413D3450* add_field7() { return sub_0000000140C759A0(&field7_); }
    inline const ::google::protobuf::string& field12() const { return *field12_; }
    inline ::google::protobuf::string* mutable_field12() {
      set_has_field12();
      if (field12_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field12_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field12_;
    }
    inline const ::google::protobuf::string& field13() const { return *field13_; }
    inline ::google::protobuf::string* mutable_field13() {
      set_has_field13();
      if (field13_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field13_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field13_;
    }
};
// 0x00000001413D3E60
bool sub_00000001413D3E60(Message_1413D3E60* pThis, ::google::protobuf::io::CodedInputStream* input)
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
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional string field2 = 2;
      case 2: {
        if (tag == 18) {
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, pThis->mutable_field2()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(26)) goto parse_field3;
        break;
      }

      // optional string field3 = 3;
      case 3: {
        if (tag == 26) {
         parse_field3:
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, pThis->mutable_field3()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(34)) goto parse_field4;
        break;
      }

      // repeated Msg_00000001413D2BF0 field4 = 4;
      case 4: {
        if (tag == 34) {
         parse_field4:
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
                input, pThis->add_field4()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(34)) goto parse_field4;
        if (input->ExpectTag(50)) goto parse_field6;
        break;
      }

      // optional string field6 = 6;
      case 6: {
        if (tag == 50) {
         parse_field6:
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, pThis->mutable_field6()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(58)) goto parse_field7;
        break;
      }

      // repeated Message_1413D3450 field7 = 7;
      case 7: {
        if (tag == 58) {
         parse_field7:
          DO_(sub_00000001413DFBB0(input, pThis->add_field7()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(58)) goto parse_field7;
        if (input->ExpectTag(72)) goto parse_field9;
        break;
      }

      // optional uint32 field9 = 9;
      case 9: {
        if (tag == 72) {
         parse_field9:
          DO_((sub_0000000140711F50(input, &pThis->field9_)));
          pThis->set_has_field9();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(80)) goto parse_field10;
        break;
      }

      // optional uint32 field10 = 10;
      case 10: {
        if (tag == 80) {
         parse_field10:
          DO_((sub_0000000140711F50(input, &pThis->field10_)));
          pThis->set_has_field10();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(88)) goto parse_field11;
        break;
      }

      // optional uint32 field11 = 11;
      case 11: {
        if (tag == 88) {
         parse_field11:
          DO_((sub_0000000140711F50(input, &pThis->field11_)));
          pThis->set_has_field11();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(98)) goto parse_field12;
        break;
      }

      // optional string field12 = 12;
      case 12: {
        if (tag == 98) {
         parse_field12:
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, pThis->mutable_field12()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(106)) goto parse_field13;
        break;
      }

      // optional string field13 = 13;
      case 13: {
        if (tag == 106) {
         parse_field13:
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, pThis->mutable_field13()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(112)) goto parse_field14;
        break;
      }

      // optional bool field14 = 14;
      case 14: {
        if (tag == 112) {
         parse_field14:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &pThis->field14_)));
          pThis->set_has_field14();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(120)) goto parse_field15;
        break;
      }

      // optional uint32 field15 = 15;
      case 15: {
        if (tag == 120) {
         parse_field15:
          DO_((sub_0000000140711F50(input, &pThis->field15_)));
          pThis->set_has_field15();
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
