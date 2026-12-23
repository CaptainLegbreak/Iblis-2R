// non-original: internal linkage tells the compiler what link-time code generation knew, that no pointer reaches this global.
struct IAllocator;
static IAllocator* g_pAllocator;   // 0x0000000141F2E780
// A protobuf 2.6 generated message: MergePartialFromCodedStream as protoc 2.6.1 writes it (written from the tags, readers
// and accessors the original uses).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/generated_message_util.h"
#include "google/protobuf/repeated_field.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format.h"

bool sub_0000000140711F50(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::uint32* value);   // 0x0000000140711F50
bool sub_0000000140736280(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::RepeatedField< ::google::protobuf::uint32>* values);   // 0x0000000140736280
namespace google {
namespace protobuf {
template <> void RepeatedField<uint32>::Reserve(int new_size);   // 0x0000000140735FB0
}  // namespace protobuf
}  // namespace google

// WireFormatLite::ReadRepeatedPrimitive<uint32, TYPE_UINT32> of protobuf 2.6.1, with the out-of-line ReadPrimitive the
// image calls.
static inline bool ReadRepeatedPrimitive(int tag_size, ::google::protobuf::uint32 tag, ::google::protobuf::io::CodedInputStream* input,
                                         ::google::protobuf::RepeatedField< ::google::protobuf::uint32>* values)
{
  (void)tag_size;  // unused.
  ::google::protobuf::uint32 value;
  if (!sub_0000000140711F50(input, &value)) return false;
  values->Add(value);
  int elements_already_reserved = values->Capacity() - values->size();
  while (elements_already_reserved > 0 && input->ExpectTag(tag)) {
    if (!sub_0000000140711F50(input, &value)) return false;
    values->AddAlreadyReserved(value);
    elements_already_reserved--;
  }
  return true;
}

struct Value_1411C8B00;
struct Owner_1411C8B00;
Value_1411C8B00* sub_00000001411C8B00(Owner_1411C8B00* pThis);   // 0x00000001411C8B00
struct Message_1410F4D70;
struct RepeatedPtrField_1410F4D70 { char aData[0x18]; };
Message_1410F4D70* sub_00000001410F4D70(RepeatedPtrField_1410F4D70* pField);   // 0x00000001410F4D70
struct Message_14118E940;
bool sub_000000014118E940(::google::protobuf::io::CodedInputStream* input, Message_14118E940* value);   // 0x000000014118E940

struct Message_1411CBE90
{
    const void* pVtbl;                                      // 0x00
    ::google::protobuf::UnknownFieldSet _unknown_fields_;   // 0x08
    ::google::protobuf::uint32 _has_bits_[1];               // 0x10
    char unk0x14[0x4];
    void* field2_;                                          // 0x18
    RepeatedPtrField_1410F4D70 field3_;                     // 0x20
    ::google::protobuf::uint32 field1_;                     // 0x38
    ::google::protobuf::uint32 field6_;                     // 0x3C
    ::google::protobuf::string* field4_;                    // 0x40
    ::google::protobuf::RepeatedField< ::google::protobuf::uint32> field5_;// 0x48
    ::google::protobuf::string* field7_;                    // 0x58
    ::google::protobuf::string* field8_;                    // 0x60
    ::google::protobuf::string* field9_;                    // 0x68
    ::google::protobuf::string* field11_;                   // 0x70
    bool field10_;                                          // 0x78

    inline ::google::protobuf::string* mutable_field4() {
      _has_bits_[0] |= 0x00000008u;
      if (field4_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        // Blizzard's build: a new string from the game's allocator, null if that fails
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field4_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field4_;
    }

    inline ::google::protobuf::string* mutable_field7() {
      _has_bits_[0] |= 0x00000040u;
      if (field7_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        // Blizzard's build: a new string from the game's allocator, null if that fails
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field7_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field7_;
    }

    inline ::google::protobuf::string* mutable_field8() {
      _has_bits_[0] |= 0x00000080u;
      if (field8_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        // Blizzard's build: a new string from the game's allocator, null if that fails
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field8_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field8_;
    }

    inline ::google::protobuf::string* mutable_field9() {
      _has_bits_[0] |= 0x00000100u;
      if (field9_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        // Blizzard's build: a new string from the game's allocator, null if that fails
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field9_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field9_;
    }

    inline ::google::protobuf::string* mutable_field11() {
      _has_bits_[0] |= 0x00000400u;
      if (field11_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        // Blizzard's build: a new string from the game's allocator, null if that fails
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field11_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field11_;
    }
};

// 0x00000001411CBE90
bool sub_00000001411CBE90(Message_1411CBE90* pThis, ::google::protobuf::io::CodedInputStream* input)
{
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional uint32 field1 = 1;
      case 1: {
        if (tag == 8) {
          DO_(sub_0000000140711F50(input, &pThis->field1_));
          pThis->_has_bits_[0] |= 0x00000001u;
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(18)) goto parse_field2;
        break;
      }

      // optional message field2 = 2;
      case 2: {
        if (tag == 18) {
         parse_field2:
          DO_(sub_000000014118E940(input, reinterpret_cast<Message_14118E940*>(sub_00000001411C8B00(reinterpret_cast<Owner_1411C8B00*>(pThis)))));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(26)) goto parse_field3;
        break;
      }

      // repeated message field3 = 3;
      case 3: {
        if (tag == 26) {
         parse_field3:
          DO_(sub_000000014118E940(input, reinterpret_cast<Message_14118E940*>(sub_00000001410F4D70(&pThis->field3_))));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(26)) goto parse_field3;
        if (input->ExpectTag(34)) goto parse_field4;
        break;
      }

      // optional string field4 = 4;
      case 4: {
        if (tag == 34) {
         parse_field4:
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, pThis->mutable_field4()));
          DO_(::google::protobuf::internal::WireFormat::VerifyUTF8StringNamedField(
            *pThis->field4_, ::google::protobuf::internal::WireFormat::PARSE, "field4"));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(40)) goto parse_field5;
        break;
      }

      // repeated uint32 field5 = 5;
      case 5: {
        if (tag == 40) {
         parse_field5:
          DO_((ReadRepeatedPrimitive(1, 40, input, &pThis->field5_)));
        } else if (tag == 42) {
          DO_((sub_0000000140736280(input, &pThis->field5_)));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(40)) goto parse_field5;
        if (input->ExpectTag(48)) goto parse_field6;
        break;
      }

      // optional uint32 field6 = 6;
      case 6: {
        if (tag == 48) {
         parse_field6:
          DO_(sub_0000000140711F50(input, &pThis->field6_));
          pThis->_has_bits_[0] |= 0x00000020u;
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
          DO_(::google::protobuf::internal::WireFormat::VerifyUTF8StringNamedField(
            *pThis->field7_, ::google::protobuf::internal::WireFormat::PARSE, "field7"));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(66)) goto parse_field8;
        break;
      }

      // optional string field8 = 8;
      case 8: {
        if (tag == 66) {
         parse_field8:
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, pThis->mutable_field8()));
          DO_(::google::protobuf::internal::WireFormat::VerifyUTF8StringNamedField(
            *pThis->field8_, ::google::protobuf::internal::WireFormat::PARSE, "field8"));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(74)) goto parse_field9;
        break;
      }

      // optional bytes field9 = 9;
      case 9: {
        if (tag == 74) {
         parse_field9:
          DO_(::google::protobuf::internal::WireFormatLite::ReadBytes(
                input, pThis->mutable_field9()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(80)) goto parse_field10;
        break;
      }

      // optional bool field10 = 10;
      case 10: {
        if (tag == 80) {
         parse_field10:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &pThis->field10_)));
          pThis->_has_bits_[0] |= 0x00000200u;
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(90)) goto parse_field11;
        break;
      }

      // optional string field11 = 11;
      case 11: {
        if (tag == 90) {
         parse_field11:
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, pThis->mutable_field11()));
          DO_(::google::protobuf::internal::WireFormat::VerifyUTF8StringNamedField(
            *pThis->field11_, ::google::protobuf::internal::WireFormat::PARSE, "field11"));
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
        DO_(::google::protobuf::internal::WireFormat::SkipField(
              input, tag, &pThis->_unknown_fields_));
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
