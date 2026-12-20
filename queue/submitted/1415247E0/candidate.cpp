// a custom protobuf parser: unknowns go to a CodedOutput text stream (drafted by work/pbcgen.py)
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/generated_message_util.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format.h"

bool sub_0000000140711F50(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::uint32* value);   // 0x0000000140711F50
// protobuf's RepeatedPtrFieldBase: the elements, how many are in use, how many exist, the array's size
struct RepeatedPtrField_14015C740
{
    void** ppElements;   // 0x00
    int nSize;           // 0x08
    int nAllocated;      // 0x0C
    int nCapacity;       // 0x10
};
::google::protobuf::string* sub_0000000140690780(RepeatedPtrField_14015C740* pField);   // 0x0000000140690780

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

struct Message_1415247E0
{
    const void* pVtbl;
    void* pMetadata;
    char pad10[0x20];
    unsigned int _has_bits_[1];
    int _cached_size_;
    ::google::protobuf::string* field1_;
    ::google::protobuf::string* field2_;
    ::google::protobuf::string* field3_;
    ::google::protobuf::string* field4_;
    ::google::protobuf::uint64 field5_;
    ::google::protobuf::string* field7_;
    RepeatedPtrField_14015C740 field8_;
    RepeatedPtrField_14015C740 field9_;
    ::google::protobuf::string* field10_;
    ::google::protobuf::uint32 field6_;
    ::google::protobuf::uint32 field15_;
    RepeatedPtrField_14015C740 field11_;
    RepeatedPtrField_14015C740 field12_;
    RepeatedPtrField_14015C740 field13_;
    ::google::protobuf::string* field14_;
    ::google::protobuf::string* field16_;
    RepeatedPtrField_14015C740 field17_;
    inline void set_has_field1() { _has_bits_[0] |= 0x00000001u; }
    inline void set_has_field2() { _has_bits_[0] |= 0x00000002u; }
    inline void set_has_field3() { _has_bits_[0] |= 0x00000004u; }
    inline void set_has_field4() { _has_bits_[0] |= 0x00000008u; }
    inline void set_has_field5() { _has_bits_[0] |= 0x00000010u; }
    inline void set_has_field6() { _has_bits_[0] |= 0x00000020u; }
    inline void set_has_field7() { _has_bits_[0] |= 0x00000040u; }
    inline void set_has_field10() { _has_bits_[0] |= 0x00000200u; }
    inline void set_has_field14() { _has_bits_[0] |= 0x00002000u; }
    inline void set_has_field15() { _has_bits_[0] |= 0x00004000u; }
    inline void set_has_field16() { _has_bits_[0] |= 0x00008000u; }
    inline const ::google::protobuf::string& field1() const { return *field1_; }
    inline ::google::protobuf::string* mutable_field1() {
      set_has_field1();
      if (field1_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field1_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field1_;
    }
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
    inline const ::google::protobuf::string& field4() const { return *field4_; }
    inline ::google::protobuf::string* mutable_field4() {
      set_has_field4();
      if (field4_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field4_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field4_;
    }
    inline const ::google::protobuf::string& field7() const { return *field7_; }
    inline ::google::protobuf::string* mutable_field7() {
      set_has_field7();
      if (field7_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field7_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field7_;
    }
    inline ::google::protobuf::string* add_field8() { return sub_0000000140690780(&field8_); }
    inline int field8_size() const { return field8_.nSize; }
    inline const ::google::protobuf::string& field8(int index) const {
      return *static_cast<const ::google::protobuf::string*>(field8_.ppElements[index]);
    }
    inline ::google::protobuf::string* add_field9() { return sub_0000000140690780(&field9_); }
    inline int field9_size() const { return field9_.nSize; }
    inline const ::google::protobuf::string& field9(int index) const {
      return *static_cast<const ::google::protobuf::string*>(field9_.ppElements[index]);
    }
    inline const ::google::protobuf::string& field10() const { return *field10_; }
    inline ::google::protobuf::string* mutable_field10() {
      set_has_field10();
      if (field10_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field10_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field10_;
    }
    inline ::google::protobuf::string* add_field11() { return sub_0000000140690780(&field11_); }
    inline int field11_size() const { return field11_.nSize; }
    inline const ::google::protobuf::string& field11(int index) const {
      return *static_cast<const ::google::protobuf::string*>(field11_.ppElements[index]);
    }
    inline ::google::protobuf::string* add_field12() { return sub_0000000140690780(&field12_); }
    inline int field12_size() const { return field12_.nSize; }
    inline const ::google::protobuf::string& field12(int index) const {
      return *static_cast<const ::google::protobuf::string*>(field12_.ppElements[index]);
    }
    inline ::google::protobuf::string* add_field13() { return sub_0000000140690780(&field13_); }
    inline int field13_size() const { return field13_.nSize; }
    inline const ::google::protobuf::string& field13(int index) const {
      return *static_cast<const ::google::protobuf::string*>(field13_.ppElements[index]);
    }
    inline const ::google::protobuf::string& field14() const { return *field14_; }
    inline ::google::protobuf::string* mutable_field14() {
      set_has_field14();
      if (field14_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field14_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field14_;
    }
    inline const ::google::protobuf::string& field16() const { return *field16_; }
    inline ::google::protobuf::string* mutable_field16() {
      set_has_field16();
      if (field16_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field16_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field16_;
    }
    inline ::google::protobuf::string* add_field17() { return sub_0000000140690780(&field17_); }
    inline int field17_size() const { return field17_.nSize; }
    inline const ::google::protobuf::string& field17(int index) const {
      return *static_cast<const ::google::protobuf::string*>(field17_.ppElements[index]);
    }
};
// 0x00000001415247E0
bool sub_00000001415247E0(Message_1415247E0* pThis, ::google::protobuf::io::CodedInputStream* input)
{
    StringOutput_1413D2BF0 tUnknownString;
    tUnknownString.pVtbl = g_00000001417708F0;
    tUnknownString.pTarget = &pThis->pMetadata;
    CodedOutput_1413D2BF0 tUnknown(&tUnknownString);
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(16383);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional string field1 = 1;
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

      // optional string field2 = 2;
      case 2: {
        if (tag == 18) {
         parse_field2:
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

      // optional string field4 = 4;
      case 4: {
        if (tag == 34) {
         parse_field4:
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, pThis->mutable_field4()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(40)) goto parse_field5;
        break;
      }

      // optional uint64 field5 = 5;
      case 5: {
        if (tag == 40) {
         parse_field5:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint64, ::google::protobuf::internal::WireFormatLite::TYPE_UINT64>(
                 input, &pThis->field5_)));
          pThis->set_has_field5();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(48)) goto parse_field6;
        break;
      }

      // optional uint32 field6 = 6;
      case 6: {
        if (tag == 48) {
         parse_field6:
          DO_((sub_0000000140711F50(input, &pThis->field6_)));
          pThis->set_has_field6();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(58)) goto parse_field7;
        break;
      }

      // optional string field7 = 7;
      case 7: {
        if (tag == 58) {
         parse_field7:
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, pThis->mutable_field7()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(66)) goto parse_field8;
        break;
      }

      // repeated string field8 = 8;
      case 8: {
        if (tag == 66) {
         parse_field8:
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, pThis->add_field8()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(66)) goto parse_field8;
        if (input->ExpectTag(74)) goto parse_field9;
        break;
      }

      // repeated string field9 = 9;
      case 9: {
        if (tag == 74) {
         parse_field9:
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, pThis->add_field9()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(74)) goto parse_field9;
        if (input->ExpectTag(82)) goto parse_field10;
        break;
      }

      // optional string field10 = 10;
      case 10: {
        if (tag == 82) {
         parse_field10:
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, pThis->mutable_field10()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(90)) goto parse_field11;
        break;
      }

      // repeated string field11 = 11;
      case 11: {
        if (tag == 90) {
         parse_field11:
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, pThis->add_field11()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(90)) goto parse_field11;
        if (input->ExpectTag(98)) goto parse_field12;
        break;
      }

      // repeated string field12 = 12;
      case 12: {
        if (tag == 98) {
         parse_field12:
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, pThis->add_field12()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(98)) goto parse_field12;
        if (input->ExpectTag(106)) goto parse_field13;
        break;
      }

      // repeated string field13 = 13;
      case 13: {
        if (tag == 106) {
         parse_field13:
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, pThis->add_field13()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(106)) goto parse_field13;
        if (input->ExpectTag(114)) goto parse_field14;
        break;
      }

      // optional string field14 = 14;
      case 14: {
        if (tag == 114) {
         parse_field14:
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, pThis->mutable_field14()));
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
        if (input->ExpectTag(130)) goto parse_field16;
        break;
      }

      // optional string field16 = 16;
      case 16: {
        if (tag == 130) {
         parse_field16:
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, pThis->mutable_field16()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(138)) goto parse_field17;
        break;
      }

      // repeated string field17 = 17;
      case 17: {
        if (tag == 138) {
         parse_field17:
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, pThis->add_field17()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(138)) goto parse_field17;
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
