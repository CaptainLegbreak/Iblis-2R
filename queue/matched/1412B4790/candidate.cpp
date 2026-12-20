// A protobuf 2.6 generated message: MergePartialFromCodedStream as protoc 2.6.1 writes it (drafted by
// tools/pbgen.py from the fields the original reads).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/generated_message_util.h"
#include "google/protobuf/repeated_field.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format.h"

bool sub_0000000140735EB0(int tag_size, ::google::protobuf::uint32 tag, ::google::protobuf::io::CodedInputStream* input, ::google::protobuf::RepeatedField< ::google::protobuf::uint32>* values);   // 0x0000000140735EB0
bool sub_0000000140736280(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::RepeatedField< ::google::protobuf::uint32>* values);   // 0x0000000140736280
bool sub_0000000140711F50(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::uint32* value);   // 0x0000000140711F50

// the message whose vtable at slot 0 has 0x00000001412B4490 (its deleting destructor)
class Object_1412B4490 : public ::google::protobuf::Message
{
public:
    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }
    inline const ::google::protobuf::string& field2() const { return *field2_; }
    inline ::google::protobuf::string* mutable_field2() {
      set_has_field2();
      if (field2_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        // Blizzard's build: a new string from the game's allocator, null if that fails
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field2_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field2_;
    }
    inline ::google::protobuf::RepeatedField< ::google::protobuf::uint32>* mutable_field4() { return &field4_; }
    inline ::google::protobuf::RepeatedField< ::google::protobuf::uint32>* mutable_field9() { return &field9_; }
    inline ::google::protobuf::RepeatedField< ::google::protobuf::uint32>* mutable_field10() { return &field10_; }
    inline ::google::protobuf::RepeatedField< ::google::protobuf::uint32>* mutable_field11() { return &field11_; }

    Object_1412B4490();

    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);

private:
    inline void set_has_field2() { _has_bits_[0] |= 0x00000001u; }
    inline void set_has_field5() { _has_bits_[0] |= 0x00000004u; }
    inline void set_has_field6() { _has_bits_[0] |= 0x00000008u; }
    inline void set_has_field7() { _has_bits_[0] |= 0x00000010u; }

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::string* field2_;
    ::google::protobuf::RepeatedField< ::google::protobuf::uint32> field4_;
    mutable int _field4_cached_byte_size_;
    bool field5_;
    bool field6_;
    ::google::protobuf::uint32 field7_;
    ::google::protobuf::RepeatedField< ::google::protobuf::uint32> field9_;
    mutable int _field9_cached_byte_size_;
    ::google::protobuf::RepeatedField< ::google::protobuf::uint32> field10_;
    mutable int _field10_cached_byte_size_;
    ::google::protobuf::RepeatedField< ::google::protobuf::uint32> field11_;
    mutable int _field11_cached_byte_size_;
};

// 0x00000001412B4790
bool Object_1412B4490::MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input)
{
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
                input, this->mutable_field2()));
          DO_(::google::protobuf::internal::WireFormat::VerifyUTF8StringNamedField(
            this->field2(), ::google::protobuf::internal::WireFormat::PARSE, "field2"));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(34)) goto parse_field4;
        break;
      }

      // repeated uint32 field4 = 4 [packed = true];
      case 4: {
        if (tag == 34) {
         parse_field4:
          DO_((sub_0000000140736280(input, this->mutable_field4())));
        } else if (tag == 32) {
          DO_((sub_0000000140735EB0(1, 34, input, this->mutable_field4())));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(40)) goto parse_field5;
        break;
      }

      // optional bool field5 = 5;
      case 5: {
        if (tag == 40) {
         parse_field5:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &field5_)));
          set_has_field5();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(48)) goto parse_field6;
        break;
      }

      // optional bool field6 = 6;
      case 6: {
        if (tag == 48) {
         parse_field6:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &field6_)));
          set_has_field6();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(56)) goto parse_field7;
        break;
      }

      // optional uint32 field7 = 7;
      case 7: {
        if (tag == 56) {
         parse_field7:
          DO_((sub_0000000140711F50(input, &field7_)));
          set_has_field7();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(74)) goto parse_field9;
        break;
      }

      // repeated uint32 field9 = 9 [packed = true];
      case 9: {
        if (tag == 74) {
         parse_field9:
          DO_((sub_0000000140736280(input, this->mutable_field9())));
        } else if (tag == 72) {
          DO_((sub_0000000140735EB0(1, 74, input, this->mutable_field9())));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(82)) goto parse_field10;
        break;
      }

      // repeated uint32 field10 = 10 [packed = true];
      case 10: {
        if (tag == 82) {
         parse_field10:
          DO_((sub_0000000140736280(input, this->mutable_field10())));
        } else if (tag == 80) {
          DO_((sub_0000000140735EB0(1, 82, input, this->mutable_field10())));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(90)) goto parse_field11;
        break;
      }

      // repeated uint32 field11 = 11 [packed = true];
      case 11: {
        if (tag == 90) {
         parse_field11:
          DO_((sub_0000000140736280(input, this->mutable_field11())));
        } else if (tag == 88) {
          DO_((sub_0000000140735EB0(1, 90, input, this->mutable_field11())));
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
              input, tag, mutable_unknown_fields()));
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
